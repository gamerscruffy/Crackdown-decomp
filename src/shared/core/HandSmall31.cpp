// Hand-decompiled small functions, batch 31 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef int (*VFnI)(void*);

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern void Fn_82458CB8();
extern void Fn_82446DE8(int p);
void ResetChild30(int p) // retail 82439A58
{
    Fn_82458CB8();
    void** o = *(void***)(*(int*)(*(int*)(p + 0x10) + 4) + 0x30);
    if (o != 0) {
        ((VFn0)(*o))(o);
    }
    Fn_82446DE8(p + 0xc);
    *(int*)(p + 8) = 0;
}

extern int g_82BA371C;
extern int g_82BA3720[];
extern int Fn_82AA3410(unsigned a, unsigned b);
extern void Fn_82AA3490(unsigned a, unsigned b);
long long LockedTableLookup(int i) // retail 82A9D050
{
    long long r;
    if (g_82BA371C == 0 && Fn_82AA3410(0x82d2b28c, 0x820603fc) != 0) {
        r = (unsigned)g_82BA3720[i * 2];
        Fn_82AA3490(0x82d2b28c, 0x820603fc);
    } else {
        r = -1;
    }
    return r;
}

extern int Fn_829FE668();
extern int Fn_829FDFC0(int a);
extern int Fn_829FE128(int a);
bool Check829FF378(int a, int b) // retail 829FF378
{
    if (Fn_829FE668() == 0 && Fn_829FDFC0(b) == 0) {
        return Fn_829FE128(b) != 0;
    }
    return true;
}

extern char VT_820EC2B4[];
extern char VT_820EC244[];
extern void Fn_82709C68();
void* DtorVT706CC0(void** p, unsigned flags) // retail 82706CC0
{
    char scope[72];
    *p = VT_820EC2B4;
    Fn_82709C68();
    *p = VT_820EC244;
    if (flags & 1) {
        ScopeInit_82380BC0(scope, p, 0);
        ScopeDone_82380C78(scope);
    }
    return p;
}

extern void Fn_8213B918(void* p);
extern void Fn_823816E0(unsigned p);
void FreeWithDivCheck(unsigned p) // retail 8213B2A0
{
    char local[16];
    if (p != 0 && 0xffffffffu / p == 0) {
        Fn_8213B918(local);
    }
    Fn_823816E0(p);
}

extern void Fn_821871E0(int a, int b);
extern void Fn_821CA3D8(int a, int b);
extern void Fn_82187248(int b, double d);
void Serialize4C50(int p, int s) // retail 821C9B00
{
    Fn_821871E0(s, *(int*)(p + 0x4c));
    Fn_821CA3D8(p, s);
    Fn_82187248(s, (double)*(float*)(p + 0x50));
}

extern char VT_82061DAC[];
extern void Fn_82A9B490();
extern void Fn_82A9B0A0(void* p);
void* DtorVT82AA4EA8(void** p, unsigned flags) // retail 82AA4EA8
{
    *p = VT_82061DAC;
    Fn_82A9B490();
    if (flags & 1) {
        Fn_82A9B0A0(p);
    }
    return p;
}

extern void Fn_826DD880();
extern int Fn_82AB61B8(int s);
extern void* Fn_823818E0(int size, int tag);
extern void Fn_82ABDF90(void* d, int s, int n);
int InitStringCopy(int* p, int s) // retail 826E3E10
{
    Fn_826DD880();
    if (s != 0) {
        int len = Fn_82AB61B8(s);
        int bytes = ((len + 1U) & 0x7fffffff) << 1;
        void* m = Fn_823818E0(bytes, 0x248e0000);
        p[0] = (int)m;
        if (m == 0) {
            return 0;
        }
        Fn_82ABDF90(m, s, bytes);
        p[2] = len;
        p[1] = len + 1;
    }
    return 1;
}

extern void Fn_82ABDE40(int d, int v, int n);
void ResetAndCopy14(int p, int s) // retail 82A9ADD0
{
    if ((unsigned)s != 0) {
        Fn_82ABDE40(p + 0x14, 0, 0x14);
        Fn_82ABDF90((void*)(p + 0x14), s, 0x14);
    }
}

extern void*** g_82D1AEE8;
extern void Fn_82969B48(void* o, int a, int b, int c, int d);
void NewObj38(int a, int b, int c, int d) // retail 82969F38
{
    void* o = ((void* (*)(void*, int, int))(*g_82D1AEE8)[0x10 / 4])(g_82D1AEE8, 0x38, 0x1c);
    *(short*)((int)o + 4) = 0x38;
    Fn_82969B48(o, a, b, c, d);
}

extern int Fn_827A3B00();
extern int Fn_827A3A30(int p, unsigned c);
int DecrementAndCall(int p) // retail 827A9110
{
    *(int*)(p + 0x604) = *(int*)(p + 0x604) - 1;
    int r = Fn_827A3B00();
    if (-1 < r) {
        r = Fn_827A3A30(p, 0x8201365c);
        if (-1 < r) {
            r = 0;
        }
    }
    return r;
}

extern int Fn_82A7D020(int a, void* out);
char Store7D020(int* p) // retail 82A789B0
{
    char local[16];
    *p = Fn_82A7D020(p[1], local);
    return 0;
}

extern char VT_82516C80[];
extern char VT_82185510[];
extern char VT_820C49A0[];
extern void Fn_8213FE38(void* p, int a, int b);
void* CtorVT8218A488(int* p, int b, char c) // retail 8218A488
{
    Fn_8213FE38(p, 0x25, b);
    p[0] = (int)VT_82516C80;
    p[5] = (int)VT_82185510;
    p[7] = (int)VT_820C49A0;
    int o = b - 0x20;
    if (b == 0) {
        o = 0;
    }
    int v = *(int*)(*(int*)(o + 0x9d8) + 0x94);
    *(char*)(p + 0x11) = c;
    p[0x10] = v;
    return p;
}

extern int* g_835D95D0;
extern int* g_835D95D4;
extern void* Fn_82AC31E8(int a, int b);
int AllocTable20(void) // retail 82AB5470
{
    int r;
    g_835D95D0 = (int*)Fn_82AC31E8(0x20, 4);
    g_835D95D4 = g_835D95D0;
    if (g_835D95D0 == 0) {
        r = 0x18;
    } else {
        r = 0;
        *g_835D95D0 = 0;
    }
    return r;
}

extern char VT_820A1940[];
extern void Fn_8239A328(void* p);
void DtorBody8239AE50(int* p) // retail 8239AE50
{
    char scope[72];
    *p = (int)VT_820A1940;
    if (p[0x12] != 0) {
        ScopeInit_82380BC0(scope, (void*)p[0x12], 0);
        ScopeDone_82380C78(scope);
    }
    p[0x12] = 0;
    p[0x13] = 0;
    p[0x14] = 0;
    Fn_8239A328(p);
}

extern int Fn_82693448();
extern void Fn_8265DD20(int p);
extern void Fn_82662770(int p, int v);
void Attach82662700(int p, int v) // retail 82662700
{
    Fn_8265DD20(Fn_82693448() + 8);
    *(int*)(p + 0x30) = v;
    int o = Fn_82693448();
    *(int*)(o + 0xec) = 1;
    ((VFn0)(**(void***)(o + 8)))((void*)o);
    Fn_82662770(p, v);
}

extern void Fn_82989B68(int p);
void CallVirt4CThenBase(int p) // retail 82989D58
{
    void* o = *(void**)(p + 0x50);
    ((VFn0)(*(void***)o)[0x4c / 4])(o);
    Fn_82989B68(p);
}

extern void Fn_826977E8();
int InitRefAt4(int p, int v) // retail 82693878
{
    Fn_826977E8();
    *(int*)(p + 4) = v;
    if ((unsigned)v != 0) {
        int t = *(int*)(*(int*)(v + 8) + 8) + v;
        *(int*)(t + 0xc) = *(int*)(t + 0xc) + 1;
    }
    return p;
}

extern void Fn_822FEF78();
void Update822FFC88(int p) // retail 822FFC88
{
    if (*(char*)(p + 0x16a) != 0) {
        Fn_822FEF78();
    }
    if ((*(unsigned char*)(*(int*)(p + 0x10) + 0x49b) & 0x80) == 0) {
        *(short*)(p + 0x1a) = 2;
    }
}

extern int Fn_82AD0778(int a, int b, int c, int d, unsigned* out, int e);
long long QueryValue40(int a, int b, int c) // retail 82ABF148
{
    unsigned v;
    long long r = -1;
    if (Fn_82AD0778(a, b, 0x40, c, &v, 0) == 0) {
        r = v;
    }
    return r;
}

extern void* Fn_82929120(unsigned* p, int i);
void Setup4Slots(unsigned* p, void* o) // retail 8291C968
{
    int i = 0;
    do {
        void* v = Fn_82929120(p, i);
        ((void (*)(void*, int, int, void*))(*(void***)o)[0x58 / 4])(o, 1, i, v);
        i = i + 1;
    } while (i < 4);
    if ((*p & 0x400000) != 0) {
        p[1] = p[1] & 0xffffba98 | 0x3210;
    }
}

extern void Fn_82701960(int p, int v);
long long SetOwner0xD0(int p, int* o) // retail 8270ABC8
{
    if (p == 0) {
        return (long long)(int)0x80070057;
    }
    *(int**)(p + 0xd0) = o;
    if (o == 0) {
        Fn_82701960(p, 0);
        return 0;
    }
    return ((int (*)(int*, int))(*(void***)o)[4 / 4])(o, p);
}

extern void Fn_826B3290();
int FloatsToInts(int a, int b, int s, int* d, unsigned n) // retail 82769050
{
    int cnt = (n & 0x3fffffff) << 2;
    if ((n & 0x3fffffff) != 0) {
        s = s - (int)d;
        do {
            cnt = cnt - 1;
            *d = (int)*(float*)(s + (int)d);
            d = d + 1;
        } while (cnt != 0);
    }
    Fn_826B3290();
    return 0;
}

void InitList16(int* p) // retail 829CF308
{
    p[0] = 0;
    p[2] = 0;
    p[3] = 0x80000080;
    p[1] = (int)(p + 4);
    p[2] = 0;
}

extern void* Fn_82AD1650();
void CallFn1650Twice(void) // retail 82AD57B0
{
    ((void (*)())Fn_82AD1650())();
    Fn_82AD1650();
}

extern void Fn_82428948(double d);
int CallWithFloatM4(int a, int p) // retail 82434CD8
{
    Fn_82428948((double)*(float*)(p - 4));
    return a;
}

extern unsigned Fn_82397328();
int Check822A16C8(int p) // retail 822A16C8
{
    unsigned r = Fn_82397328();
    if ((r & 0xff) != 0 && (*(unsigned char*)(p + 0x1551) & 0x10) != 0 &&
        (*(unsigned char*)(*(int*)(p + 0x15cc) + 0xbb) & 1) == 0) {
        r = 0;
    }
    return r;
}
