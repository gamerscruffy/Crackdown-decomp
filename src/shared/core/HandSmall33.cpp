// Hand-decompiled small functions, batch 33 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void* Fn_82381650(int size, int tag, unsigned file, int line);
extern void* Fn_82185520(int n);
extern void*** g_82D1AEE8;
extern void* Fn_823818E0(int size, int tag);

extern char VT_820A7AFC[];
void* CloneObj0C(int p) // retail 82406D28
{
    int* o = (int*)Fn_82381650(0xc, 0x33, 0x820a539c, 0x3d);
    if (o == 0) {
        return 0;
    }
    o[0] = (int)VT_820A7AFC;
    o[1] = *(int*)(p + 4);
    o[2] = *(int*)(p + 8);
    return o;
}

extern int Fn_82AF0CD8(int s, int i);
extern int Fn_82AEFF88(int s, int i);
int LuaCallbackWithBool(void (*f)(int, bool), int L) // retail 824079D8
{
    int a = Fn_82AF0CD8(L, 1);
    int b = Fn_82AEFF88(L, 2);
    f(a, b != 0);
    return 0;
}

extern void Fn_823627B8();
extern unsigned Fn_82369678(int p, int b);
void UpdateSel550(int p, int b) // retail 82363730
{
    Fn_823627B8();
    if (*(int*)(p + 0x550) != 0) {
        unsigned v = Fn_82369678(p, b);
        *(unsigned*)(*(int*)(p + 0x550) + 0xc4) = (unsigned)*(unsigned char*)(*(int*)(p + 0x98) + (v & 0xff) + 0x2bf);
        *(char*)(*(int*)(p + 0x550) + 0xd4) = 1;
    }
}

long long NewBox4(int v, int* out) // retail 826DCEF0
{
    int* o = (int*)Fn_823818E0(4, 0x248e0000);
    if (o == 0) {
        return (long long)(int)0x8007000e;
    }
    *o = v;
    *out = (int)o;
    return 0;
}

extern char VT_8207F7A0[];
extern void Fn_821D6D68(void* a, int b, int c);
void DestroyRange40(int a, unsigned b, unsigned e) // retail 821D4CF0
{
    char t16[16];
    char t112[112];
    if (b != e) {
        int p = b + 0x34;
        unsigned n;
        do {
            int* q = (int*)p;
            Fn_821D6D68(t16, p - 4, *(int*)*q);
            if (*q != 0) {
                ScopeInit_82380BC0(t112, (void*)*q, 0);
                ScopeDone_82380C78(t112);
            }
            q[0] = 0;
            q[1] = 0;
            q[-4] = (int)VT_8207F7A0;
            n = p + 0xc;
            p = p + 0x40;
        } while (n != e);
    }
}

extern unsigned* Fn_82AEFEF0(int s, int i);
int LuaCallThiscall(int p, int L) // retail 826A57D0
{
    unsigned* q = Fn_82AEFEF0(L, 1);
    int adj = *q - 0x18;
    if (*q == 0) {
        adj = 0;
    }
    void (*f)(int) = (void (*)(int))(*(unsigned long long*)(p + 8) >> 0x20);
    f((int)(*(unsigned long long*)(p + 8) & 0xffffffff) + adj);
    return 0;
}

extern void Fn_82B672C4(unsigned p);
extern void Fn_82B672D4(unsigned p);
int LockedVirt38(int p) // retail 82A49B18
{
    Fn_82B672C4(0x82ba2fd0);
    void* o = *(void**)(p + 0x4c);
    int r = ((int (*)(void*))(*(void***)o)[0x38 / 4])(o);
    Fn_82B672D4(0x82ba2fd0);
    return r;
}

extern char VT_820EC27C[];
extern char VT_820EC244[];
extern void Fn_82709948();
void* DtorVT827069C0(void** p, unsigned flags) // retail 827069C0
{
    char scope[72];
    *p = VT_820EC27C;
    Fn_82709948();
    *p = VT_820EC244;
    if (flags & 1) {
        ScopeInit_82380BC0(scope, p, 0);
        ScopeDone_82380C78(scope);
    }
    return p;
}

extern int Fn_82688AD0(int p, int n);
int InitSentinel(int p) // retail 8267EAD8
{
    int n = Fn_82688AD0(p, 1);
    if (n != 0) {
        *(int*)n = n;
    }
    if ((int*)(n + 4) != 0) {
        *(int*)(n + 4) = n;
    }
    *(int*)(p + 4) = n;
    *(int*)(p + 8) = 0;
    return p;
}

extern char Fn_828463C0();
int IsSpecialOpcode(int p) // retail 82858A08
{
    if (Fn_828463C0() == 0) {
        unsigned v = (*(unsigned*)(p + 8) >> 7) & 0x7f;
        bool in;
        if (v < 0x52 || (in = true, 0x5e < v)) {
            in = false;
        }
        if (!in && v != 0x6f) {
            return 0;
        }
    }
    return 1;
}

int ReadFully(int a, int buf, int n) // retail 82AAAAB8
{
    int self = a;
    int got = 0;
    if (0 < n) {
        do {
            void* s = *(void**)(self + 8);
            int r = ((int (*)(void*, int, int))(*(void***)s)[0x14 / 4])(s, got + buf, n - got);
            got = r + got;
            if (r == 0) {
                return got;
            }
        } while (got < n);
    }
    return n;
}

extern void Fn_82185AD0(void* p, int a, int b, int c);
extern char VT_8207CB50[];
void* NewObjD4(int a, int b, int c) // retail 82A455E8
{
    int* o = (int*)Fn_82185520(0xd4);
    if (o == 0) {
        return 0;
    }
    Fn_82185AD0(o, a, b, c);
    *o = (int)VT_8207CB50;
    return o;
}

extern float g_82BAB360;
extern void Fn_8219DA48();
extern void Fn_8218FAF8(double a, double b, int p, int q, int c, int d, int e);
void StartPhase110(int p) // retail 8219D9C8
{
    if (*(int*)(p + 0x110) == 0) {
        Fn_8219DA48();
    }
    if (*(int*)(p + 0x110) == 1 || *(int*)(p + 0x110) == 2) {
        *(int*)(p + 0x110) = 3;
        Fn_8218FAF8((double)g_82BAB360, 0.5, p, p + 0x13c, 0, 0, 1);
    }
}

extern int Fn_821FA3D8();
extern void Fn_82419108();
void SetGlobal898(void** p, int v) // retail 8265E1C0
{
    if (*(int*)(Fn_821FA3D8() + 0x898) != v) {
        *(int*)(Fn_821FA3D8() + 0x898) = v;
        Fn_82419108();
        ((VFn0)(*(void**)p))(p);
    }
}

extern void Fn_82A80A38();
extern void Fn_82A80FE0(int p);
extern void Fn_82A7C938(int p);
extern void Free_82381960(int p);
int ReleaseRef8(int p) // retail 82A7CFC0
{
    if (p != 0) {
        unsigned n = *(unsigned*)(p + 8) - 1;
        *(unsigned*)(p + 8) = n;
        if (n == 0) {
            Fn_82A80A38();
            Fn_82A80FE0(p + 0x130);
            Fn_82A7C938(p);
            Free_82381960(p);
        }
    }
    return 0;
}

extern void Fn_82838AB8(int a, int b, int c, int d);
extern char* g_82B95920;
void CompileShaderCb(int a, int b, int c, void (*cb)(int, unsigned, char*, int, int, int), int d) // retail 828F0668
{
    if (c != 0) {
        Fn_82838AB8(c, 7, b, 0);
    }
    if (cb != 0 && d != 0) {
        cb(d, 0x820327b8, g_82B95920, 10, b, 0);
    }
}

extern void Fn_829A2868(void* p, unsigned a);
void SetFloat1494(float f, int p) // retail 82503EB8
{
    char tmp[16];
    *(float*)(p + 0x1494) = f;
    Fn_829A2868(tmp, 0x830a33c0);
    unsigned* v = (unsigned*)((p + 0x14b0U) & 0xfffffff0);
    v[0] = 0x4f800000;
    v[1] = 0x4f800000;
    v[2] = 0x4f800000;
    v[3] = 0x4f800000;
}

extern void Fn_824E5940();
int DtorThunk24E5940(int p, unsigned flags) // retail 829F35E8
{
    Fn_824E5940();
    if (flags & 1) {
        ((void (*)(void*, int, int, int))(*g_82D1AEE8)[0x14 / 4])(g_82D1AEE8, p, 0x18, 0x24);
    }
    return p;
}

extern void Fn_827444A8(int a, int b, int c);
void FreePages(unsigned* p) // retail 82942C98
{
    if (p[2] != 0) {
        Fn_827444A8(p[2], ((p[0] + 2) & 0xffff) * 0x10000 - (p[0] + 2), 0xc000);
        p[2] = 0;
    }
    p[0] = 0;
    p[1] = 0;
    p[3] = 0;
    p[4] = 0;
}

extern long long Fn_82769698(unsigned a, int b, unsigned* c, int d, int e);
long long WalkChain24(int a, int b, unsigned x, unsigned v) // retail 8276BE98
{
    unsigned stk = v;
    x = ~x;
    do {
        long long r = Fn_82769698(x, b, &stk, 1, 0);
        if ((int)r < 0) {
            return r;
        }
        x = *(unsigned*)(x + 0x24);
    } while (x != 0);
    return 0;
}

extern void Fn_826E3A10(void* a, void* b);
extern void Fn_826D9790(int a, void* p);
unsigned QueryUInt(int a) // retail 826E39C8
{
    unsigned v[4];
    char tmp[32];
    Fn_826E3A10(tmp, v);
    Fn_826D9790(a, tmp);
    return v[0];
}

extern void Fn_82ABDF90(void* d, int s, int n);
void MoveRange192(int* out, int p, int d, unsigned s, unsigned e) // retail 82724AA8
{
    if (s != d) {
        unsigned lim = *(unsigned*)(p + 8);
        int cur = (int)s;
        if (s != lim) {
            do {
                Fn_82ABDF90((void*)d, cur, 0xc0);
                cur = cur + 0xc0;
                d = d + 0xc0;
            } while ((unsigned)cur != lim);
        }
        *(int*)(p + 8) = d;
    }
    *out = (int)s;
}

extern void Fn_82A13110();
extern char Fn_82A12F08(int a, int b, int c);
extern void Fn_82A133A8(int a, int b, int c);
extern void Fn_82A131C8();
extern void Fn_82A13250(int a, int b, int c);
bool Process5F98(int a, int b, int c) // retail 82A05F98
{
    Fn_82A13110();
    char r = Fn_82A12F08(a, b, c);
    if (r == 0) {
        Fn_82A133A8(a, b, c);
    } else {
        Fn_82A131C8();
        Fn_82A13250(a, b, c);
    }
    return r != 0;
}

extern int Fn_82ACE6A0();
extern int Fn_82ABC8D0(int a, int b);
int FindIfValid(int b) // retail 82ABCC00
{
    int r = Fn_82ACE6A0();
    int out;
    if (r == 0) {
        out = 0;
    } else {
        int t = Fn_82ABC8D0(r, b);
        out = 0;
        if (t == 0) {
            out = r;
        }
    }
    return out;
}

extern int Fn_827133F8();
extern void Fn_82552BC0(int a, int b, void* c);
extern char VT_820D8FE4[];
extern void* g_82C64070;
extern void Fn_82AB55D8(unsigned p);
void ShutdownStatic82C64070(void) // retail 82B3FC98
{
    char tmp[16];
    int p = Fn_827133F8();
    Fn_82552BC0(p, **(int**)(p + 4), tmp);
    g_82C64070 = VT_820D8FE4;
    Fn_82AB55D8(0x82b63860);
}

int GetSlotPtr85(int p) // retail 8234A110
{
    if ((*(unsigned char*)(*(int*)(p + 4) + 0xbb) & 1) != 0) {
        void* o = *(void**)(p + 4);
        unsigned i = ((unsigned (*)(void*))(*(void***)o)[0x328 / 4])(o);
        if ((i & 0xff) != 0xff) {
            unsigned v = *(unsigned*)(((i & 0xff) + 0x85) * 4 + p);
            if (v != 0) {
                return v + 4;
            }
        }
    }
    return 0;
}

extern void Fn_8224F0B0();
int SetPair38(double a, double b, int p, int i) // retail 8224F040
{
    if (*(int*)(p + 0x38) < i) {
        return 0;
    }
    if (i == *(int*)(p + 0x38)) {
        Fn_8224F0B0();
        return 1;
    }
    *(float*)(i * 4 + p) = (float)a;
    *(float*)((i + 7) * 4 + p) = (float)b;
    return 1;
}

extern char VT_82046EA0[];
extern char VT_820E5958[];
extern void Fn_82AB7048();
void DtorBody82950E08(int* p) // retail 82950E08
{
    *p = (int)VT_82046EA0;
    if (p[3] != 0) {
        Fn_82AB7048();
    }
    *p = (int)VT_820E5958;
}

extern char VT_82678F68[];
extern int g_82DE44A8;
extern void Fn_82624650();
int DtorVT826245D0(int p, unsigned flags) // retail 826245D0
{
    char scope[72];
    Fn_82624650();
    *(char**)(p + 0x168) = VT_82678F68;
    g_82DE44A8 = g_82DE44A8 - 1;
    if (flags & 1) {
        ScopeInit_82380BC0(scope, (void*)p, 1);
        ScopeDone_82380C78(scope);
    }
    return p;
}

extern int g_82BA4500[];
extern int Fn_82AC7BA8();
extern void Fn_82ABA740(int n);
void LockSlot(int i) // retail 82AC7CE8
{
    if (g_82BA4500[i * 2] == 0 && Fn_82AC7BA8() == 0) {
        Fn_82ABA740(0x11);
    }
    Fn_82B672C4(g_82BA4500[i * 2]);
}

void CopyFlagIfSameType(int* a, int* b) // retail 82A0DFD0
{
    int x = ((int (*)(void*))(*(void***)b)[8 / 4])(b);
    int y = ((int (*)(void*))(*(void***)a)[8 / 4])(a);
    if (x == y) {
        *(char*)(a + 1) = *(char*)(b + 1);
    }
}

extern char VT_82693D68[];
extern int Fn_82691EE0();
extern void Fn_82682EF0(int a, int b, void* c);
void DtorBody8268CFE0(int* p) // retail 8268CFE0
{
    char tmp[16];
    *p = (int)VT_82693D68;
    int o = p[1];
    if (o != 0) {
        *(int*)(o + 4) = *(int*)(o + 4) - 1;
        if (*(int*)(p[1] + 4) == 0) {
            int g = Fn_82691EE0();
            Fn_82682EF0(g + 4, *(int*)(g + 8), tmp);
            p[1] = 0;
        }
    }
}

extern void Fn_8241DD68(int p);
void ThunkCallVirt10(int p) // retail 8241D5D0
{
    int adj = *(int*)(*(int*)(p - 0x18) + 0xc) + p;
    void* o = *(void**)(adj + 4);
    ((VFn0)(*(void***)o)[0x10 / 4])(o);
    Fn_8241DD68(adj - 0x18);
}

void DtorBody82977440(int* p) // retail 82977440
{
    int n = p[4];
    if (0 < n) {
        int off = 0;
        do {
            if (*(short*)(p[3] + off) != -1) {
                void* o = *(void**)p[2];
                ((VFn0)(*(void***)o)[0x10 / 4])(o);
            }
            n = n - 1;
            off = off + 2;
        } while (n != 0);
    }
    ((VFn1I)(*(void***)p)[0])(p, 1);
}

extern int g_8309153C;
extern void Fn_82478360(void* p);
int* Ctor82474370(int* p, int* o, char k, int a, int b) // retail 82474370
{
    char t4[4];
    char t12[12];
    *p = g_8309153C;
    if (k == 2) {
        ((void (*)(void*, void*, int))(*(void***)o)[0x7c / 4])(t12, o, b);
    } else {
        Fn_82478360(t4);
    }
    return p;
}

extern void Fn_82A8AF38();
extern short Fn_82A8E6C8(int p);
extern void Fn_82A8E4E8(int p);
long long Init1C24(int p) // retail 82A8AFA0
{
    Fn_82A8AF38();
    if (Fn_82A8E6C8(p + 0x34) == 0) {
        *(int*)(p + 0x1c) = p + 0x40;
        *(short*)(p + 0x20) = 0xa0;
        *(int*)(p + 0x24) = p + 0x180;
        *(short*)(p + 0x28) = 9;
        return 0;
    }
    Fn_82A8E4E8(p + 0x34);
    return (long long)(int)0x80004005;
}

extern void Fn_82A1D938(int p, unsigned i, void* o);
void ForEachEntry6C(int p) // retail 82185428
{
    char tmp[8];
    int o = *(int*)(p + 0x6c);
    if (o != 0) {
        unsigned i = 0;
        if (*(int*)(o + 0xc) != 0) {
            do {
                Fn_82A1D938(o, i, tmp);
                o = *(int*)(p + 0x6c);
                i = i + 1;
            } while (i < *(unsigned*)(o + 0xc));
        }
    }
}

extern long long Fn_82A9B068(int a, long long b, unsigned c);
extern void Fn_82AA8908();
long long CheckNonNull(int a, int p) // retail 82AA8B78
{
    if (p == 0) {
        return Fn_82A9B068(a, -500, 0x8207caa8);
    }
    Fn_82AA8908();
    return 0;
}

int CallVirtFlagC(int p, int b, int* out) // retail 82693BC0
{
    void* o = *(void**)(p + 0xc);
    char r = ((char (*)(void*))(*(void***)o)[0])(o);
    if (r != 0) {
        *out = 1;
    }
    return 0;
}
