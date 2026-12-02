// Hand-decompiled small functions, batch 6 (PROVISIONAL names). Objects are accessed by raw offset where the type is unknown.

typedef void (*VFn)(void*);
typedef unsigned char (*VFnB)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern int Check_82A54D10(void* p);

void ClearPendingIfReady(char* p) // retail 82A55958
{
    if (Check_82A54D10(p + 0x10) >= 0) {
        *(short*)(p + 0x6c) = 1;
        *(short*)(p + 0x6e) = 1;
    }
}

extern unsigned g_Table_82055E50[];
void SetPendingFromTable(char* p) // retail 82A58148
{
    if (Check_82A54D10(p + 0x10) >= 0) {
        unsigned v = g_Table_82055E50[*(unsigned char*)(p + 0xc4)];
        *(short*)(p + 0x6e) = 1;
        *(unsigned short*)(p + 0x6c) = (unsigned short)*(unsigned char*)(p + 0xc5) * (short)v;
    }
}

extern void Base_82939078(void* p);
extern void Extra_826BB928(void* p);
void ReleaseExtraIfSet(char* p) // retail 82939148
{
    Base_82939078(p);
    if (*(unsigned*)(p + 8) != 0) {
        Extra_826BB928(p);
    }
}

struct IQuery { virtual void v0(); };
bool IsNotFlagSlot0xC4(void* p) // retail 822A5C20
{
    unsigned char c = ((VFnB)VSLOT(p, 0xc4))(p);
    return !(c == 0);
}

extern void Base_822DF0F8(void* p);
extern void Update_82312640(void* p, int a);
void UpdateFlagged(char* p) // retail 82311E90
{
    if (((*(unsigned*)(p + 0x20) >> 0x1e) & 1) != 0 && *(char*)(p + 0x5a) != 0) {
        *(char*)(p + 0x5b) = 1;
        Update_82312640(p, 0);
    }
    Base_822DF0F8(p);
}

void MaybeFire(char* p) // retail 8229B430 (slot 0x3f0 = query, 0x3fc = fire)
{
    if ((*(unsigned char*)(p + 0xbb) & 2) != 0) {
        unsigned char c = ((VFnB)VSLOT(p, 0x3f0))(p);
        if (c != 0) {
            ((VFn)VSLOT(p, 0x3fc))(p);
        }
    }
}

void CallChild3AndSelf15(unsigned* p) // retail 821911D8
{
    void* child = (void*)p[0x30];
    ((void (*)(void*, int))VSLOT(child, 0xc))(child, 1);
    ((VFn)VSLOT(p, 0x3c))(p);
}

extern void* g_Device_82D00684;
extern void Set_826AF038(void* dev, int a, unsigned b, unsigned c);
extern void Set_826B1D30(void* dev, int a, unsigned b, int c, int d, int e);
extern void Set_826B1E50(void* dev, unsigned a);
void ApplyRenderState(char* p) // retail 82719638
{
    Set_826AF038(g_Device_82D00684, 3, *(unsigned*)(p + 0x1080), 0x10000000);
    if (*(short*)(*(char**)(p + 0x1030) + 0x10) != 0) {
        Set_826B1D30(g_Device_82D00684, 0, *(unsigned*)(p + 0x1034), 0, 0x14, 1);
        Set_826B1E50(g_Device_82D00684, *(unsigned*)(p + 0x103c));
    }
}

extern char* Get_821FA3D8();
// Not byte-matched: retail returns a normalised bool via a wrapper around this body.
unsigned char IsMode1() // retail 82632728
{
    char* o = Get_821FA3D8();
    unsigned char r;
    if (*(unsigned*)(o + 0x1c0) == 0 || (r = 1, *(unsigned*)(o + 0x1c0) != 1)) {
        r = 0;
    }
    return r;
}

extern void Grow_8294EB50(void* v, int n);
void PushBackMember10(char* src, int* vec) // retail 829EC888 (vec: [0]=data, [1]=size, [2]=capacity|flags)
{
    unsigned v = *(unsigned*)(src + 0x10);
    if (vec[1] == (vec[2] & 0x3fffffff)) {
        Grow_8294EB50(vec, 4);
    }
    *(unsigned*)(vec[1] * 4 + vec[0]) = v;
    vec[1] = vec[1] + 1;
}

void SyncFlagFromQuery(char* p) // retail 822E94F8
{
    char* o = *(char**)(p + 0x10);
    void* q = *(void**)(o + 0x104);
    unsigned char c = ((VFnB)VSLOT(q, 0xc4))(q);
    unsigned short s = *(unsigned short*)(p + 0x18);
    char* o2 = *(char**)(p + 0x10);
    *(bool*)(p + 0x5b) = c == 0;
    *(unsigned char*)(o2 + 0x49e) = 0x87;
    *(unsigned short*)(o2 + 0x114) = s;
}
