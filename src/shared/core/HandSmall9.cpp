// Hand-decompiled small functions, batch 9 (PROVISIONAL names).

typedef void (*VFn)(void*);
typedef void (*VFn1)(void*, int);
typedef unsigned char (*VFnB)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void Free_82381960(unsigned p, unsigned tag);
static inline void FreeIf(unsigned p, unsigned tag)
{
    if (!(p == 0)) {
        Free_82381960(p, tag);
    }
}
void FreeTwoBuffers(unsigned* p) // retail 82753C88
{
    FreeIf(p[1], 0x24810000);
    FreeIf(p[0], 0x24810000);
}

extern void Handle_8241DC90(void* p);
void QueryChildThenHandle(char* p) // retail 8241D110
{
    unsigned char c = ((VFnB)VSLOT(*(void**)(p + 0x1c), 8))(*(void**)(p + 0x1c));
    if (c != 0) {
        Handle_8241DC90(p);
    }
}

extern void Cleanup_829AE848(void* a, unsigned b);
void DestroyWithCleanup2(unsigned* p) // retail 8297CE40
{
    Cleanup_829AE848(p + 0xc, p[2]);
    ((VFn1)VSLOT(p, 0))(p, 1);
}

extern void Release_8282DC28(void* self, unsigned p);
void ReleaseAndClear3(unsigned* p) // retail 82823CD8
{
    if (p[0] != 0) {
        Release_8282DC28(p, p[0]);
        p[0] = 0;
    }
    p[1] = 0;
    p[2] = 0;
}
