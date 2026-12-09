// Hand-decompiled small functions, batch 32 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef int (*VFnI)(void*);

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern void Fn_82832CE8(unsigned a, unsigned b, unsigned c, unsigned d, int e);
extern void Fn_82838630(int a, int b, int c);
void Forward34Checked(int p, int b, int c) // retail 828D0D70
{
    if (p == 0) {
        Fn_82832CE8(0, 0x82028e84, 0x8202eb98, 0x820307b8, 0x5a4);
    }
    Fn_82838630(*(int*)(p + 0x34), b, c);
}

extern void Fn_82866FF8(void* p, ...);
extern void Fn_828A2968(void* p, int n);
extern void Fn_828A5228(int a, void* p, void* q, int n);
void PairConvert(int a, int b, int n) // retail 828A69B8
{
    char s0[48];
    char s1[16];
    Fn_82866FF8(s0);
    Fn_828A2968(s0, (n & 0x7fffffff) << 1);
    Fn_82866FF8(s1, b);
    Fn_828A2968(s1, n);
    Fn_828A5228(a, s0, s1, n);
}

extern double Fn_824F0778(double a, double b, double c, double d, int e, int p);
extern int g_82DE3F38;
void InitScale3FC(int p) // retail 824DDCB8
{
    *(int*)(p + 0x3fc) = (int)Fn_824F0778(2.0, 20.0, 3.0, (double)*(float*)(*(int*)(p + 0x98) + 0x260), g_82DE3F38, p);
}

extern void Fn_82717FF0(int p, unsigned c, int b, int v);
void ConditionalLog(int p, int b, int x, int y) // retail 827161A8
{
    int local[4];
    if (((*(unsigned*)(p + 8) >> 6) & 1) != 0 || x != y) {
        Fn_82717FF0(p, 0x820ecfec, b, local[x]);
    }
}

extern int* Fn_82AD0F68();
extern int Fn_82AD0F78();
int LookupClamped(int i) // retail 82ABF188
{
    if (i < 0 || *Fn_82AD0F68() <= i) {
        i = *Fn_82AD0F68();
    }
    int t = Fn_82AD0F78();
    return *(int*)(t + i * 4);
}

extern int* Fn_826E8E28(int a);
void PopFreeNode(int p) // retail 82A774A8
{
    int* n = *(int**)(p + 0xc);
    if (n == 0) {
        n = Fn_826E8E28(*(int*)(p + 8));
    } else {
        *(int*)(p + 0xc) = *n;
    }
    if (n != 0) {
        n[0] = 0;
        n[1] = 0;
    }
}

extern void Fn_82793910(int a);
extern void Fn_82796D48();
void ReleaseAt2A4(int p) // retail 82763410
{
    if (*(int*)(p + 0x2a4) != 0) {
        Fn_82793910(*(int*)(p + 0x2a8));
        Fn_82796D48();
        *(int*)(p + 0x2a4) = 0;
    }
}

extern char VT_82055BE8[];
extern void Fn_82A5D8A0(void* p);
extern void Fn_82A540B8(unsigned a, void* p, unsigned b);
void* DtorVT82A54940(void** p, unsigned flags) // retail 82A54940
{
    *p = VT_82055BE8;
    Fn_82A5D8A0(p + 1);
    if (flags & 1) {
        Fn_82A540B8(0x82d2af68, p, 0x61820000);
    }
    return p;
}

extern char VT_820ACB38[];
extern char VT_820E5958[];
void DtorBody8243AA50(int* p) // retail 8243AA50
{
    char scope[64];
    *p = (int)VT_820ACB38;
    if ((unsigned)p[4] != 0) {
        ScopeInit_82380BC0(scope, (void*)p[4], 0);
        ScopeDone_82380C78(scope);
        p[4] = 0;
    }
    *p = (int)VT_820E5958;
}

extern void*** g_82D1AEE8;
extern void Fn_829C33E8(void* o, int a, int b, int c);
void NewObj80(int a, int b, int c) // retail 829C3F48
{
    void* o = ((void* (*)(void*, int, int))(*g_82D1AEE8)[0x10 / 4])(g_82D1AEE8, 0x80, 0x1e);
    *(short*)((int)o + 4) = 0x80;
    Fn_829C33E8(o, a, b, c);
}

void FilterEvent1A(int* p, int b, int e) // retail 82245D50
{
    if (*(int*)(e + 4) == 0x1a && ((char (*)(void*))(*(void***)p)[8 / 4])(p) != 0) {
        *(int*)(e + 4) = -1;
    }
}

void ToggleMode518950(int* p) // retail 82518950
{
    if (p[400] == 1) {
        ((VFn1I)(*(void***)p)[0x41c / 4])(p, 0);
        ((VFn0)(*(void***)p)[0x454 / 4])(p);
    }
    void* f = (*(void***)p)[0x2f8 / 4];
    *(char*)((int)p + 0x37a) = 1;
    ((VFn1I)f)(p, 0);
}

extern void Fn_821CFDC0(void* a, int b, int c);
void ClearFlag8C(int p) // retail 82137C10
{
    char tmp[16];
    if (*(int*)(p + 0xc) != 0) {
        int o = *(int*)(*(int*)(*(int*)(p + 8) + 4) + 0x14);
        if (o != 0 && o != 0x20) {
            *(char*)(o + 0x8c) = 0;
        }
        Fn_821CFDC0(tmp, p + 4, *(int*)(*(int*)(p + 8) + 4));
    }
}

extern void Fn_82AB62C8(int d, int n);
void MoveRange2(int* out, int p, int d, int end) // retail 8272CFB8
{
    if (end != d) {
        int n = (*(int*)(p + 8) - end) >> 1;
        int bytes = n * 2;
        if (0 < n) {
            Fn_82AB62C8(d, bytes);
        }
        *(int*)(p + 8) = bytes + d;
    }
    *out = d;
}

extern char VT_821616C8[];
extern void Fn_82161E80();
void DtorBody82161668(int* p) // retail 82161668
{
    *p = (int)VT_821616C8;
    if (p[7] != 0) {
        Fn_82161E80();
    }
    if (p[3] != 0) {
        Fn_82161E80();
    }
}

extern int Fn_8283EF10(int a, unsigned b, unsigned c, unsigned d);
void StoreDecodedField(int p, int v, int a) // retail 82845D40
{
    unsigned w = *(unsigned*)(p + 8);
    int i = Fn_8283EF10(a, (w >> 7) & 0x7f, (w >> 0x13) & 7, (w >> 0xe) & 7);
    *(int*)(i + p - 0xc) = v;
}

extern void Fn_8239B8B0(int p);
extern char VT_82713048[];
extern void* g_8328A5E0;
extern void Fn_827130C0(void* p);
extern void Fn_8234E560(void* p);
void ShutdownStatic8328A5E0(void) // retail 82B65650
{
    int i = 0x7fff;
    int p = (int)0x835AA600;
    do {
        p = p - 0x14;
        Fn_8239B8B0(p);
        i = i - 1;
    } while (-1 < i);
    g_8328A5E0 = VT_82713048;
    Fn_827130C0(&g_8328A5E0);
    Fn_8234E560(&g_8328A5E0);
}

extern void Fn_8269B6D0(void* a, void* b, int c);
extern int Fn_826D9790(int a, void* p);
int QueryInt(int a) // retail 8269B7C0
{
    struct { int u; int v; } o;
    char b30[32];
    Fn_8269B6D0(b30, &o, 1);
    int r = Fn_826D9790(a, b30);
    if (r < 0 || o.v < 0) {
        o.v = 0;
    }
    return o.v;
}

extern void Fn_826E18B8(unsigned p, void* t);
int Call18B8IfNonNull(unsigned p) // retail 826EF218
{
    char tmp[16];
    if (p != 0) {
        Fn_826E18B8(p, tmp);
    }
    return 0;
}

extern char VT_82678F68[];
extern int g_82DE44A8;
extern void Fn_8267E1E0(void* p);
void* DtorVT8264DE38(void** p, unsigned flags) // retail 8264DE38
{
    char scope[72];
    *p = VT_82678F68;
    g_82DE44A8 = g_82DE44A8 - 1;
    Fn_8267E1E0(p + 2);
    if (flags & 1) {
        ScopeInit_82380BC0(scope, p, 1);
        ScopeDone_82380C78(scope);
    }
    return p;
}

extern char VT_82693DD0[];
extern void Fn_82697740();
void ClearVec12(int p) // retail 8267D1F0
{
    char scope[112];
    int b = *(int*)(p + 4);
    if (b != 0) {
        int e = *(int*)(p + 8);
        for (; b != e; b = b + 0xc) {
            *(int*)(b + 4) = (int)VT_82693DD0;
            Fn_82697740();
        }
        if (*(int*)(p + 4) != 0) {
            ScopeInit_82380BC0(scope, (void*)*(int*)(p + 4), 0);
            ScopeDone_82380C78(scope);
        }
    }
    *(int*)(p + 4) = 0;
    *(int*)(p + 8) = 0;
    *(int*)(p + 0xc) = 0;
}

extern int Fn_8287ACC8(int p, int v);
int Advance4(int p) // retail 8287AD58
{
    int v = *(int*)(p + 4);
    if (v != 0) {
        *(int*)(p + 4) = Fn_8287ACC8(p, v);
    }
    return v;
}

extern void Fn_82A20C20();
void Reset50(int p) // retail 82A09A30
{
    *(unsigned*)(p + 0x50) = 0xbf800000;
    *(int*)(p + 0x54) = 0;
    *(char*)(p + 0x6c) = 0;
    if (*(int*)(p + 0x30) != 0 && *(int*)(p + 0x24) != 0) {
        Fn_82A20C20();
        *(int*)(p + 0x30) = 0;
    }
}

extern int Fn_8232EB70();
extern int Fn_82693518();
extern void Fn_8213C1C0(int a, int b, int c, long long d);
extern int Fn_823508F8();
extern void Fn_82628918(int a, int b, int c, int d, int e);
void Kick650(int a) // retail 826504D8
{
    int o = Fn_8232EB70();
    *(int*)(o + 0x6c) = 0;
    *(int*)(o + 0x70) = 0;
    Fn_8213C1C0(Fn_82693518() + 4, a, 0, -1);
    *(char*)(Fn_82693518() + 0x20) = 1;
    Fn_82628918(Fn_823508F8(), 0x5a, 0, 0, 0);
}

extern void Fn_824C63F0();
extern int g_82DE42A8;
extern void Fn_824C6198(int p, int a, int b, int n, int v);
void Update24C02E0(int p) // retail 824C02E0
{
    Fn_824C63F0();
    if ((unsigned)g_82DE42A8 != 0) {
        int o = *(int*)(p + 0x98);
        Fn_824C6198(p, p + 0x1df0, p + 0x1e30, 10, *(unsigned char*)(o + 0x280));
        Fn_824C6198(p, p + 0x1e18, p + 0x1e58, 6, *(unsigned char*)(o + 0x281));
    }
}

extern void Fn_8269B940(void* a, void* b);
extern void Fn_826D99B0(int a, void* p);
extern int Fn_826D9790();
int QueryVec4(int a, unsigned* out) // retail 8269B8C0
{
    unsigned v[4];
    char tmp[24];
    Fn_8269B940(tmp, v);
    Fn_826D99B0(a, tmp);
    int r = Fn_826D9790();
    if (-1 < r) {
        r = 0;
        out[0] = v[0];
        out[1] = v[1];
        out[2] = v[2];
        out[3] = v[3];
    }
    return r;
}

extern int Fn_821F84C0(int p);
void SetFloat44(int p, float f) // retail 821F74D0
{
    if (*(unsigned*)(p + 0x34) < 0x10) {
        p = p + 0x20;
    } else {
        p = *(int*)(p + 0x20);
    }
    int o = Fn_821F84C0(p);
    *(float*)(o + 0x44) = f;
}

extern int Fn_828CCED8(int a, int b);
extern int Fn_8291A6A0(int p, int a, int b);
int NewWith3C4(int a, int o) // retail 8291A6F0
{
    int arena = *(int*)(o + 0x1ac);
    int* p = (int*)Fn_828CCED8(arena, 0x3c4);
    *p = arena;
    if (p + 1 == 0) {
        return 0;
    }
    return Fn_8291A6A0((int)(p + 1), a, o);
}

extern int Fn_82AB67E0(int a, unsigned b, int c, int d, int e);
int FormatPair(int a, int p) // retail 8293FE00
{
    int i = *(int*)(p + 8);
    int r1 = Fn_82AB67E0(a, 0x8203e4a4, i, i, (int)*(unsigned char*)(*(int*)(p + 0xc) + i) - 1);
    int r2 = Fn_82AB67E0(r1 + a, 0x8203e458, *(int*)(p + 8), 0, 0);
    return r2 + r1 + a;
}

void SwitchOnToggle486D38(int* p) // retail 82486D38
{
    if (*(char*)(p + 0xde) != *(char*)((int)p + 0x379)) {
        void* f;
        if (*(char*)(p + 0xde) == 0) {
            f = (*(void***)p)[0x3f8 / 4];
        } else {
            if (*(char*)((int)p + 0x379) != 0) {
                goto done;
            }
            f = (*(void***)p)[0x3f4 / 4];
        }
        ((VFn0)f)(p);
    }
done:
    *(char*)((int)p + 0x379) = *(char*)(p + 0xde);
}

extern void Fn_82833018(int p, unsigned a, unsigned b);
void WriteQuoted(int p, unsigned s) // retail 82833728
{
    if ((*(unsigned*)(p + 8) & 0x10) != 0) {
        Fn_82833018(p, 0x820782f8, 0x8202ba08);
    }
    Fn_82833018(p, 0x820782f8, s);
    if ((*(unsigned*)(p + 8) & 0x10) != 0) {
        Fn_82833018(p, 0x820782f8, 0x8202ba00);
    }
}

extern void Fn_821EB298(int p, void* v);
extern void Fn_82200088(int p);
void Detach1C(int p, int o) // retail 821FFB00
{
    int local = o;
    Fn_821EB298(p + 0x2c, &local);
    ((VFn1I)(*(void***)(o + 0x1c))[4 / 4])((void*)(o + 0x1c), 1);
    Fn_82200088(p);
}

typedef void (*PerElemFn)(int);
void ForEachReverse(int a, int base, int n, PerElemFn f) // retail 82130000
{
    int p = a + base * n;
    while (n = n - 1, -1 < n) {
        p = p - base;
        f(p);
    }
}

extern void Fn_82737D60(unsigned p, int a);
void ConstructRange16(int a, unsigned p, unsigned n, int b) // retail 8273A140
{
    for (unsigned i = n; i != 0; i = i - 1) {
        if (p != 0) {
            Fn_82737D60(p, b);
        }
        p = p + 0x10;
    }
}

extern int* Fn_823D1310(void* t);
int CacheInt64At2C(int p) // retail 823D12B0
{
    unsigned local[2];
    if (*(char*)(p + 0x28) == 0) {
        unsigned long long* v = (unsigned long long*)Fn_823D1310(local);
        unsigned long long x = *v;
        *(char*)(p + 0x28) = 1;
        local[0] = (unsigned)(x >> 0x20);
        local[1] = (unsigned)x;
        *(unsigned*)(p + 0x2c) = local[0];
        *(unsigned*)(p + 0x30) = local[1];
    }
    return p + 0x2c;
}

extern void Fn_825437E0(int a, int b);
void CallVirt4C4(int p, int b) // retail 82504128
{
    int* o = (int*)(*(int*)(p - 0x990) - 0x20);
    if (*(int*)(p - 0x990) == 0) {
        o = 0;
    }
    int r = ((int (*)())(*(void***)o)[0x4c4 / 4])();
    Fn_825437E0(r, b);
}

extern int Fn_826DDE80(int a, int b);
extern int g_835AAB48;
long long StoreVec4AndFlag(int a, unsigned* v) // retail 826E1C38
{
    int o = Fn_826DDE80(a, g_835AAB48);
    if (o == 0) {
        return (long long)(int)0x80300016;
    }
    *(unsigned*)(o + 0x44) = v[0];
    *(unsigned*)(o + 0x48) = v[1];
    *(unsigned*)(o + 0x4c) = v[2];
    *(unsigned*)(o + 0x50) = v[3];
    *(unsigned*)(o + 0xec) = *(unsigned*)(o + 0xec) | 2;
    return 0;
}
