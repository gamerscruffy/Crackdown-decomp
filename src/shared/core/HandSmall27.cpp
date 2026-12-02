// Hand-decompiled small functions, batch 27 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef void (*VFn2)(void*, int, int);
typedef int (*VFnI)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* Fn_82185520(int n);
extern void Free_82381960_1(void* p);
extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Fn_82832CE8(unsigned a, unsigned b, unsigned c, unsigned d, int e);

extern void* Fn_82A39058(void* p, int a);
void* NewObj1CC(int a) // retail 82A3ABA8
{
    void* p = Fn_82185520(0x1cc);
    if (p == 0) {
        return 0;
    }
    return Fn_82A39058(p, a);
}

extern int Fn_82460250();
int CallChildVirt20() // retail 82662538
{
    int r = Fn_82460250();
    ((VFn0)VSLOT(*(int*)(r + 0xc), 0x20))(*(void**)(r + 0xc));
    return 1;
}

extern float Fn_8219E7E8();
int UpdateMinDistanceAC(int p, int v) // retail 8219E688
{
    float d = Fn_8219E7E8();
    if (d < *(float*)(p + 0xac)) {
        *(float*)(p + 0xac) = d;
        *(int*)(p + 0xbc) = v;
    }
    return 1;
}

extern void Fn_826B3070();
int CallB3070_0() // retail 827690A0
{
    Fn_826B3070();
    return 0;
}

extern void Fn_826ACC90(int p);
void CopyAddRef3(int* dst, int src) // retail 825A7490
{
    int v = *(int*)(src + 0x3080);
    if (v != 0) {
        Fn_826ACC90(v);
    }
    *dst = v;
    v = *(int*)(src + 0x307c);
    if (v != 0) {
        Fn_826ACC90(v);
    }
    dst[1] = v;
    v = *(int*)(src + 0x2d14);
    if (v != 0) {
        Fn_826ACC90(v);
    }
    dst[2] = v;
}

extern int Fn_826D8B18(int a, int* out);
int SetField10Checked(int a, int b, int* p) // retail 826D59F8
{
    int t[4];
    Fn_826D8B18(b, t);
    if (t[0] == 0 || p[0] != 2) {
        return 0x80070057;
    }
    *(int*)(t[0] + 0x10) = p[1];
    return 0;
}

void DecrementCounterAndVirt30(int p, int b, int idx) // retail 82200520
{
    if (*(int**)(p + 0x28) != 0) {
        ((VFn0)VSLOT(*(int*)(p + 0x28), 0x30))(*(void**)(p + 0x28));
    }
    int off = (idx + 0x1a) * 4;
    *(int*)(off + p) = *(int*)(off + p) - 1;
}

extern void* VT_820547C0[];
unsigned* NewObj18(unsigned a) // retail 82A309B0
{
    unsigned* p = (unsigned*)Fn_82185520(0x18);
    if (p == 0) {
        return 0;
    }
    p[1] = a;
    *p = (unsigned)VT_820547C0;
    p[2] = 0;
    p[3] = 0;
    *(short*)(p + 4) = 0;
    p[5] = 0;
    return p;
}

void CallVirt0OnRange(int a, int* b, int* e) // retail 8244F638
{
    for (; b != e; b = b + 0x2c) {
        unsigned* o = (unsigned*)(*(int*)(*b + 4) + (int)b);
        ((VFn1I)VSLOT(o, 0))(o, 0);
    }
}

void ReleaseScoped1AndClear(int* p) // retail 8224AD40
{
    char buf[64];
    if (*p != 0) {
        ScopeInit_82380BC0(buf, (void*)*p, 1);
        ScopeDone_82380C78(buf);
        *p = 0;
    }
    p[1] = 0;
}

extern void* Fn_82843650(int a, int b, int c);
void LinkNode1A(int a, unsigned v, unsigned f) // retail 82845D98
{
    unsigned* p = (unsigned*)Fn_82843650(a, 0x14, 0x1a);
    p[3] = v;
    *p = (f & 0xfff) << 0xd | 0x40000000 | (*p & 0xfe001fff);
    p[2] = *(unsigned*)(v + 4);
    *(unsigned**)(v + 4) = p;
}

extern int Fn_82B67164(int a, int b, int c);
unsigned MapErrorCode(int a, int c) // retail 82744B50
{
    unsigned r = Fn_82B67164(a, 7, c);
    if ((int)r < 0) {
        unsigned code = r & 0xffff;
        if ((r & 0x1fff0000) != 0x70000) {
            code = 0x65b;
        }
        return code;
    }
    return 0;
}

extern void Fn_82929750(int a, int b, int c, int d);
void ForwardWith0(int p, int b, int c) // retail 82AA3658
{
    Fn_82929750(*(int*)(p + 0x14), b, c, 0);
}

extern void* VT_820537AC[];
unsigned* NewObjC_B() // retail 82A0D600
{
    unsigned* p = (unsigned*)Fn_82185520(0xc);
    if (p == 0) {
        return 0;
    }
    *(char*)(p + 1) = 0;
    *p = (unsigned)VT_820537AC;
    return p;
}

extern int g_82D0D010;
extern int g_82D0D014;
extern int g_82D0D018;
extern void Fn_8293F830(int a);
void ReleaseRefGlobal82D0D010() // retail 8293CDC0
{
    g_82D0D014 = g_82D0D014 - 1;
    if (g_82D0D014 == 0) {
        Fn_8293F830(g_82D0D010);
        g_82D0D010 = 0;
        g_82D0D018 = 0;
    }
}

void CallVirt0ThenVirt8_44(int* p) // retail 8249EF28
{
    ((VFn2)VSLOT(p, 0))(p, *(int*)(p[1] + 0x44), 0);
    ((VFn0)VSLOT(p, 8))(p);
}

extern int g_82DE23A4;
extern void Fn_822041D8(int p);
extern int Fn_821E5F20(int a, int b);
extern void Fn_82201968(int p);
void ResetOnFlagDD(int p) // retail 82204910
{
    if (*(char*)(p + 0xdd) != 0) {
        Fn_822041D8(p - 0x1c);
        int v = Fn_821E5F20(g_82DE23A4, *(int*)(p + 0xe0));
        *(int*)(p + 0xe0) = v;
        *(char*)(p + 0xdd) = 0;
    }
    Fn_82201968(p);
}

extern char Fn_82A271F0();
extern void Fn_82A27B78(int p, int a);
int InitIfValid(int p) // retail 82A03CA8
{
    if (Fn_82A271F0() == 0) {
        return 0;
    }
    if (*(int*)(p + 0x1c) == 0) {
        Fn_82A27B78(p, 100);
    }
    return 1;
}

bool IsAbsLEHalf(int* p) // retail 824800A8
{
    float f = ((float (*)(void*))VSLOT(p, 0x358))(p);
    return f <= 0.5f && f >= -0.5f;
}

int ScopedFreeTwo(int p) // retail 826DC438
{
    char b1[64];
    char b2[64];
    if (p != 0) {
        if (*(int*)(p + 4) != 0) {
            ScopeInit_82380BC0(b1, (void*)*(int*)(p + 4), 0);
            ScopeDone_82380C78(b1);
        }
        ScopeInit_82380BC0(b2, (void*)p, 0);
        ScopeDone_82380C78(b2);
    }
    return 0;
}
