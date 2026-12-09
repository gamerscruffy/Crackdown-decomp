// Hand-decompiled small functions, batch 28 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef void (*VFn2)(void*, int, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* Fn_82185520(int n);
extern void Free_82381960_1(void* p);
extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Fn_82832CE8(unsigned a, unsigned b, unsigned c, unsigned d, int e);
extern void* Fn_82793948(int a, int b);

extern int Fn_828CCED8(int a, int b);

extern int Fn_82916E28(int* p, int a, int b, int c);
int* NewArenaObj34_A(int a, int b, int c) // retail 82925D48
{
    int t = *(int*)(c + 0x1ac);
    int* p = (int*)Fn_828CCED8(t, 0x34);
    *p = t;
    if (p + 1 == 0) {
        return 0;
    }
    return (int*)Fn_82916E28(p + 1, a, b, c);
}

extern int Fn_82917250(int* p, int a, int b, int c);
int* NewArenaObj34_B(int a, int b, int c) // retail 82925EA8
{
    int t = *(int*)(c + 0x1ac);
    int* p = (int*)Fn_828CCED8(t, 0x34);
    *p = t;
    if (p + 1 == 0) {
        return 0;
    }
    return (int*)Fn_82917250(p + 1, a, b, c);
}

extern int Fn_82917A68(int* p, int a, int b, int c);
int* NewArenaObj38(int a, int b, int c) // retail 82925DF8
{
    int t = *(int*)(c + 0x1ac);
    int* p = (int*)Fn_828CCED8(t, 0x38);
    *p = t;
    if (p + 1 == 0) {
        return 0;
    }
    return (int*)Fn_82917A68(p + 1, a, b, c);
}

extern int Fn_829191E8(int* p, int a, int b);
int* NewArenaObj3C4_C(int a, int b) // retail 8291A580
{
    int t = *(int*)(b + 0x1ac);
    int* p = (int*)Fn_828CCED8(t, 0x3c4);
    *p = t;
    if (p + 1 == 0) {
        return 0;
    }
    return (int*)Fn_829191E8(p + 1, a, b);
}

extern void Fn_82188170();
extern void Fn_82189880(unsigned a, int b);
extern void Fn_82AB4730(unsigned* p);
extern void* VT_8207CBF8[];
extern void* VT_8207CCA0[];
void DtorVTCBF8(unsigned* p) // retail 82187528
{
    *p = (unsigned)VT_8207CBF8;
    Fn_82188170();
    *p = (unsigned)VT_8207CCA0;
    if (p[0xe] != 0) {
        Fn_82189880(p[0xe], 1);
    }
    Fn_82AB4730(p + 1);
}

int AssertIfNonZero10C(int* p) // retail 82838B70
{
    if (*p == 0) {
        return 0x20;
    }
    Fn_82832CE8(0, 0x82028e84, 0x8202c644, 0x8202c668, 0x10c);
    return 0;
}

extern void Fn_8238B220();
void CallThenVirt8Field18(int p) // retail 8238D770
{
    Fn_8238B220();
    void* pSub = (void*)(p + 0x18);
    ((VFn0)VSLOT(pSub, 8))(pSub);
}

int Field14IsSetOrVirt2C(int* p) // retail 82A050D8
{
    if (p[5] == 0) {
        return 0;
    }
    if (p[0x1f] == 0) {
        ((VFn0)VSLOT(p, 0x2c))(p);
    }
    return 1;
}

extern void Fn_82195DD0();
extern void Fn_823BEDD0(int* p, int* q, int n);
void CompactAndVirt44(int* p) // retail 8218E660
{
    Fn_82195DD0();
    Fn_823BEDD0(p + 0x5c, p + 0x60, (p[0x5c] - (int)(p + 0x60)) >> 2);
    if (*(char*)((int)p + 0x9a) == 0) {
        ((VFn1I)VSLOT(p, 0x44))(p, 0);
    }
}

extern int Fn_82A9B068(int a, int b, unsigned c);
extern void Fn_82AA83F8();
int CheckNonNullOrErr(int a, int b) // retail 82AA8830
{
    if (b == 0) {
        return Fn_82A9B068(a, -500, 0x8207caa8);
    }
    Fn_82AA83F8();
    return 0;
}

extern void Fn_82953148(int a, void* b, int c, int d);
void SendShort(int a, unsigned short v) // retail 829533E0
{
    unsigned short t = v;
    Fn_82953148(a, &t, 2, 1);
}

extern int Fn_82746628();
extern void Fn_82B67CE4(int a, int b, int c, int d, int e, int f, int g, int h);
void ForwardUnlessSet(int a, int b, int c, int d, int e, int f, int g, int h) // retail 8292A900
{
    if (Fn_82746628() == 0) {
        Fn_82B67CE4(a, b, c, d, e, f, g, h);
    }
}

extern int Fn_82486AD8();
void VirtOnTarget78(int p, int a) // retail 822A1AC8
{
    unsigned char c = (unsigned char)Fn_82486AD8();
    if (c != 0 && *(int*)(p + 0x141c) != 0 && *(int*)(p + 0x141c) != 0x20) {
        int* q = (int*)(*(int*)(p + 0x141c) - 0x20);
        if (*(int*)(p + 0x141c) == 0) {
            q = 0;
        }
        ((VFn1I)VSLOT(q, 0x78))(q, a);
    }
}

extern void Fn_82517940();
void AddByte8D8ToCounter(int p) // retail 825299F0
{
    *(short*)(p + 0x4a) = *(short*)(p + 0x4a) + 1;
    *(double*)(p + 0x38) = (double)*(unsigned char*)(p + 0x8d8) + *(double*)(p + 0x38);
    Fn_82517940();
}

extern int Fn_82A19468(int a, unsigned b);
void ClampTo4(float f, int p) // retail 82A3A5C8
{
    int r = Fn_82A19468(*(int*)(*(int*)(p + 4) + 0x14), 0x82d1d5d8);
    if (r == 0 || f <= *(float*)(r + 4)) {
        *(float*)(p + 0x10) = f;
    } else {
        *(float*)(p + 0x10) = *(float*)(r + 4);
    }
}

extern int g_82D1AEE8;
extern void* VT_820E5958[];
unsigned* DtorVT5958_15(unsigned* p, unsigned flags) // retail 82951340
{
    *p = (unsigned)VT_820E5958;
    if (flags & 1) {
        int* a = (int*)g_82D1AEE8;
        ((void (*)(void*, void*, int, int))VSLOT(a, 0x14))(a, p, *(unsigned short*)(p + 1), 0x15);
    }
    return p;
}
