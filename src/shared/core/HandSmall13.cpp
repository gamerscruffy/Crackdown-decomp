// Hand-decompiled small functions, batch 13 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1)(void*, int);
typedef int (*VFnI)(void*);
typedef int (*VFnI1)(void*, int);
typedef void (*VFn4)(void*, void*, void*, void*, void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void Sub_82953638(void* p);
void SubThenVirt10OnMember8(char* p) // retail 82953778
{
    Sub_82953638(p);
    if (*(void**)(p + 8) != 0) {
        ((VFn0)VSLOT(*(void**)(p + 8), 0x10))(*(void**)(p + 8));
    }
}

void DestroyUsedSlotsAndSelf(unsigned* p) // retail 82976468
{
    short* s = (short*)(p + 7);
    int i = 8;
    do {
        if (*s != -1) {
            void* o = (void*)p[2];
            ((VFn0)VSLOT(o, 0x10))(o);
        }
        i = i - 1;
        s = s + 1;
    } while (i != 0);
    if (p != 0) {
        ((VFn1)VSLOT(p, 0))(p, 1);
    }
}

extern void Fn_82953148(int a, void* p, int n, int f);
void SendDword(int a, unsigned long long b) // retail 82953440
{
    Fn_82953148(a, &b, 8, 1);
}

extern void Lock_82B672C4(void* p);
extern void Unlock_82B672D4(void* p);
extern unsigned Find_82A8BE38(char* p, int b);
extern int Apply_82A8A0A8(unsigned o, int c);
int LockedFindApply(char* p, int b, int c) // retail 82A8C9A0
{
    int r;
    Lock_82B672C4(p + 0x4f8);
    unsigned o = Find_82A8BE38(p, b);
    if (o == 0) {
        r = 0x80070057;
    } else {
        r = Apply_82A8A0A8(o, c);
    }
    Unlock_82B672D4(p + 0x4f8);
    return r;
}

extern int Prep_8251A0D0(void* p);
extern char gStr_820BD4CC[];
int PrepThenVirt478(char* p) // retail 825230B8
{
    int r = Prep_8251A0D0(p);
    ((VFn4)VSLOT(p, 0x478))(p, gStr_820BD4CC, p + 0x850, p + 0x860, p + 0x870);
    return r;
}

void CallVirt460TwiceWithFlags(char* p) // retail 82519578
{
    int* q = (int*)(p - 0x2d0);
    ((VFn1)VSLOT(q, 0x460))(q, *(unsigned char*)(p + 0x3c4));
    ((VFn1)VSLOT(q, 0x460))(q, *(unsigned char*)(p + 0x3c5));
}

void ApplyStateToOwner(char* p) // retail 822EC868
{
    char* o = *(char**)(p + 0x10);
    unsigned short v = *(unsigned short*)(p + 0x18);
    *(char*)(o + 0x49e) = 0x21;
    *(unsigned short*)(o + 0x114) = v;
    void* t = *(void**)(*(char**)(p + 0x10) + 0x104);
    ((VFn0)VSLOT(t, 0x170))(t);
    *(char*)(p + 0x24) = 0;
}

extern void* VT_82046820[];
extern void** gObj_82D1AF98;
unsigned* CtorVT46820(unsigned* p) // retail 8294EF20
{
    *p = (unsigned)VT_82046820;
    *(short*)((char*)p + 6) = 1;
    p[2] = ((VFnI)VSLOT(gObj_82D1AF98, 0x10))(gObj_82D1AF98);
    return p;
}

extern int gCount_831A4A28;
extern int gArr_831A4898[];
extern void ScopeInit_82380BC0(void* s, int v, int k);
extern void ScopeDone_82380C78(void* s);
void PushOrFree(int a, int p) // retail 827019C8
{
    char s[80];
    if (p != 0) {
        if (gCount_831A4A28 < 100) {
            gArr_831A4898[gCount_831A4A28] = p;
            gCount_831A4A28 = gCount_831A4A28 + 1;
        } else {
            ScopeInit_82380BC0(s, p, 0);
            ScopeDone_82380C78(s);
        }
    }
}

extern void Run_82416A50(void* b, void* t, unsigned v);
extern char gConst_83083ADC[];
extern unsigned* gP_83083AE0;
extern int g_83083AE4;
void ShutdownP83083AE0() // retail 82416040
{
    char b16[16];
    char s[64];
    Run_82416A50(b16, gConst_83083ADC, *gP_83083AE0);
    if (gP_83083AE0 != 0) {
        ScopeInit_82380BC0(s, (int)gP_83083AE0, 0);
        ScopeDone_82380C78(s);
    }
    gP_83083AE0 = 0;
    g_83083AE4 = 0;
}

extern unsigned Conv_829D3590(int c);
extern long long* Make_8213BD00(void* b, unsigned v, int z);
extern void Apply_822BCA60(char* p, long long v, int d);
void ConvertAndApply(char* p, int b, int c, int d) // retail 822BCD40
{
    char b8[8];
    if (*(char*)(p + 0x26f) != 0) {
        unsigned u = Conv_829D3590(c);
        long long* r = Make_8213BD00(b8, u, 0);
        Apply_822BCA60(p, *r, d);
    }
}

extern struct G835D4478 { int pad; unsigned a; int b; int c; } g_835D4478;
#define g_835D447C g_835D4478.a
#define g_835D4480 g_835D4478.b
#define g_835D4484 g_835D4478.c
void FreeAndClear835D447C() // retail 82B62F90
{
    char s[64];
    if (g_835D447C != 0) {
        ScopeInit_82380BC0(s, g_835D447C, 0);
        ScopeDone_82380C78(s);
    }
    g_835D447C = 0;
    g_835D4480 = 0;
    g_835D4484 = 0;
}

extern void Copy_82ABDF90(void* d, void* s, unsigned n);
extern void Update_82B6AE28(void* p);
void SetFloatCountMax8(char* p, void* src, unsigned n) // retail 82B6B558
{
    if (8 < n) {
        n = 8;
    }
    *(unsigned*)(p + 0x120) = n;
    *(int*)(p + 0x118) = 1;
    Copy_82ABDF90(p + 0x128, src, n << 2);
    Update_82B6AE28(p);
}

long long GetOffsetOrMinus1(char* p) // retail 829538C0
{
    long long r = ((VFnI)VSLOT(*(void**)(p + 8), 0x1c))(*(void**)(p + 8));
    if ((int)r < 0) {
        r = -1;
    } else {
        r = (unsigned long long)*(unsigned*)(p + 0x10) + r;
    }
    return r;
}

extern void Alloc_dummy();
extern void* Alloc_82ABB658(int n);
extern unsigned Ctor_82A9C8D8(void* m);
extern unsigned g_82D2B280;
void EnsureSingleton60() // retail 82A9C9A0
{
    if (g_82D2B280 == 0) {
        void* m = Alloc_82ABB658(0x60);
        if (m == 0) {
            g_82D2B280 = 0;
        } else {
            g_82D2B280 = Ctor_82A9C8D8(m);
        }
    }
}
