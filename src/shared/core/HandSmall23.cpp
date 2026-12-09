// Hand-decompiled small functions, batch 23 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef unsigned (*VFnU)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Free_82381960_1(void* p);
extern void Fn_82832CE8(unsigned a, unsigned b, unsigned c, unsigned d, int e);
extern void* Fn_82185520(int n);

extern void Fn_828398A0(int a, int b, int c);
void CallWithField30(int p, int b, int c) // retail 82839138
{
    if (p == 0) {
        Fn_82832CE8(0, 0x82028e84, 0x8202bfb8, 0x8202c360, 0x76f);
    }
    Fn_828398A0(*(int*)(p + 0x30), b, c);
}

extern float Fn_82186DF8(int a);
int StoreFloatFromFn(int a, int b, int c, float* out) // retail 82A24F48
{
    *out = Fn_82186DF8(c);
    return 1;
}

extern int Fn_826D8B18(int a, unsigned* out);
extern int Fn_826F5928(unsigned a, int b);
int LookupAndForward(int a, int b, int* p) // retail 826D62A0
{
    unsigned t[4];
    int r = Fn_826D8B18(b, t);
    if (r >= 0) {
        if (p[0] == 1) {
            r = Fn_826F5928(t[0], p[1]);
        } else {
            r = 0x80070057;
        }
    }
    return r;
}

extern void* Fn_823818E0(int size, unsigned flags);
extern void Fn_826B82A8(void* p);
void* NewObj4D70() // retail 826B85F0
{
    void* p = Fn_823818E0(0x4d70, 0x64800000);
    if (p == 0) {
        return 0;
    }
    Fn_826B82A8(p);
    return p;
}

extern int Fn_82A05A40(void* p, int a);
int NewObjD8(int a) // retail 82A06068
{
    void* p = Fn_82185520(0xd8);
    if (p == 0) {
        return 0;
    }
    return Fn_82A05A40(p, a);
}

extern void Fn_82428770(void* a, long long b);
void* CopyAdjust8B(void* a, int b) // retail 82434B88
{
    Fn_82428770(a, *(long long*)(b - 8));
    return a;
}

extern void Fn_82200588();
void CallVirt3CAdjusted(int p) // retail 82201650
{
    Fn_82200588();
    ((VFn1I)VSLOT(p - 0x1c, 0x3c))((void*)(p - 0x1c), *(int*)(p + 4));
}

extern void Fn_82797CC0();
unsigned* DtorFreeToPage(unsigned* p, unsigned flags) // retail 8282C2E0
{
    Fn_82797CC0();
    if (flags & 1) {
        int pg = *(int*)((unsigned)p & 0xfffff000);
        *p = *(unsigned*)(pg + 0xc);
        *(unsigned**)(pg + 0xc) = p;
    }
    return p;
}

unsigned CallVirt0AndReturn18(int p) // retail 82700CB0
{
    if (*(unsigned**)(p + 0x18) != 0) {
        ((VFn0)**(void***)(p + 0x18))((void*)p);
    }
    return *(unsigned*)(p + 0x18);
}

extern void Fn_82A70B50(int p);
void ReplaceOwned2C(int p, int v) // retail 82A71C98
{
    int old = *(int*)(p + 0x2c);
    if (old != 0) {
        Fn_82A70B50(old);
        Free_82381960_1((void*)old);
    }
    *(int*)(p + 0x2c) = v;
}

extern int Fn_82625B18();
int ResetState11C(int p) // retail 82624AC0
{
    if (*(int*)(p + 0x11c) != 0) {
        Fn_82625B18();
        *(int*)(p + 0x11c) = 4;
    }
    return 0;
}

extern void Fn_824D5B38(int* p);
void ReleaseB4AndVirt2AC(int* p) // retail 824D2248
{
    void* pSub = (void*)(p + 0xb4);
    ((VFn0)VSLOT(pSub, 8))(pSub);
    ((VFn0)VSLOT(p, 0x2ac))(p);
    Fn_824D5B38(p);
}

int AssertThenGet28(int p) // retail 82838578
{
    if (p == 0) {
        Fn_82832CE8(0, 0x82028e84, 0x8202bfb8, 0x8202c360, 0x1d8);
    }
    return *(int*)(p + 0x28);
}

extern bool Fn_822DF3F0();
void SetState1A(int p) // retail 822EC930
{
    if (*(char*)(p + 0x25) != 0 && Fn_822DF3F0() != 0) {
        *(short*)(p + 0x1a) = 4;
    }
}

extern int Fn_826B3748(int a);
int StoreLookupOrErr(int a, int b, int* out) // retail 8270D018
{
    int r = Fn_826B3748(b);
    *out = r;
    if (r == 0) {
        return 0x8007000e;
    }
    return 0;
}

extern void* VT_82053920[];
unsigned* NewObjC_Flag() // retail 82A0DF30
{
    unsigned* p = (unsigned*)Fn_82185520(0xc);
    if (p == 0) {
        return 0;
    }
    *(char*)(p + 1) = 0;
    *p = (unsigned)VT_82053920;
    return p;
}

extern void Fn_825172F0();
void* SetChildState690(void* a, int p) // retail 8251E3E8
{
    Fn_825172F0();
    if (*(int*)(p + 0x170) != 0) {
        *(int*)(*(int*)(p + 0x170) + 0x690) = 2;
    }
    return a;
}

extern int Fn_827DD508();
int CheckSlot14(int p, int b, int idx) // retail 827DD8F8
{
    if (*(int*)(*(int*)(idx * 4 + *(int*)(p + 0x14)) + 0x14) == -1) {
        return 0;
    }
    int r = Fn_827DD508();
    if (r >= 0) {
        return 0;
    }
    return r;
}

extern void Fn_82A76F38();
int DtorFn6F38Free(unsigned a) // retail 82A71AC0
{
    if (a != 0) {
        Fn_82A76F38();
        Free_82381960_1((void*)a);
    }
    return 0;
}

extern void Fn_825188E0();
void CallThenVirt4B8(int* p) // retail 825210B8
{
    Fn_825188E0();
    ((VFn0)VSLOT(p, 0x4b8))(p);
}

int ScopedKeep1(int a, int b, void* c) // retail 826A4408
{
    char buf[80];
    if (c != 0) {
        ScopeInit_82380BC0(buf, c, 1);
        ScopeDone_82380C78(buf);
    }
    return 1;
}

extern int Fn_821FA3D8();
extern int Fn_8265B540(int a);
int CallUnlessFlag6BF(int a) // retail 8265B3C8
{
    int r = Fn_821FA3D8();
    if (*(char*)(r + 0x6bf) == 0) {
        return Fn_8265B540(a);
    }
    return 0;
}

extern float Fn_82AB60E0(double d);
float g_82DEBF60;
void InitConstFloat82DEBF60() // retail 82AFAAC0
{
    g_82DEBF60 = (float)Fn_82AB60E0(1.5707963705062866);
}
