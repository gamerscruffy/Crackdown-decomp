// Hand-decompiled small functions, batch 34 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void* Fn_82381650(int size, int tag, unsigned file, int line);
extern void Free_82381960(int p, unsigned tag);
extern void*** g_82D1AEE8;
extern void Fn_82832CE8(unsigned a, unsigned b, unsigned c, unsigned d, int e);
extern int Fn_828463C0();
extern int Fn_823508F8();
extern void Fn_82628918(int a, int b, int c, int d, int e);
extern int Fn_821FA3D8();
extern void Fn_82419108();

extern void Fn_82744DE8(unsigned* out);
extern unsigned long long g_82D30190;
unsigned long long SystemTimeMs(void) // retail 82AC05A8
{
    unsigned t[2];
    Fn_82744DE8(t);
    return ((((unsigned long long)t[0] << 0x20) - g_82D30190) + t[1]) / 10000 & 0xffffffff;
}

extern int g_831A4688;
extern int* g_82CFDCB0;
extern int g_82CFDCC0[];
extern void Fn_825E5D30(int v);
void NotifyAll825E5CB8(int a, int* p) // retail 825E5CB8
{
    if (*p == g_831A4688) {
        int* q = g_82CFDCC0;
        if (g_82CFDCB0 != g_82CFDCC0) {
            do {
                Fn_825E5D30(*q);
                q = q + 1;
            } while (q != g_82CFDCB0);
        }
    }
}

int IsValidRange846468(int p) // retail 82846468
{
    if (Fn_828463C0() == 0) {
        if ((*(unsigned char*)(p + 0xc) & 1) == 0 || (*(unsigned*)(p + 0x10) & 0x1fff) > 0x1ffe) {
            return 0;
        }
        return 1;
    }
    return 1;
}

extern void Fn_826AF038(int a, int b, int c, unsigned long long m);
int SetBitMask(int p, int b, int c) // retail 8261BA08
{
    Fn_826AF038(*(int*)(p + 4), b, c, 0x8000000000000000ULL >> ((b + 0x20U) & 0x7f));
    return 0;
}

extern void Fn_82132978(int p);
extern void Fn_82981F68(int p);
extern int g_82DE3EEC;
extern void Fn_82481E28(int p);
void Reset324(int p) // retail 82607020
{
    Fn_82132978(*(int*)(p + 0x324));
    if (*(int*)(p + 0x324) != 0 && *(int*)(*(int*)(p + 0x324) + 8) != 0) {
        Fn_82981F68(g_82DE3EEC);
    }
    *(int*)(p + 0x2d0) = 0;
    Fn_82481E28(p);
}

void CopyIntIfSameType(int* a, int* b) // retail 82A0D460
{
    int x = ((int (*)(void*))(*(void***)b)[8 / 4])(b);
    int y = ((int (*)(void*))(*(void***)a)[8 / 4])(a);
    if (x == y) {
        a[1] = b[1];
    }
}

extern char VT_82054724[];
extern char VT_8207CAEC[];
extern void (*g_82BA2BFC)();
void DtorBody82A2EBA0(int* p) // retail 82A2EBA0
{
    *p = (int)VT_82054724;
    if (p[2] != 0) {
        g_82BA2BFC();
    }
    *p = (int)VT_8207CAEC;
}

extern void Fn_82802460();
int DtorFree805520(int p, unsigned flags) // retail 82805520
{
    Fn_82802460();
    if (flags & 1) {
        Free_82381960(p, 0x24810000);
    }
    return p;
}

extern int Fn_82AF0CD8(int s, int i);
extern void Fn_82560B30(int s, int v);
void LuaCallMember(int p, int L) // retail 821DEDB8
{
    int (*f)() = *(int (**)())(p + 0xc);
    Fn_82AF0CD8(L, 1);
    int r = f();
    Fn_82560B30(L, r);
}

extern void (*g_82D2B19C)(int);
int FreeHolder(int* p) // retail 82A94008
{
    int o = *p;
    if (o != 0) {
        if (*(int*)(o + 8) != 0) {
            g_82D2B19C(0);
            *(int*)(o + 8) = 0;
        }
        g_82D2B19C(o);
    }
    return 0;
}

extern int Fn_828CCED8(int a, int b);
extern int Fn_829196F8(int p, int a, int b);
int NewWith3C4B(int a, int o) // retail 8291A1B8
{
    int arena = *(int*)(o + 0x1ac);
    int* p = (int*)Fn_828CCED8(arena, 0x3c4);
    *p = arena;
    if (p + 1 == 0) {
        return 0;
    }
    return Fn_829196F8((int)(p + 1), a, o);
}

extern int g_82DE2678;
extern int Fn_823ECE08();
bool MarkSlot(int a, int i, int base) // retail 823911A0
{
    int p = i * 0x28 + base + g_82DE2678;
    char old = *(char*)(p + 0xa38);
    *(char*)(p + 0xa38) = 1;
    int o = Fn_823ECE08();
    *(char*)(o + 0x9a) = 0;
    return old == 0;
}

extern long long Fn_8276D620();
long long SetRange54(int p, int a, int b) // retail 82763358
{
    if (b == 0 || a != 0) {
        *(int*)(p + 0x54) = a;
        *(int*)(p + 0x58) = b;
        long long r = Fn_8276D620();
        if (-1 < (int)r) {
            r = 0;
        }
        return r;
    }
    return (long long)(int)0x8876086c;
}

extern void Fn_8213C1C0(int a, int b, int c, long long d);
void ConstructRange1C(int a, int b, int e, int p) // retail 823223C0
{
    if (b != e) {
        int d = b - p;
        do {
            if (p != 0) {
                *(int*)(p + 0x18) = 7;
                *(int*)(p + 0x14) = 0;
                *(short*)(p + 4) = 0;
                Fn_8213C1C0(p, d + p, 0, -1);
            }
            p = p + 0x1c;
        } while (d + p != e);
    }
}

extern int Fn_82865E08(unsigned* p, int n);
void PushBack8(unsigned* p, long long v) // retail 828A6CA0
{
    int a;
    if ((p[1] & 1) == 0) {
        unsigned u = *p & 0xfffffffe;
        a = u - 4;
        if (a != 0) {
            if (*(int*)(u + 4) + 1U <= *(unsigned*)(u + 8)) {
                goto have;
            }
        }
    }
    a = Fn_82865E08(p, 1);
have:
    int n = *(int*)(a + 8);
    *(int*)(a + 8) = n + 1;
    *(long long*)((n + 2) * 8 + a) = v;
}

extern char VT_8207FC18[];
extern char VT_820E5958[];
extern void Fn_8231D2E8();
void* DtorVT821E0808(void** p, unsigned flags) // retail 821E0808
{
    char scope[72];
    *p = VT_8207FC18;
    Fn_8231D2E8();
    *p = VT_820E5958;
    if (flags & 1) {
        ScopeInit_82380BC0(scope, p, 1);
        ScopeDone_82380C78(scope);
    }
    return p;
}

extern void Fn_82ABDF90(void* d, unsigned s, int n);
extern long long Fn_8282BE40(int a, int b);
extern void Fn_82AC2320();
void CopyOrDefault(int a, int dst, int c, int d) // retail 8282BEB8
{
    if (Fn_8282BE40(d, c) == 0) {
        Fn_82ABDF90((void*)dst, 0x82029d6c, 0xf);
    } else {
        Fn_82AC2320();
    }
}

extern void Fn_82171AA0(double d, int a, void* t);
void CallVirt14MinusFive(int* p, int a) // retail 82136118
{
    char tmp[48];
    double d = (double)((double (*)(void*))(*(void***)p)[0x14 / 4])(p);
    Fn_82171AA0((double)(float)(d - 5.0), a, tmp);
}

extern float Fn_82AB60E0(double x);
void SetRadians2C(double deg, int p) // retail 82573EA0
{
    double d = (double)Fn_82AB60E0((double)(float)(deg * 0.01745329238474369));
    *(float*)(p + 0x2c) = (float)d;
}

bool CallVirt1C(int p) // retail 82189A10
{
    int o = *(int*)(p + 0x124) - 0x20;
    if (*(int*)(p + 0x124) == 0) {
        o = 0;
    }
    void* q = *(void**)(o + 0x1420);
    int r = ((int (*)(void*))(*(void***)q)[0x1c / 4])(q);
    return r != 0;
}

extern char Fn_82901B68(int* p);
int CanUse901C18(int* p) // retail 82901C18
{
    if (((char (*)(void*))(*(void***)p)[0x4c / 4])(p) == 0 || Fn_82901B68(p) == 0 ||
        (((unsigned)p[0x39] >> 1) & 1) != 0) {
        return 0;
    }
    return 1;
}

extern char VT_820A41A8[];
void* NewObj1C(void) // retail 823A0FD8
{
    int* o = (int*)Fn_82381650(0x1c, 0x10, 0x820a1d08, 0x3a);
    if (o == 0) {
        return 0;
    }
    o[1] = 0;
    o[2] = 0;
    o[3] = 0;
    o[4] = 0;
    o[5] = 0;
    o[0] = (int)VT_820A41A8;
    return o;
}

extern void Fn_82A7AED8(int p, unsigned s);
void WriteBytes(int self, int dst, unsigned n) // retail 8270BA10
{
    int* c = *(int**)(self + 0x154);
    if ((unsigned)c[1] < n) {
        Fn_82A7AED8(self, 0x820ec2d4);
    }
    Fn_82ABDF90((void*)dst, *c, n);
    *c = *c + n;
    c[1] = c[1] - n;
}

extern void Fn_82AD6B68();
void FreeBuf828263E8(int* p) // retail 828263E8
{
    if (p == 0) {
        Fn_82AD6B68();
    } else if (p[2] != 0) {
        Free_82381960(*p, 0x24870000);
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
}

extern void Fn_8268DEF0();
extern void Fn_82674D48();
void SetMode6BE(int a, int m) // retail 82674CC8
{
    if (m == 0) {
        *(char*)(Fn_821FA3D8() + 0x6be) = 0;
        Fn_82419108();
    } else if (m == 1) {
        *(char*)(Fn_821FA3D8() + 0x6be) = 1;
        Fn_82419108();
    }
    Fn_8268DEF0();
    Fn_82674D48();
}

extern void Fn_8294E030(int p, int v, int n);
extern void Fn_8294F5D8(int* p);
int* InitBuf128(int* p) // retail 8294F6C8
{
    int b = (int)((void* (*)(void*, int, int))(*g_82D1AEE8)[0x10 / 4])(g_82D1AEE8, 0x80, 0x14);
    p[0] = b;
    Fn_8294E030(b, 0, 0x80);
    p[1] = 0;
    p[2] = 0xf;
    Fn_8294F5D8(p);
    return p;
}

extern float Fn_82137C80(int p);
double SumEntries14(int p) // retail 82138360
{
    int q = p + 4;
    double sum = 0.0;
    if (q != p + 0x2c) {
        do {
            double d = (double)Fn_82137C80(q);
            q = q + 0x14;
            sum = (double)(float)(d + sum);
        } while (q != p + 0x2c);
    }
    return sum;
}

extern int Fn_82A9AA00();
int CheckRet826272E0(int* p) // retail 826272E0
{
    if (((char (*)(void*))(*(void***)p)[0xc / 4])(p) == 0) {
        return 0;
    }
    Fn_82628918(Fn_823508F8(), 1, 0, 0, 0);
    return 1;
}

extern unsigned g_82D299A0;
extern char g_82BA2E64;
extern int g_82D29998;
extern char g_82D29958[];
extern void Fn_82AB55D8(unsigned p);
void* GetStaticObj82D29958(void) // retail 82A3CE58
{
    if ((g_82D299A0 & 1) == 0) {
        g_82D299A0 = g_82D299A0 | 1;
        if (g_82BA2E64 != 0) {
            g_82D29998 = 0;
        }
        g_82BA2E64 = 0;
        Fn_82AB55D8(0x82b66d08);
    }
    return g_82D29958;
}

extern int Fn_82611C20();
extern void Fn_8213BF98(int a, unsigned s);
int PickName611C68(int a, int p) // retail 82611C68
{
    unsigned s;
    if (*(int*)(p + 0xd8) == 0) {
        if (*(int*)(p + 0xe0) != 0 && *(int*)(p + 0xe0) == 1) {
            s = 0x820dd420;
            goto done;
        }
    } else if (*(int*)(p + 0xd8) == 1) {
        s = 0x820dd444;
        goto done;
    }
    s = 0x8209f1fc;
done:
    Fn_8213BF98(a, s);
    return a;
}

int Trigger679AA8(int p) // retail 82679AA8
{
    if (*(unsigned*)(p + 0xe4) < 3) {
        return 0;
    }
    Fn_82628918(Fn_823508F8(), 0xe, 0, 0, 0);
    return 1;
}

void SetField28Checked(int p, int v) // retail 82838518
{
    if (p == 0) {
        Fn_82832CE8(0, 0x82028e84, 0x8202bfb8, 0x8202c360, 0x1c4);
    }
    *(int*)(p + 0x28) = v;
}
