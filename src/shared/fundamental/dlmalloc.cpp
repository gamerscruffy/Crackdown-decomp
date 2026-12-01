// z:\rtw\depts\prog\libraries\shared\fundamental\dlmalloc.cpp
//
// Doug Lea's malloc (public domain), 2.8.x line. The layout matches 2.8.3 exactly (Burn's PDB:
// malloc_state 0x1c8 with no mutex, malloc_params 0x18, granularity_align without "- 1"), but the
// segment code has no EXTERN_BIT checks. The studio edited it for Xenon:
//   - init_mparams uses fixed 64K pages (no GetSystemInfo) and does not set gm->mflags; sys_alloc
//     sets m->mflags on first-time initialisation instead (so the very first allocation never takes
//     the direct-mmap path, because use_mmap(gm) is still 0 then).
//   - win32mmap/win32direct_mmap add MEM_LARGE_PAGES.
//   - sys_trim has no "pad < MAX_REQUEST" test, and release_unused_segments is rewritten: it runs only
//     for non-contiguous heaps, never frees the top segment, and moves the predecessor's segment record
//     out of a segment before unmapping it.
// Configuration: WIN32, USE_DL_PREFIX, USE_LOCKS 0 (cAllocationTypeSize::m_DLHeapLock guards calls),
// INSECURE 1 (no RTCHECK/ok_* tests survive), FOOTERS 0, HAVE_MORECORE 0, MALLOC_FAILURE_ACTION empty.
//
// Retail keeps only what dlmalloc/dlfree reach, in source order (8237DB48..8237FD10):
//   win32munmap DB48, mmap_alloc DC08, prepend_alloc DD00, add_segment E0F8, sys_alloc E400,
//   sys_trim E748, tmalloc_large EC88, tmalloc_small F1C8, dlmalloc F440, dlfree F740.
// init_mparams, win32mmap, win32direct_mmap, segment_holding, has_segment_link, init_top, init_bins and
// release_unused_segments are inlined. The rest of malloc.c (dlrealloc, dlcalloc, mspaces, stats, ...)
// is not referenced and was discarded by the linker, so it is not reproduced here.
// Globals: _gm_ = 82D82348 (0x1c8 bytes), mparams = 82D82510 (0x18 bytes).

#include <xtl.h>
#include <stddef.h>
#include <stdlib.h>
#include "dlmalloc.h"

// ------------------------------------------------------------------------------------------------
// Configuration

#define USE_DL_PREFIX
#define USE_LOCKS 0
#define INSECURE 1
#define FOOTERS 0
#define HAVE_MMAP 1
#define HAVE_MORECORE 0
#define MORECORE_CONTIGUOUS 0
#define MALLOC_ALIGNMENT ((size_t)8U)
#define DEFAULT_MMAP_THRESHOLD ((size_t)256U * (size_t)1024U)
#define DEFAULT_TRIM_THRESHOLD ((size_t)2U * (size_t)1024U * (size_t)1024U)
#define DEFAULT_GRANULARITY ((size_t)64U * (size_t)1024U)
#define malloc_getpagesize ((size_t)64U * (size_t)1024U)
#define MALLOC_FAILURE_ACTION
#define ABORT abort()

#define MAX_SIZE_T (~(size_t)0)
#define MFAIL ((void*)(MAX_SIZE_T))
#define CMFAIL ((char*)(MFAIL))

// ------------------------------------------------------------------------------------------------
// Win32 mmap emulation (Xenon flavour)

static void* win32mmap(size_t size)
{
    void* ptr = VirtualAlloc(0, size, MEM_RESERVE | MEM_COMMIT | MEM_LARGE_PAGES, PAGE_READWRITE);
    return (ptr != 0) ? ptr : MFAIL;
}

// For direct MMAP, use MEM_TOP_DOWN to minimize interference.
static void* win32direct_mmap(size_t size)
{
    void* ptr = VirtualAlloc(0, size, MEM_RESERVE | MEM_COMMIT | MEM_TOP_DOWN | MEM_LARGE_PAGES,
                             PAGE_READWRITE);
    return (ptr != 0) ? ptr : MFAIL;
}

// This function supports releasing coalesced segments.
// retail 8237DB48
static int win32munmap(void* ptr, size_t size)
{
    MEMORY_BASIC_INFORMATION minfo;
    char* cptr = (char*)ptr;
    while (size) {
        if (VirtualQuery(cptr, &minfo, sizeof(minfo)) == 0)
            return -1;
        if (minfo.BaseAddress != cptr || minfo.AllocationBase != cptr || minfo.State != MEM_COMMIT ||
            minfo.RegionSize > size)
            return -1;
        if (VirtualFree(cptr, 0, MEM_RELEASE) == 0)
            return -1;
        cptr += minfo.RegionSize;
        size -= minfo.RegionSize;
    }
    return 0;
}

#define CALL_MMAP(s) win32mmap(s)
#define CALL_MUNMAP(a, s) win32munmap((a), (s))
#define DIRECT_MMAP(s) win32direct_mmap(s)
#define CALL_MREMAP(addr, osz, nsz, mv) MFAIL

#define USE_LOCK_BIT (0U)
#define PREACTION(M) (0)
#define POSTACTION(M)

// ------------------------------------------------------------------------------------------------
// Chunk representation

struct malloc_chunk {
    size_t prev_foot;         // +0x00 Size of previous chunk (if free).
    size_t head;              // +0x04 Size and inuse bits.
    struct malloc_chunk* fd;  // +0x08 double links -- used only if free.
    struct malloc_chunk* bk;  // +0x0c
};

typedef struct malloc_chunk mchunk;
typedef struct malloc_chunk* mchunkptr;
typedef struct malloc_chunk* sbinptr;
typedef unsigned int bindex_t;
typedef unsigned int binmap_t;
typedef unsigned int flag_t;

#define MCHUNK_SIZE (sizeof(mchunk))
#define SIZE_T_SIZE (sizeof(size_t))
#define SIZE_T_BITSIZE (sizeof(size_t) << 3)
#define SIZE_T_ONE ((size_t)1)
#define SIZE_T_TWO ((size_t)2)
#define TWO_SIZE_T_SIZES (SIZE_T_SIZE << 1)
#define FOUR_SIZE_T_SIZES (SIZE_T_SIZE << 2)
#define SIX_SIZE_T_SIZES (FOUR_SIZE_T_SIZES + TWO_SIZE_T_SIZES)
#define CHUNK_ALIGN_MASK (MALLOC_ALIGNMENT - SIZE_T_ONE)

#define is_aligned(A) (((size_t)((A)) & (CHUNK_ALIGN_MASK)) == 0)
#define align_offset(A)                                                                            \
    ((((size_t)(A) & CHUNK_ALIGN_MASK) == 0) ? 0                                                   \
                                             : ((MALLOC_ALIGNMENT - ((size_t)(A) & CHUNK_ALIGN_MASK)) & CHUNK_ALIGN_MASK))

#define CHUNK_OVERHEAD (SIZE_T_SIZE)
#define MMAP_CHUNK_OVERHEAD (TWO_SIZE_T_SIZES)
#define MMAP_FOOT_PAD (FOUR_SIZE_T_SIZES)
#define MIN_CHUNK_SIZE ((MCHUNK_SIZE + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)

#define chunk2mem(p) ((void*)((char*)(p) + TWO_SIZE_T_SIZES))
#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - TWO_SIZE_T_SIZES))
#define align_as_chunk(A) (mchunkptr)((A) + align_offset(chunk2mem(A)))

#define MAX_REQUEST ((-MIN_CHUNK_SIZE) << 2)
#define MIN_REQUEST (MIN_CHUNK_SIZE - CHUNK_OVERHEAD - SIZE_T_ONE)
#define pad_request(req) (((req) + CHUNK_OVERHEAD + CHUNK_ALIGN_MASK) & ~CHUNK_ALIGN_MASK)
#define request2size(req) (((req) < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(req))

#define PINUSE_BIT (SIZE_T_ONE)
#define CINUSE_BIT (SIZE_T_TWO)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FENCEPOST_HEAD (INUSE_BITS | SIZE_T_SIZE)

#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define chunksize(p) ((p)->head & ~(INUSE_BITS))
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)

#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define chunk_minus_offset(p, s) ((mchunkptr)(((char*)(p)) - (s)))
#define next_chunk(p) ((mchunkptr)(((char*)(p)) + ((p)->head & ~INUSE_BITS)))

#define set_foot(p, s) (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))

#define IS_MMAPPED_BIT (SIZE_T_ONE)
#define is_mmapped(p) (!((p)->head & PINUSE_BIT) && ((p)->prev_foot & IS_MMAPPED_BIT))

// ------------------------------------------------------------------------------------------------
// Tree chunks, segments and the malloc state

struct malloc_tree_chunk {
    size_t prev_foot;                   // +0x00
    size_t head;                        // +0x04
    struct malloc_tree_chunk* fd;       // +0x08
    struct malloc_tree_chunk* bk;       // +0x0c
    struct malloc_tree_chunk* child[2]; // +0x10
    struct malloc_tree_chunk* parent;   // +0x18
    bindex_t index;                     // +0x1c
};

typedef struct malloc_tree_chunk* tchunkptr;
typedef struct malloc_tree_chunk* tbinptr;

#define leftmost_child(t) ((t)->child[0] != 0 ? (t)->child[0] : (t)->child[1])

struct malloc_segment {
    char* base;                  // +0x00 base address
    size_t size;                 // +0x04 allocated size
    struct malloc_segment* next; // +0x08 ptr to next segment
    flag_t sflags;               // +0x0c mmap flag
};

#define is_mmapped_segment(S) ((S)->sflags & IS_MMAPPED_BIT)

typedef struct malloc_segment msegment;
typedef struct malloc_segment* msegmentptr;

#define NSMALLBINS (32U)
#define NTREEBINS (32U)
#define SMALLBIN_SHIFT (3U)
#define TREEBIN_SHIFT (8U)
#define MIN_LARGE_SIZE (SIZE_T_ONE << TREEBIN_SHIFT)
#define MAX_SMALL_SIZE (MIN_LARGE_SIZE - SIZE_T_ONE)
#define MAX_SMALL_REQUEST (MAX_SMALL_SIZE - CHUNK_ALIGN_MASK - CHUNK_OVERHEAD)

struct malloc_state {
    binmap_t smallmap;                         // +0x000
    binmap_t treemap;                          // +0x004
    size_t dvsize;                             // +0x008
    size_t topsize;                            // +0x00c
    char* least_addr;                          // +0x010
    mchunkptr dv;                              // +0x014
    mchunkptr top;                             // +0x018
    size_t trim_check;                         // +0x01c
    size_t magic;                              // +0x020
    mchunkptr smallbins[(NSMALLBINS + 1) * 2]; // +0x024
    tbinptr treebins[NTREEBINS];               // +0x12c
    size_t footprint;                          // +0x1ac
    size_t max_footprint;                      // +0x1b0
    flag_t mflags;                             // +0x1b4
    msegment seg;                              // +0x1b8
};

typedef struct malloc_state* mstate;

struct malloc_params {
    size_t magic;          // +0x00
    size_t page_size;      // +0x04
    size_t granularity;    // +0x08
    size_t mmap_threshold; // +0x0c
    size_t trim_threshold; // +0x10
    flag_t default_mflags; // +0x14
};

static struct malloc_params mparams; // retail 82D82510

static struct malloc_state _gm_; // retail 82D82348
#define gm (&_gm_)
#define is_global(M) ((M) == &_gm_)
#define is_initialized(M) ((M)->top != 0)

#define USE_MMAP_BIT (1U)
#define USE_NONCONTIGUOUS_BIT (4U)
#define use_mmap(M) ((M)->mflags & USE_MMAP_BIT)
#define use_noncontiguous(M) ((M)->mflags & USE_NONCONTIGUOUS_BIT)

#define page_align(S) (((S) + (mparams.page_size)) & ~(mparams.page_size - SIZE_T_ONE))
#define granularity_align(S) (((S) + (mparams.granularity)) & ~(mparams.granularity - SIZE_T_ONE))

#define segment_holds(S, A) ((char*)(A) >= S->base && (char*)(A) < S->base + S->size)

// Return segment holding given address
static msegmentptr segment_holding(mstate m, char* addr)
{
    msegmentptr sp = &m->seg;
    for (;;) {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

// Return true if segment contains a segment link
static int has_segment_link(mstate m, msegmentptr ss)
{
    msegmentptr sp = &m->seg;
    for (;;) {
        if ((char*)sp >= ss->base && (char*)sp < ss->base + ss->size)
            return 1;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

#define should_trim(M, s) ((s) > (M)->trim_check)

#define TOP_FOOT_SIZE (align_offset(chunk2mem(0)) + pad_request(sizeof(struct malloc_segment)) + MIN_CHUNK_SIZE)

#define CORRUPTION_ERROR_ACTION(m) ABORT
#define USAGE_ERROR_ACTION(m, p) ABORT

#undef assert
#define assert(x)
#define check_free_chunk(M, P)
#define check_inuse_chunk(M, P)
#define check_malloced_chunk(M, P, N)
#define check_mmapped_chunk(M, P)
#define check_top_chunk(M, P)

// ------------------------------------------------------------------------------------------------
// Bin operations

#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) ((s) >> SMALLBIN_SHIFT)
#define small_index2size(i) ((i) << SMALLBIN_SHIFT)
#define MIN_SMALL_INDEX (small_index(MIN_CHUNK_SIZE))

#define smallbin_at(M, i) ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))

// Portable (non-GNU, non-x86) index computations; these are what retail compiled.
#define compute_tree_index(S, I)                                                                   \
    {                                                                                              \
        size_t X = S >> TREEBIN_SHIFT;                                                             \
        if (X == 0)                                                                                \
            I = 0;                                                                                 \
        else if (X > 0xFFFF)                                                                       \
            I = NTREEBINS - 1;                                                                     \
        else {                                                                                     \
            unsigned int Y = (unsigned int)X;                                                      \
            unsigned int N = ((Y - 0x100) >> 16) & 8;                                              \
            unsigned int K = (((Y <<= N) - 0x1000) >> 16) & 4;                                     \
            N += K;                                                                                \
            N += K = (((Y <<= K) - 0x4000) >> 16) & 2;                                             \
            K = 14 - N + ((Y <<= K) >> 15);                                                        \
            I = (K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1));                                 \
        }                                                                                          \
    }

#define bit_for_tree_index(i) (i == NTREEBINS - 1) ? (SIZE_T_BITSIZE - 1) : (((i) >> 1) + TREEBIN_SHIFT - 2)
#define leftshift_for_tree_index(i)                                                                \
    ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))

#define idx2bit(i) ((binmap_t)(1) << (i))

#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))

#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))

#define compute_bit2idx(X, I)                                                                      \
    {                                                                                              \
        unsigned int Y = X - 1;                                                                    \
        unsigned int K = Y >> (16 - 4) & 16;                                                       \
        unsigned int N = K;                                                                        \
        Y >>= K;                                                                                   \
        N += K = Y >> (8 - 3) & 8;                                                                 \
        Y >>= K;                                                                                   \
        N += K = Y >> (4 - 2) & 4;                                                                 \
        Y >>= K;                                                                                   \
        N += K = Y >> (2 - 1) & 2;                                                                 \
        Y >>= K;                                                                                   \
        N += K = Y >> (1 - 0) & 1;                                                                 \
        Y >>= K;                                                                                   \
        I = (bindex_t)(N + Y);                                                                     \
    }

#define least_bit(x) ((x) & -(x))
#define left_bits(x) ((x << 1) | -(x << 1))
#define same_or_left_bits(x) ((x) | -(x))

// INSECURE: none of the address checks are compiled in.
#define ok_address(M, a) (1)
#define ok_next(b, n) (1)
#define ok_cinuse(p) (1)
#define ok_pinuse(p) (1)
#define ok_magic(M) (1)
#define RTCHECK(e) (e)

// !FOOTERS
#define mark_inuse_foot(M, p, s)
#define set_inuse(M, p, s)                                                                         \
    ((p)->head = (((p)->head & PINUSE_BIT) | s | CINUSE_BIT),                                      \
     ((mchunkptr)(((char*)(p)) + (s)))->head |= PINUSE_BIT)
#define set_inuse_and_pinuse(M, p, s)                                                              \
    ((p)->head = (s | PINUSE_BIT | CINUSE_BIT), ((mchunkptr)(((char*)(p)) + (s)))->head |= PINUSE_BIT)
#define set_size_and_pinuse_of_inuse_chunk(M, p, s) ((p)->head = (s | PINUSE_BIT | CINUSE_BIT))

// Link a free chunk into a smallbin
#define insert_small_chunk(M, P, S)                                                                \
    {                                                                                              \
        bindex_t I = small_index(S);                                                               \
        mchunkptr B = smallbin_at(M, I);                                                           \
        mchunkptr F = B;                                                                           \
        assert(S >= MIN_CHUNK_SIZE);                                                               \
        if (!smallmap_is_marked(M, I))                                                             \
            mark_smallmap(M, I);                                                                   \
        else if (RTCHECK(ok_address(M, B->fd)))                                                    \
            F = B->fd;                                                                             \
        else {                                                                                     \
            CORRUPTION_ERROR_ACTION(M);                                                            \
        }                                                                                          \
        B->fd = P;                                                                                 \
        F->bk = P;                                                                                 \
        P->fd = F;                                                                                 \
        P->bk = B;                                                                                 \
    }

// Unlink a chunk from a smallbin
#define unlink_small_chunk(M, P, S)                                                                \
    {                                                                                              \
        mchunkptr F = P->fd;                                                                       \
        mchunkptr B = P->bk;                                                                       \
        bindex_t I = small_index(S);                                                               \
        assert(P != B);                                                                            \
        assert(P != F);                                                                            \
        assert(chunksize(P) == small_index2size(I));                                               \
        if (F == B)                                                                                \
            clear_smallmap(M, I);                                                                  \
        else if (RTCHECK((F == smallbin_at(M, I) || ok_address(M, F)) &&                           \
                         (B == smallbin_at(M, I) || ok_address(M, B)))) {                          \
            F->bk = B;                                                                             \
            B->fd = F;                                                                             \
        }                                                                                          \
        else {                                                                                     \
            CORRUPTION_ERROR_ACTION(M);                                                            \
        }                                                                                          \
    }

// Unlink the first chunk from a smallbin
#define unlink_first_small_chunk(M, B, P, I)                                                       \
    {                                                                                              \
        mchunkptr F = P->fd;                                                                       \
        assert(P != B);                                                                            \
        assert(P != F);                                                                            \
        assert(chunksize(P) == small_index2size(I));                                               \
        if (B == F)                                                                                \
            clear_smallmap(M, I);                                                                  \
        else if (RTCHECK(ok_address(M, F))) {                                                      \
            B->fd = F;                                                                             \
            F->bk = B;                                                                             \
        }                                                                                          \
        else {                                                                                     \
            CORRUPTION_ERROR_ACTION(M);                                                            \
        }                                                                                          \
    }

// Replace dv node, binning the old one
#define replace_dv(M, P, S)                                                                        \
    {                                                                                              \
        size_t DVS = M->dvsize;                                                                    \
        if (DVS != 0) {                                                                            \
            mchunkptr DV = M->dv;                                                                  \
            assert(is_small(DVS));                                                                 \
            insert_small_chunk(M, DV, DVS);                                                        \
        }                                                                                          \
        M->dvsize = S;                                                                             \
        M->dv = P;                                                                                 \
    }

// Insert chunk into tree
#define insert_large_chunk(M, X, S)                                                                \
    {                                                                                              \
        tbinptr* H;                                                                                \
        bindex_t I;                                                                                \
        compute_tree_index(S, I);                                                                  \
        H = treebin_at(M, I);                                                                      \
        X->index = I;                                                                              \
        X->child[0] = X->child[1] = 0;                                                             \
        if (!treemap_is_marked(M, I)) {                                                            \
            mark_treemap(M, I);                                                                    \
            *H = X;                                                                                \
            X->parent = (tchunkptr)H;                                                              \
            X->fd = X->bk = X;                                                                     \
        }                                                                                          \
        else {                                                                                     \
            tchunkptr T = *H;                                                                      \
            size_t K = S << leftshift_for_tree_index(I);                                           \
            for (;;) {                                                                             \
                if (chunksize(T) != S) {                                                           \
                    tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]);          \
                    K <<= 1;                                                                       \
                    if (*C != 0)                                                                   \
                        T = *C;                                                                    \
                    else if (RTCHECK(ok_address(M, C))) {                                          \
                        *C = X;                                                                    \
                        X->parent = T;                                                             \
                        X->fd = X->bk = X;                                                         \
                        break;                                                                     \
                    }                                                                              \
                    else {                                                                         \
                        CORRUPTION_ERROR_ACTION(M);                                                \
                        break;                                                                     \
                    }                                                                              \
                }                                                                                  \
                else {                                                                             \
                    tchunkptr F = T->fd;                                                           \
                    if (RTCHECK(ok_address(M, T) && ok_address(M, F))) {                           \
                        T->fd = F->bk = X;                                                         \
                        X->fd = F;                                                                 \
                        X->bk = T;                                                                 \
                        X->parent = 0;                                                             \
                        break;                                                                     \
                    }                                                                              \
                    else {                                                                         \
                        CORRUPTION_ERROR_ACTION(M);                                                \
                        break;                                                                     \
                    }                                                                              \
                }                                                                                  \
            }                                                                                      \
        }                                                                                          \
    }

// Unlink steps: replace X with its last descendant (or bk sibling), then fix parent/children.
#define unlink_large_chunk(M, X)                                                                   \
    {                                                                                              \
        tchunkptr XP = X->parent;                                                                  \
        tchunkptr R;                                                                               \
        if (X->bk != X) {                                                                          \
            tchunkptr F = X->fd;                                                                   \
            R = X->bk;                                                                             \
            if (RTCHECK(ok_address(M, F))) {                                                       \
                F->bk = R;                                                                         \
                R->fd = F;                                                                         \
            }                                                                                      \
            else {                                                                                 \
                CORRUPTION_ERROR_ACTION(M);                                                        \
            }                                                                                      \
        }                                                                                          \
        else {                                                                                     \
            tchunkptr* RP;                                                                         \
            if (((R = *(RP = &(X->child[1]))) != 0) || ((R = *(RP = &(X->child[0]))) != 0)) {      \
                tchunkptr* CP;                                                                     \
                while ((*(CP = &(R->child[1])) != 0) || (*(CP = &(R->child[0])) != 0)) {           \
                    R = *(RP = CP);                                                                \
                }                                                                                  \
                if (RTCHECK(ok_address(M, RP)))                                                    \
                    *RP = 0;                                                                       \
                else {                                                                             \
                    CORRUPTION_ERROR_ACTION(M);                                                    \
                }                                                                                  \
            }                                                                                      \
        }                                                                                          \
        if (XP != 0) {                                                                             \
            tbinptr* H = treebin_at(M, X->index);                                                  \
            if (X == *H) {                                                                         \
                if ((*H = R) == 0)                                                                 \
                    clear_treemap(M, X->index);                                                    \
            }                                                                                      \
            else if (RTCHECK(ok_address(M, XP))) {                                                 \
                if (XP->child[0] == X)                                                             \
                    XP->child[0] = R;                                                              \
                else                                                                               \
                    XP->child[1] = R;                                                              \
            }                                                                                      \
            else                                                                                   \
                CORRUPTION_ERROR_ACTION(M);                                                        \
            if (R != 0) {                                                                          \
                if (RTCHECK(ok_address(M, R))) {                                                   \
                    tchunkptr C0, C1;                                                              \
                    R->parent = XP;                                                                \
                    if ((C0 = X->child[0]) != 0) {                                                 \
                        if (RTCHECK(ok_address(M, C0))) {                                          \
                            R->child[0] = C0;                                                      \
                            C0->parent = R;                                                        \
                        }                                                                          \
                        else                                                                       \
                            CORRUPTION_ERROR_ACTION(M);                                            \
                    }                                                                              \
                    if ((C1 = X->child[1]) != 0) {                                                 \
                        if (RTCHECK(ok_address(M, C1))) {                                          \
                            R->child[1] = C1;                                                      \
                            C1->parent = R;                                                        \
                        }                                                                          \
                        else                                                                       \
                            CORRUPTION_ERROR_ACTION(M);                                            \
                    }                                                                              \
                }                                                                                  \
                else                                                                               \
                    CORRUPTION_ERROR_ACTION(M);                                                    \
            }                                                                                      \
        }                                                                                          \
    }

#define insert_chunk(M, P, S)                                                                      \
    if (is_small(S))                                                                               \
        insert_small_chunk(M, P, S) else {                                                         \
            tchunkptr TP = (tchunkptr)(P);                                                         \
            insert_large_chunk(M, TP, S);                                                          \
        }

#define unlink_chunk(M, P, S)                                                                      \
    if (is_small(S))                                                                               \
        unlink_small_chunk(M, P, S) else {                                                         \
            tchunkptr TP = (tchunkptr)(P);                                                         \
            unlink_large_chunk(M, TP);                                                             \
        }

// ------------------------------------------------------------------------------------------------
// Initialisation

// Inlined into sys_alloc. Studio edit: fixed Xenon page/granularity, unconditional magic, and no
// gm->mflags store (stock sets it here under "if (mparams.magic == 0)").
static int init_mparams(void)
{
    if (mparams.page_size == 0) {
        size_t s;

        mparams.mmap_threshold = DEFAULT_MMAP_THRESHOLD;
        mparams.trim_threshold = DEFAULT_TRIM_THRESHOLD;
#if MORECORE_CONTIGUOUS
        mparams.default_mflags = USE_LOCK_BIT | USE_MMAP_BIT;
#else
        mparams.default_mflags = USE_LOCK_BIT | USE_MMAP_BIT | USE_NONCONTIGUOUS_BIT;
#endif
        s = (size_t)0x58585858U;
        mparams.magic = s;

        mparams.page_size = malloc_getpagesize;
        mparams.granularity = ((DEFAULT_GRANULARITY != 0) ? DEFAULT_GRANULARITY : mparams.page_size);
    }
    return 0;
}

// Directly mmapped chunks. retail 8237DC08
static void* mmap_alloc(mstate m, size_t nb)
{
    size_t mmsize = granularity_align(nb + SIX_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    if (mmsize > nb) { // Check for wrap around 0
        char* mm = (char*)(DIRECT_MMAP(mmsize));
        if (mm != CMFAIL) {
            size_t offset = align_offset(chunk2mem(mm));
            size_t psize = mmsize - offset - MMAP_FOOT_PAD;
            mchunkptr p = (mchunkptr)(mm + offset);
            p->prev_foot = offset | IS_MMAPPED_BIT;
            (p)->head = (psize | CINUSE_BIT);
            mark_inuse_foot(m, p, psize);
            chunk_plus_offset(p, psize)->head = FENCEPOST_HEAD;
            chunk_plus_offset(p, psize + SIZE_T_SIZE)->head = 0;

            if (mm < m->least_addr)
                m->least_addr = mm;
            if ((m->footprint += mmsize) > m->max_footprint)
                m->max_footprint = m->footprint;
            assert(is_aligned(chunk2mem(p)));
            check_mmapped_chunk(m, p);
            return chunk2mem(p);
        }
    }
    return 0;
}

// Initialize top chunk and its size (inlined)
static void init_top(mstate m, mchunkptr p, size_t psize)
{
    // Ensure alignment
    size_t offset = align_offset(chunk2mem(p));
    p = (mchunkptr)((char*)p + offset);
    psize -= offset;

    m->top = p;
    m->topsize = psize;
    p->head = psize | PINUSE_BIT;
    // set size of fake trailing chunk holding overhead space only once
    chunk_plus_offset(p, psize)->head = TOP_FOOT_SIZE;
    m->trim_check = mparams.trim_threshold; // reset on each update
}

// Initialize bins for a new mstate that is otherwise zeroed out (inlined)
static void init_bins(mstate m)
{
    // Establish circular links for smallbins
    bindex_t i;
    for (i = 0; i < NSMALLBINS; ++i) {
        sbinptr bin = smallbin_at(m, i);
        bin->fd = bin->bk = bin;
    }
}

// Allocate chunk and prepend remainder with chunk in successor base. retail 8237DD00
static void* prepend_alloc(mstate m, char* newbase, char* oldbase, size_t nb)
{
    mchunkptr p = align_as_chunk(newbase);
    mchunkptr oldfirst = align_as_chunk(oldbase);
    size_t psize = (char*)oldfirst - (char*)p;
    mchunkptr q = chunk_plus_offset(p, nb);
    size_t qsize = psize - nb;
    set_size_and_pinuse_of_inuse_chunk(m, p, nb);

    assert((char*)oldfirst > (char*)q);
    assert(pinuse(oldfirst));
    assert(qsize >= MIN_CHUNK_SIZE);

    // consolidate remainder with first chunk of old base
    if (oldfirst == m->top) {
        size_t tsize = m->topsize += qsize;
        m->top = q;
        q->head = tsize | PINUSE_BIT;
        check_top_chunk(m, q);
    }
    else if (oldfirst == m->dv) {
        size_t dsize = m->dvsize += qsize;
        m->dv = q;
        set_size_and_pinuse_of_free_chunk(q, dsize);
    }
    else {
        if (!cinuse(oldfirst)) {
            size_t nsize = chunksize(oldfirst);
            unlink_chunk(m, oldfirst, nsize);
            oldfirst = chunk_plus_offset(oldfirst, nsize);
            qsize += nsize;
        }
        set_free_with_pinuse(q, qsize, oldfirst);
        insert_chunk(m, q, qsize);
        check_free_chunk(m, q);
    }

    check_malloced_chunk(m, chunk2mem(p), nb);
    return chunk2mem(p);
}

// Add a segment to hold a new noncontiguous region. retail 8237E0F8
static void add_segment(mstate m, char* tbase, size_t tsize, flag_t mmapped)
{
    // Determine locations and sizes of segment, fenceposts, old top
    char* old_top = (char*)m->top;
    msegmentptr oldsp = segment_holding(m, old_top);
    char* old_end = oldsp->base + oldsp->size;
    size_t ssize = pad_request(sizeof(struct malloc_segment));
    char* rawsp = old_end - (ssize + FOUR_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    size_t offset = align_offset(chunk2mem(rawsp));
    char* asp = rawsp + offset;
    char* csp = (asp < (old_top + MIN_CHUNK_SIZE)) ? old_top : asp;
    mchunkptr sp = (mchunkptr)csp;
    msegmentptr ss = (msegmentptr)(chunk2mem(sp));
    mchunkptr tnext = chunk_plus_offset(sp, ssize);
    mchunkptr p = tnext;
    int nfences = 0;

    // reset top to new space
    init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);

    // Set up segment record
    assert(is_aligned(ss));
    set_size_and_pinuse_of_inuse_chunk(m, sp, ssize);
    *ss = m->seg; // Push current record
    m->seg.base = tbase;
    m->seg.size = tsize;
    m->seg.sflags = mmapped;
    m->seg.next = ss;

    // Insert trailing fenceposts
    for (;;) {
        mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
        p->head = FENCEPOST_HEAD;
        ++nfences;
        if ((char*)(&(nextp->head)) < old_end)
            p = nextp;
        else
            break;
    }
    assert(nfences >= 2);

    // Insert the rest of old top into a bin as an ordinary free chunk
    if (csp != old_top) {
        mchunkptr q = (mchunkptr)old_top;
        size_t psize = csp - old_top;
        mchunkptr tn = chunk_plus_offset(q, psize);
        set_free_with_pinuse(q, psize, tn);
        insert_chunk(m, q, psize);
    }

    check_top_chunk(m, m->top);
}

// ------------------------------------------------------------------------------------------------
// System allocation

// Get memory from system using MMAP. retail 8237E400
static void* sys_alloc(mstate m, size_t nb)
{
    char* tbase = CMFAIL;
    size_t tsize = 0;
    flag_t mmap_flag = 0;

    init_mparams();

    // Directly map large chunks
    if (use_mmap(m) && nb >= mparams.mmap_threshold) {
        void* mem = mmap_alloc(m, nb);
        if (mem != 0)
            return mem;
    }

    if (HAVE_MMAP && tbase == CMFAIL) { // Try MMAP
        size_t req = nb + TOP_FOOT_SIZE + SIZE_T_ONE;
        size_t rsize = granularity_align(req);
        if (rsize > nb) { // Fail if wraps around zero
            char* mp = (char*)(CALL_MMAP(rsize));
            if (mp != CMFAIL) {
                tbase = mp;
                tsize = rsize;
                mmap_flag = IS_MMAPPED_BIT;
            }
        }
    }

    if (tbase != CMFAIL) {

        if ((m->footprint += tsize) > m->max_footprint)
            m->max_footprint = m->footprint;

        if (!is_initialized(m)) { // first-time initialization
            m->seg.base = m->least_addr = tbase;
            m->seg.size = tsize;
            m->seg.sflags = mmap_flag;
            m->magic = mparams.magic;
            m->mflags = mparams.default_mflags; // studio edit (see init_mparams)
            init_bins(m);
            if (is_global(m))
                init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);
            else {
                // Offset top by embedded malloc_state
                mchunkptr mn = next_chunk(mem2chunk(m));
                init_top(m, mn, (size_t)((tbase + tsize) - (char*)mn) - TOP_FOOT_SIZE);
            }
        }

        else {
            // Try to merge with an existing segment
            msegmentptr sp = &m->seg;
            while (sp != 0 && tbase != sp->base + sp->size)
                sp = sp->next;
            if (sp != 0 && (sp->sflags & IS_MMAPPED_BIT) == mmap_flag && segment_holds(sp, m->top)) { // append
                sp->size += tsize;
                init_top(m, m->top, m->topsize + tsize);
            }
            else {
                if (tbase < m->least_addr)
                    m->least_addr = tbase;
                sp = &m->seg;
                while (sp != 0 && sp->base != tbase + tsize)
                    sp = sp->next;
                if (sp != 0 && (sp->sflags & IS_MMAPPED_BIT) == mmap_flag) {
                    char* oldbase = sp->base;
                    sp->base = tbase;
                    sp->size += tsize;
                    return prepend_alloc(m, tbase, oldbase, nb);
                }
                else
                    add_segment(m, tbase, tsize, mmap_flag);
            }
        }

        if (nb < m->topsize) { // Allocate from new or extended top space
            size_t rsize = m->topsize -= nb;
            mchunkptr p = m->top;
            mchunkptr r = m->top = chunk_plus_offset(p, nb);
            r->head = rsize | PINUSE_BIT;
            set_size_and_pinuse_of_inuse_chunk(m, p, nb);
            check_top_chunk(m, m->top);
            check_malloced_chunk(m, chunk2mem(p), nb);
            return chunk2mem(p);
        }
    }

    MALLOC_FAILURE_ACTION;
    return 0;
}

// Unmap and unlink any mmapped segments that don't contain used chunks (inlined into sys_trim).
// Studio rewrite of the stock loop: pred starts at 0 rather than &m->seg (so the first segment after
// m->seg is never released), the top chunk is never released, and a segment is only released when the
// predecessor's segment record lives inside it. That record is copied into sp's record slot before the
// unmap, and whichever link pointed at the old record is redirected to sp's slot.
static __forceinline size_t release_unused_segments(mstate m)
{
    size_t released = 0;
    msegmentptr pred = 0;
    msegmentptr sp = m->seg.next;
    while (sp != 0) {
        char* base = sp->base;
        size_t size = sp->size;
        msegmentptr next = sp->next;
        if (is_mmapped_segment(sp)) {
            mchunkptr p = align_as_chunk(base);
            size_t psize = chunksize(p);
            // Can unmap if first chunk holds entire segment and not pinned
            if (!cinuse(p) && p != m->top && segment_holds(sp, pred) &&
                (char*)p + psize >= base + size - TOP_FOOT_SIZE) {
                tchunkptr tp = (tchunkptr)p;
                char* predbase = pred->base;
                size_t predsize = pred->size;
                flag_t predflags = pred->sflags;
                if (p == m->dv) {
                    m->dv = 0;
                    m->dvsize = 0;
                }
                else {
                    unlink_large_chunk(m, tp);
                }
                if (CALL_MUNMAP(base, size) == 0) {
                    msegmentptr link;
                    for (link = &m->seg; link != 0; link = link->next) {
                        if (link->next == pred) {
                            link->next = sp;
                            break;
                        }
                    }
                    released += size;
                    sp->base = predbase;
                    sp->size = predsize;
                    sp->next = next;
                    sp->sflags = predflags;
                    m->footprint -= size;
                }
                else { // back out if cannot unmap
                    insert_large_chunk(m, tp, psize);
                }
            }
        }
        pred = sp;
        sp = next;
    }
    return released;
}

// retail 8237E748. Studio edit: no "pad < MAX_REQUEST" guard, no extern-segment test, and
// release_unused_segments runs only for non-contiguous heaps.
static int sys_trim(mstate m, size_t pad)
{
    size_t released = 0;
    if (is_initialized(m)) {
        pad += TOP_FOOT_SIZE; // ensure enough room for segment overhead

        if (m->topsize > pad) {
            // Shrink top space in granularity-size units, keeping at least one
            size_t unit = mparams.granularity;
            size_t extra = ((m->topsize - pad + (unit - SIZE_T_ONE)) / unit - SIZE_T_ONE) * unit;
            msegmentptr sp = segment_holding(m, (char*)m->top);

            if (is_mmapped_segment(sp)) {
                if (HAVE_MMAP && sp->size >= extra && !has_segment_link(m, sp)) { // can't shrink if pinned
                    size_t newsize = sp->size - extra;
                    // Prefer mremap, fall back to munmap
                    if ((CALL_MREMAP(sp->base, sp->size, newsize, 0) != MFAIL) ||
                        (CALL_MUNMAP(sp->base + newsize, extra) == 0)) {
                        released = extra;
                    }
                }
            }

            if (released != 0) {
                sp->size -= released;
                m->footprint -= released;
                init_top(m, m->top, m->topsize - released);
                check_top_chunk(m, m->top);
            }
        }

        // Unmap any unused mmapped segments
        if (HAVE_MMAP && use_noncontiguous(m))
            released += release_unused_segments(m);

        // On failure, disable autotrim to avoid repeated failed future calls
        if (released == 0)
            m->trim_check = MAX_SIZE_T;
    }

    return (released != 0) ? 1 : 0;
}

// ------------------------------------------------------------------------------------------------
// malloc support

// allocate a large request from the best fitting chunk in a treebin. retail 8237EC88
static void* tmalloc_large(mstate m, size_t nb)
{
    tchunkptr v = 0;
    size_t rsize = 0 - nb; // Unsigned negation
    tchunkptr t;
    bindex_t idx;
    compute_tree_index(nb, idx);

    if ((t = *treebin_at(m, idx)) != 0) {
        // Traverse tree for this bin looking for node with size == nb
        size_t sizebits = nb << leftshift_for_tree_index(idx);
        tchunkptr rst = 0; // The deepest untaken right subtree
        for (;;) {
            tchunkptr rt;
            size_t trem = chunksize(t) - nb;
            if (trem < rsize) {
                v = t;
                if ((rsize = trem) == 0)
                    break;
            }
            rt = t->child[1];
            t = t->child[(sizebits >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1];
            if (rt != 0 && rt != t)
                rst = rt;
            if (t == 0) {
                t = rst; // set t to least subtree holding sizes > nb
                break;
            }
            sizebits <<= 1;
        }
    }

    if (t == 0 && v == 0) { // set t to root of next non-empty treebin
        binmap_t leftbits = left_bits(idx2bit(idx)) & m->treemap;
        if (leftbits != 0) {
            bindex_t i;
            binmap_t leastbit = least_bit(leftbits);
            compute_bit2idx(leastbit, i);
            t = *treebin_at(m, i);
        }
    }

    while (t != 0) { // find smallest of tree or subtree
        size_t trem = chunksize(t) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
        t = leftmost_child(t);
    }

    //  If dv is a better fit, return 0 so malloc will use it
    if (v != 0 && rsize < (size_t)(m->dvsize - nb)) {
        if (RTCHECK(ok_address(m, v))) { // split
            mchunkptr r = chunk_plus_offset(v, nb);
            assert(chunksize(v) == rsize + nb);
            if (RTCHECK(ok_next(v, r))) {
                unlink_large_chunk(m, v);
                if (rsize < MIN_CHUNK_SIZE)
                    set_inuse_and_pinuse(m, v, (rsize + nb));
                else {
                    set_size_and_pinuse_of_inuse_chunk(m, v, nb);
                    set_size_and_pinuse_of_free_chunk(r, rsize);
                    insert_chunk(m, r, rsize);
                }
                return chunk2mem(v);
            }
        }
        CORRUPTION_ERROR_ACTION(m);
    }
    return 0;
}

// allocate a small request from the best fitting chunk in a treebin. retail 8237F1C8
static void* tmalloc_small(mstate m, size_t nb)
{
    tchunkptr t, v;
    size_t rsize;
    bindex_t i;
    binmap_t leastbit = least_bit(m->treemap);
    compute_bit2idx(leastbit, i);

    v = t = *treebin_at(m, i);
    rsize = chunksize(t) - nb;

    while ((t = leftmost_child(t)) != 0) {
        size_t trem = chunksize(t) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
    }

    if (RTCHECK(ok_address(m, v))) {
        mchunkptr r = chunk_plus_offset(v, nb);
        assert(chunksize(v) == rsize + nb);
        if (RTCHECK(ok_next(v, r))) {
            unlink_large_chunk(m, v);
            if (rsize < MIN_CHUNK_SIZE)
                set_inuse_and_pinuse(m, v, (rsize + nb));
            else {
                set_size_and_pinuse_of_inuse_chunk(m, v, nb);
                set_size_and_pinuse_of_free_chunk(r, rsize);
                replace_dv(m, r, rsize);
            }
            return chunk2mem(v);
        }
    }

    CORRUPTION_ERROR_ACTION(m);
    return 0;
}

// ------------------------------------------------------------------------------------------------
// Public routines

// retail 8237F440
void* dlmalloc(size_t bytes)
{
    /*
       Basic algorithm:
       If a small request (< 256 bytes minus per-chunk overhead):
         1. If one exists, use a remainderless chunk in associated smallbin.
         2. If it is big enough, use the dv chunk, which is normally the
            chunk adjacent to the one used for the most recent small request.
         3. If one exists, split the smallest available chunk in a bin,
            saving remainder in dv.
         4. If it is big enough, use the top chunk.
         5. If available, get memory from system and use it
       Otherwise, for a large request:
         1. Find the smallest available binned chunk that fits, and use it
            if it is better fitting than dv chunk, splitting if necessary.
         2. If better fitting than any binned chunk, use the dv chunk.
         3. If it is big enough, use the top chunk.
         4. If request size >= mmap threshold, try to directly mmap this chunk.
         5. If available, get memory from system and use it
    */

    if (!PREACTION(gm)) {
        void* mem;
        size_t nb;
        if (bytes <= MAX_SMALL_REQUEST) {
            bindex_t idx;
            binmap_t smallbits;
            nb = (bytes < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(bytes);
            idx = small_index(nb);
            smallbits = gm->smallmap >> idx;

            if ((smallbits & 0x3U) != 0) { // Remainderless fit to a smallbin.
                mchunkptr b, p;
                idx += ~smallbits & 1; // Uses next bin if idx empty
                b = smallbin_at(gm, idx);
                p = b->fd;
                assert(chunksize(p) == small_index2size(idx));
                unlink_first_small_chunk(gm, b, p, idx);
                set_inuse_and_pinuse(gm, p, small_index2size(idx));
                mem = chunk2mem(p);
                check_malloced_chunk(gm, mem, nb);
                goto postaction;
            }

            else if (nb > gm->dvsize) {
                if (smallbits != 0) { // Use chunk in next nonempty smallbin
                    mchunkptr b, p, r;
                    size_t rsize;
                    bindex_t i;
                    binmap_t leftbits = (smallbits << idx) & left_bits(idx2bit(idx));
                    binmap_t leastbit = least_bit(leftbits);
                    compute_bit2idx(leastbit, i);
                    b = smallbin_at(gm, i);
                    p = b->fd;
                    assert(chunksize(p) == small_index2size(i));
                    unlink_first_small_chunk(gm, b, p, i);
                    rsize = small_index2size(i) - nb;
                    // Fit here cannot be remainderless if 4byte sizes
                    if (SIZE_T_SIZE != 4 && rsize < MIN_CHUNK_SIZE)
                        set_inuse_and_pinuse(gm, p, small_index2size(i));
                    else {
                        set_size_and_pinuse_of_inuse_chunk(gm, p, nb);
                        r = chunk_plus_offset(p, nb);
                        set_size_and_pinuse_of_free_chunk(r, rsize);
                        replace_dv(gm, r, rsize);
                    }
                    mem = chunk2mem(p);
                    check_malloced_chunk(gm, mem, nb);
                    goto postaction;
                }

                else if (gm->treemap != 0 && (mem = tmalloc_small(gm, nb)) != 0) {
                    check_malloced_chunk(gm, mem, nb);
                    goto postaction;
                }
            }
        }
        else if (bytes >= MAX_REQUEST)
            nb = MAX_SIZE_T; // Too big to allocate. Force failure (in sys alloc)
        else {
            nb = pad_request(bytes);
            if (gm->treemap != 0 && (mem = tmalloc_large(gm, nb)) != 0) {
                check_malloced_chunk(gm, mem, nb);
                goto postaction;
            }
        }

        if (nb <= gm->dvsize) {
            size_t rsize = gm->dvsize - nb;
            mchunkptr p = gm->dv;
            if (rsize >= MIN_CHUNK_SIZE) { // split dv
                mchunkptr r = gm->dv = chunk_plus_offset(p, nb);
                gm->dvsize = rsize;
                set_size_and_pinuse_of_free_chunk(r, rsize);
                set_size_and_pinuse_of_inuse_chunk(gm, p, nb);
            }
            else { // exhaust dv
                size_t dvs = gm->dvsize;
                gm->dvsize = 0;
                gm->dv = 0;
                set_inuse_and_pinuse(gm, p, dvs);
            }
            mem = chunk2mem(p);
            check_malloced_chunk(gm, mem, nb);
            goto postaction;
        }

        else if (nb < gm->topsize) { // Split top
            size_t rsize = gm->topsize -= nb;
            mchunkptr p = gm->top;
            mchunkptr r = gm->top = chunk_plus_offset(p, nb);
            r->head = rsize | PINUSE_BIT;
            set_size_and_pinuse_of_inuse_chunk(gm, p, nb);
            mem = chunk2mem(p);
            check_top_chunk(gm, gm->top);
            check_malloced_chunk(gm, mem, nb);
            goto postaction;
        }

        mem = sys_alloc(gm, nb);

    postaction:
        POSTACTION(gm);
        return mem;
    }

    return 0;
}

// retail 8237F740
void dlfree(void* mem)
{
    /*
       Consolidate freed chunks with preceeding or succeeding bordering
       free chunks, if they exist, and then place in a bin.  Intermixed
       with special cases for top, dv, mmapped chunks, and usage errors.
    */

    if (mem != 0) {
        mchunkptr p = mem2chunk(mem);
#define fm gm
        if (!PREACTION(fm)) {
            check_inuse_chunk(fm, p);
            if (RTCHECK(ok_address(fm, p) && ok_cinuse(p))) {
                size_t psize = chunksize(p);
                mchunkptr next = chunk_plus_offset(p, psize);
                if (!pinuse(p)) {
                    size_t prevsize = p->prev_foot;
                    if ((prevsize & IS_MMAPPED_BIT) != 0) {
                        prevsize &= ~IS_MMAPPED_BIT;
                        psize += prevsize + MMAP_FOOT_PAD;
                        if (CALL_MUNMAP((char*)p - prevsize, psize) == 0)
                            fm->footprint -= psize;
                        goto postaction;
                    }
                    else {
                        mchunkptr prev = chunk_minus_offset(p, prevsize);
                        psize += prevsize;
                        p = prev;
                        if (RTCHECK(ok_address(fm, prev))) { // consolidate backward
                            if (p != fm->dv) {
                                unlink_chunk(fm, p, prevsize);
                            }
                            else if ((next->head & INUSE_BITS) == INUSE_BITS) {
                                fm->dvsize = psize;
                                set_free_with_pinuse(p, psize, next);
                                goto postaction;
                            }
                        }
                        else
                            goto erroraction;
                    }
                }

                if (RTCHECK(ok_next(p, next) && ok_pinuse(next))) {
                    if (!cinuse(next)) { // consolidate forward
                        if (next == fm->top) {
                            size_t tsize = fm->topsize += psize;
                            fm->top = p;
                            p->head = tsize | PINUSE_BIT;
                            if (p == fm->dv) {
                                fm->dv = 0;
                                fm->dvsize = 0;
                            }
                            if (should_trim(fm, tsize))
                                sys_trim(fm, 0);
                            goto postaction;
                        }
                        else if (next == fm->dv) {
                            size_t dsize = fm->dvsize += psize;
                            fm->dv = p;
                            set_size_and_pinuse_of_free_chunk(p, dsize);
                            goto postaction;
                        }
                        else {
                            size_t nsize = chunksize(next);
                            psize += nsize;
                            unlink_chunk(fm, next, nsize);
                            set_size_and_pinuse_of_free_chunk(p, psize);
                            if (p == fm->dv) {
                                fm->dvsize = psize;
                                goto postaction;
                            }
                        }
                    }
                    else
                        set_free_with_pinuse(p, psize, next);
                    insert_chunk(fm, p, psize);
                    check_free_chunk(fm, p);
                    goto postaction;
                }
            }
        erroraction:
            USAGE_ERROR_ACTION(fm, p);
        postaction:
            POSTACTION(fm);
        }
    }
#undef fm
}

// Stock malloc.c. Nothing in retail calls it (the linker dropped it), but it was compiled: it is the
// second sys_trim caller that stops LTCG from folding dlfree's pad of 0 into sys_trim (retail keeps
// `pad + TOP_FOOT_SIZE` in a register).
int dlmalloc_trim(size_t pad)
{
    int result = 0;
    if (!PREACTION(gm)) {
        result = sys_trim(gm, pad);
        POSTACTION(gm);
    }
    return result;
}
