// Hand-decompiled small functions, batch 15 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1)(void*, int);
typedef int (*VFnI)(void*);
typedef void (*VFn4)(void*, void*, int, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern void** gObj_82D1AEE8;
extern void* VT_820E5958[];
unsigned* DtorVT5958A(unsigned* p, unsigned flags) // retail 82995630
{
    *p = (unsigned)VT_820E5958;
    if (flags & 1) {
        ((VFn4)VSLOT(gObj_82D1AEE8, 0x14))(gObj_82D1AEE8, p, *(unsigned short*)(p + 1), 0x29);
    }
    return p;
}

extern void Fn_824894C8(char* p);
void SetFlags54CIf4B0Is1(char* p) // retail 82362C38
{
    if (*(int*)(p + 0x4b0) == 1) {
        Fn_824894C8(p);
    }
    *(char*)(p + 0x54c) = 1;
    *(char*)(p + 0x540) = 1;
}

extern void Base_8241A400(unsigned* p);
char* DtorVT5958B(unsigned* p, unsigned flags) // retail 8241A2D0
{
    char s[96];
    char* o = (char*)p - 0x660;
    Base_8241A400(p);
    *p = (unsigned)VT_820E5958;
    if ((flags & 1) && o != 0) {
        ScopeInit_82380BC0(s, o, 1);
        ScopeDone_82380C78(s);
    }
    return o;
}

extern void Base_82195DD0(int p);
extern void Shrink_823BEDD0(int* a, int b, int n);
void BaseThenShrink(int p) // retail 82196768
{
    Base_82195DD0(p);
    Shrink_823BEDD0((int*)(p + 0x1a0), p + 0x1b0, (*(int*)(p + 0x1a0) - (p + 0x1b0)) >> 2);
}

extern void* VT_820AACD4[];
void DtorBodyVTAACD4(unsigned* p) // retail 8240C2A0
{
    unsigned* o = (unsigned*)p[3];
    *p = (unsigned)VT_820AACD4;
    if (o != 0) {
        ((VFn1)VSLOT(o, 0))(o, 1);
        p[3] = 0;
    }
}

extern void Fn_8260F658(int a, int b);
int AdjustAndCall(int a, int b) // retail 82618E10
{
    if (*(int*)(b - 0x10) == 0) {
        b = b - 0x264;
    } else {
        b = b - 0x11c;
    }
    Fn_8260F658(a, b);
    return a;
}

extern void Fn_8213BFF8(unsigned p, int a, int b);
unsigned ResetAndFree(unsigned p) // retail 824148E8
{
    char s[64];
    Fn_8213BFF8(p + 0x120, 1, 0);
    if (p != 0) {
        ScopeInit_82380BC0(s, (void*)p, 1);
        ScopeDone_82380C78(s);
    }
    return p;
}

unsigned* DtorVT5958C(unsigned* p, unsigned flags) // retail 82434D58
{
    char s[64];
    *p = (unsigned)VT_820E5958;
    if ((flags & 1) && p - 2 != 0) {
        ScopeInit_82380BC0(s, p - 2, 1);
        ScopeDone_82380C78(s);
    }
    return p - 2;
}

extern void* VT_820A7BD8[];
void DtorBodyVT7BD8(unsigned* p) // retail 82404800
{
    char s[64];
    *p = (unsigned)VT_820A7BD8;
    if (p[1] != 0) {
        ScopeInit_82380BC0(s, (void*)p[1], 1);
        ScopeDone_82380C78(s);
        p[1] = 0;
    }
}

extern char* Get_82460250();
void CallVirt54OnFirstOrMain() // retail 82617F18
{
    char* o = Get_82460250();
    int n = 0;
    if (*(int*)(o + 0x14) != 0) {
        n = (*(int*)(o + 0x18) - *(int*)(o + 0x14)) >> 2;
    }
    int* q;
    if (n == 0) {
        q = *(int**)(o + 0xc);
    } else {
        q = (int*)**(unsigned**)(o + 0x14);
    }
    ((VFn0)VSLOT(q, 0x54))(q);
}

int CopyVec3AndCallVirt68(int* p, unsigned* out) // retail 82A39568
{
    int vt = *p;
    *out = 0;
    p[0x3d] = p[0x43];
    p[0x3e] = p[0x44];
    void (*fn)(void*) = *(void (**)(void*))(vt + 0x68);
    p[0x3f] = p[0x45];
    p[0x40] = p[0x43];
    p[0x41] = p[0x44];
    p[0x42] = p[0x45];
    fn(p);
    return 1;
}

int GetOffsetMinusBaseOrMinus1(char* p) // retail 82954330
{
    int r = ((VFnI)VSLOT(*(void**)(p + 8), 0x28))(*(void**)(p + 8));
    if (r < 0) {
        r = -1;
    } else {
        r = (*(unsigned*)(p + 0x10) - *(unsigned*)(p + 0x14)) + r;
    }
    return r;
}

void FreeAllNodes(char* p) // retail 82915A88
{
    unsigned* n = *(unsigned**)(p + 8);
    while (n != (unsigned*)(p + 0xc)) {
        unsigned* nx = (unsigned*)n[2];
        ((VFn1)VSLOT(n, 0))(n, 1);
        n = nx;
    }
    *(unsigned**)(p + 8) = (unsigned*)(p + 0xc);
    *(char**)(p + 0x10) = p;
}

extern void* VT_82061900[];
extern void Close_829295F8(unsigned h);
extern void Base_82A9AFD0(unsigned* p);
void DtorBodyVT61900(unsigned* p) // retail 82AA3590
{
    *p = (unsigned)VT_82061900;
    if (p[5] != 0xffffffff) {
        Close_829295F8(p[5]);
    }
    Base_82A9AFD0(p);
}

extern void Fn_822F7E20(int p);
extern void Base_822DF0F8(int p);
void FlagBit30Then(int p) // retail 822F1038
{
    if (((*(unsigned*)(p + 0x20) >> 0x1e) & 1) != 0) {
        Fn_822F7E20(p);
    }
    Base_822DF0F8(p);
}

extern void Fn_8280F7F0(char* p);
extern void Fn_8278FBC0(char* p, int b);
void PreIfNoFlag40(char* p, int b) // retail 8278F0A8
{
    if ((*(unsigned*)(p + 0x15c) & 0x40) == 0) {
        Fn_8280F7F0(p);
    }
    Fn_8278FBC0(p, b);
}

extern void Fn_8254D638(void* p, void* b, int n);
void AdvanceBy1IfFlag(char* p, char c) // retail 8254D738
{
    if (*(char*)(p + 0x4c) != 0) {
        Fn_8254D638(p, &c, 1);
        *(int*)(p + 0x48) = *(int*)(p + 0x48) + 1;
    }
}

unsigned char GetClampedSlot1AC(char* p) // retail 82574D88
{
    int v = *(int*)(p + 0xc);
    if (v == 0 || v == 0x20) {
        return 0;
    }
    int* o = (int*)(v - 0x20);
    unsigned char b = ((VFnI)VSLOT(o, 0x1ac))(o);
    if (0xb < b) {
        b = 0xc;
    }
    return b;
}

extern int Fn_828A2DF8(int a, void* p);
extern void Fn_8284CE08(int a, int b);
int CallThenFinish(int a, unsigned long long b) // retail 828A3420
{
    int r = Fn_828A2DF8(a, &b);
    Fn_8284CE08(r, 2);
    return r;
}
