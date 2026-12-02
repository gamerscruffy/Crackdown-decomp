// Hand-decompiled small functions, batch 16 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef int (*VFnI0)(void*);
typedef int (*VFnA)(int, void*);
typedef void (*VFn1)(void*, int);
typedef void (*VFn3)(void*, void*, int, int);
typedef long long (*VFnLL)(void*, unsigned long long);
typedef void (*VFnL)(void*, unsigned long long);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

int CallVirt24KeepArg(int a, void* b) // retail 821F2458
{
    ((VFnA)VSLOT(b, 0x24))(a, b);
    return a;
}

extern void Free_82381960(void* p, unsigned tag);
extern void* VT_82006060[];
unsigned* DtorVT6060(unsigned* p, unsigned flags) // retail 82768290
{
    *p = (unsigned)VT_82006060;
    Free_82381960((void*)p[3], 0x24810000);
    if (flags & 1) {
        Free_82381960(p, 0x24810000);
    }
    return p;
}

extern unsigned g_82D2B0E0;
extern char g_82D2B0CC[];
extern void Init_826FB090(void* p);
extern void AtExit_82AB55D8(void* p);
extern void Fn_826FB110(void* p, int n);
extern char g_82B66F10[];
char* GetStaticInit82D2B0CC() // retail 82A73078
{
    if ((g_82D2B0E0 & 1) == 0) {
        g_82D2B0E0 |= 1;
        Init_826FB090(g_82D2B0CC);
        AtExit_82AB55D8(g_82B66F10);
    }
    Fn_826FB110(g_82D2B0CC, 0x1c);
    return g_82D2B0CC;
}

extern void Fn_826FE028(void* p);
int ReleaseRef18Scoped(char* p) // retail 826E36B8
{
    char s[64];
    int n = *(int*)(p + 0x18) - 1;
    *(int*)(p + 0x18) = n;
    if (n == 0) {
        if ((*(unsigned*)(p + 0x24) & 4) == 0) {
            Fn_826FE028(p);
            ScopeInit_82380BC0(s, p, 0);
            ScopeDone_82380C78(s);
        } else {
            Fn_826FE028(p);
        }
        n = 0;
    }
    return n;
}

int ReleaseRef10Virt1C(int* p) // retail 82621800
{
    unsigned n = p[4] - 1;
    p[4] = n;
    if (n == 0) {
        ((VFn1)VSLOT(p, 0x1c))(p, 1);
    }
    return p[4];
}

extern char D_8204757C[];
void CallVirt0Then14(int a, void* p) // retail 82955190
{
    ((VFn3)VSLOT(p, 0))(p, D_8204757C, 1, a);
    ((VFn0)VSLOT(p, 0x14))(p);
}

extern void Fn_82AC7B88(int n);
void CallAC7B88With7() // retail 82ACDEE0
{
    Fn_82AC7B88(7);
}

extern int Chk_82A83C98();
extern void Fn_82A83950(int a);
void ChkThenCall83950(int a, int b, int c, int d) // retail 82A84110
{
    int r = Chk_82A83C98();
    if (r >= 0) {
        if (d != 0) {
            Fn_82A83950(a);
        }
    }
}

extern void Fn_826C9928();
int ReleaseRef3CScoped(char* p) // retail 826BC0A0
{
    char s[64];
    int n;
    if (*(unsigned*)(p + 0x3c) == 1) {
        Fn_826C9928();
        if (*(int*)(p - 4) != 0) {
            ScopeInit_82380BC0(s, *(void**)(p - 4), 0);
            ScopeDone_82380C78(s);
        }
        n = 0;
    } else {
        n = *(unsigned*)(p + 0x3c) - 1;
        *(int*)(p + 0x3c) = n;
    }
    return n;
}

extern int Call_82B67CA4(int a, int b, int c, int d);
int MapError67CA4(int a, int b) // retail 8292B4A8
{
    int r = Call_82B67CA4(0xfc, 0x58007, a, b);
    int v;
    if (r < 0) {
        if (r == -0x7feaef00) {
            v = 0x4db;
        } else {
            v = 0x4cd;
            if (r != -0x7feae7fe) {
                v = 0x65b;
            }
        }
    } else {
        v = 0;
    }
    return v;
}

void SetupVCall508(int* p) // retail 82362EB0
{
    *(char*)(p + 0x14a) = 0;
    long long l = ((VFnLL)VSLOT(p, 0x508))(p, (unsigned long long)(unsigned)(*(int*)(p[0x26] + 0x240)) - (unsigned long long)(unsigned)p[0x148]);
    ((VFnL)VSLOT(p, 0x4a8))(p, l + (unsigned long long)(unsigned)p[0x148]);
}

extern void Fn_82832F50(int a);
void SetFlag158Once(char* p) // retail 828CD550
{
    if (!*(bool*)(p + 0x158)) {
        Fn_82832F50(*(int*)(p + 0x15c));
    }
    *(char*)(p + 0x158) = 1;
}

extern void Fn_82905C48();
extern void Fn_82905CA8(int a, int b);
void Release04After5C48(char* p) // retail 82907930
{
    Fn_82905C48();
    void* q = *(void**)(p + 4);
    if (q) {
        Fn_82905CA8((int)q, 1);
    }
}

extern void Fn_829159C0();
void Clear1After159C0(char* p) // retail 82918A78
{
    Fn_829159C0();
    *(unsigned*)(p + 0xe4) = *(unsigned*)(p + 0xe4) & 0xfffffffe;
}

extern char* Get_821FA3D8();
extern void Fn_82419108();
void SetFlag6BCIfZero(int a, int b) // retail 826759D0
{
    char* q = Get_821FA3D8();
    *(bool*)(q + 0x6bc) = b == 0;
    Fn_82419108();
}

extern int Test_8294FF58(char* a, int b, int c);
char* WriteIsZero8294FF58(char* r, char* o, int c) // retail 8247E7C0
{
    *(bool*)r = Test_8294FF58(o + 8, c, 0) == 0;
    return r;
}

extern int Call_82AB7B98(int a, int b, int c, int d);
void ClearFlag10IfNonPos(char* p, int a, int b) // retail 82950E58
{
    int r = Call_82AB7B98(a, 1, b, *(int*)(p + 0xc));
    if (r <= 0) {
        *(char*)(p + 0x10) = 0;
    }
}

extern void Fn_8294E030(int a, int b, int c);
void ClearBuffer8294E030(unsigned* p) // retail 8294F5D8
{
    Fn_8294E030(*p, 0, ((p[2] + 1) & 0x1fffffff) << 3);
    p[1] = 0;
}

typedef void (*FnV)();
void CallIndirect138(char* p) // retail 82697708 (returns 0 in retail)
{
    (**(FnV**)(p + 0x138))();
}

extern void Fn_82A837F8();
extern int g_82D2B100;
void GuardedCall837F8() // retail 82A83908
{
    if (g_82D2B100 != 0) {
        g_82D2B100 = -1;
        Fn_82A837F8();
        g_82D2B100 = 0;
    }
}

extern void Fn_82705F98();
void ClearBit0AfterFree(unsigned* p) // retail 82A70B50
{
    if (p[1]) {
        Fn_82705F98();
        p[1] = 0;
        *p = *p & 0xfffffffe;
    }
}

extern unsigned* Errno_82ABF2D8();
void SetErrnoFor(int a) // retail 82ACA8B8
{
    unsigned* e;
    unsigned v;
    if (a == 1) {
        e = Errno_82ABF2D8();
        v = 0x21;
    } else {
        if (a < 2) return;
        if (3 < a) return;
        e = Errno_82ABF2D8();
        v = 0x22;
    }
    *e = v;
}

extern unsigned* Fn_82AEFEF0(int a, int b);
extern void Fn_82181C38(unsigned a, int b);
extern void Fn_82564C60(unsigned a, int b);
void Call181C38(char* p, int a) // retail 8217EA28
{
    unsigned* q = Fn_82AEFEF0(a, 1);
    Fn_82181C38(*q, *(int*)(p + 8));
}
void Call564C60(char* p, int a) // retail 82564B00
{
    unsigned* q = Fn_82AEFEF0(a, 1);
    Fn_82564C60(*q, *(int*)(p + 8));
}

extern char* Get_821903C0();
void IncCounterAddByte(int a) // retail 82192180
{
    char* q = Get_821903C0();
    *(short*)(q + 0x4a) = *(short*)(q + 0x4a) + 1;
    *(double*)(q + 0x38) = (double)*(unsigned char*)(q + 0xd0) + *(double*)(q + 0x38);
}

extern void* VT_820526CC[];
extern void Base_82AAA9C8(void* p, int a, int b);
unsigned* CtorVT26CC(unsigned* p, int a) // retail 829F34F0
{
    Base_82AAA9C8(p, a, 1);
    *p = (unsigned)VT_820526CC;
    return p;
}

typedef float (*VFnF)(void*);
float GetDegrees2A0(char* p) // retail 8213EF28
{
    unsigned v = *(unsigned*)(p + 0x124);
    int* q = v != 0 ? (int*)(v - 0x20) : 0;
    float r = ((VFnF)VSLOT(q, 0x2a0))(q);
    return (float)(r * 57.2957763671875);
}

void CallIndirect486420(int* p) // retail 82486420
{
    (*(VFn0*)(p[0xb4] + 8))(p);
    ((VFn0)VSLOT(p, 0x2ac))(p);
}
