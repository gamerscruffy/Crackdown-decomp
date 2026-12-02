// Hand-decompiled small functions, batch 24 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef char (*VFnC)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* Fn_82185520(int n);
extern void Free_82381960_1(void* p);

extern int Fn_82A24AB0(void* p);
int NewObj64_A24AB0() // retail 82A25388
{
    void* p = Fn_82185520(100);
    if (p == 0) {
        return 0;
    }
    return Fn_82A24AB0(p);
}

extern int Fn_82A17568(void* p);
int NewObjCC_A17568() // retail 82A17D50
{
    void* p = Fn_82185520(0xcc);
    if (p == 0) {
        return 0;
    }
    return Fn_82A17568(p);
}

extern int Fn_82A10698(void* p);
int NewObj10_A10698() // retail 82A10788
{
    void* p = Fn_82185520(0x10);
    if (p == 0) {
        return 0;
    }
    return Fn_82A10698(p);
}

extern unsigned Fn_8241C460(int p);
unsigned CallC460Or1(int p) // retail 8241DF10
{
    return Fn_8241C460(p - 0x18) | 1;
}

extern void Fn_8245B9B8();
int* CopyRefCounted(int* dst, int* src) // retail 82459B70
{
    Fn_8245B9B8();
    int r = src[1];
    if (r == 0) {
        dst[1] = 0;
    } else {
        dst[1] = r;
        *(int*)(r + 4) = *(int*)(r + 4) + 1;
    }
    return dst;
}

extern void Fn_82717D80();
extern void Fn_82717E48(int p, unsigned a);
extern void Fn_827180F0(int p, unsigned a);
void ConditionalApply8(int p) // retail 82717DE8
{
    Fn_82717D80();
    if (((*(unsigned*)(p + 8) >> 7) & 1) != 0) {
        if ((*(unsigned*)(p + 8) & 0x10) == 0) {
            Fn_82717E48(p, 0x820ed3c0);
        } else {
            Fn_827180F0(p, 0x820ed3b8);
        }
    }
}

extern int Fn_82AA5120(int p, int a);
int ResetState10(int p) // retail 82AA1348
{
    if (*(int*)(p + 0x2c) != 0) {
        Fn_82AA5120(*(int*)(p + 0x2c), 0);
    }
    *(int*)(p + 0x10) = 2;
    return 0;
}

extern int Fn_823ECE08();
extern int* Fn_823EE000();
void ResetFlagThenState3(int p) // retail 8258C558
{
    Fn_823ECE08();
    int* q = Fn_823EE000();
    int r = ((int (*)(void*))VSLOT(q, 0x2c))(q);
    *(char*)(r + 4) = 0;
    *(int*)(p + 0xc) = 3;
}

int VirtTrueAndFlag7C0(int* p) // retail 82579FC8
{
    char c = ((VFnC)VSLOT(p, 8))(p);
    if (c == 0 || *(char*)(p + 0x1f0) == 0) {
        return 0;
    }
    return 1;
}

extern void Fn_822DEFD0();
void AddByteToCounter78(int p) // retail 82315170
{
    unsigned char b = *(unsigned char*)(p + 0x24);
    int r = *(int*)(*(int*)(p + 0x10) + 0x104);
    *(short*)(r + 0x8a) = *(short*)(r + 0x8a) + 1;
    *(double*)(r + 0x78) = (double)b + *(double*)(r + 0x78);
    Fn_822DEFD0();
}

extern void Fn_826ACC90();
int CopyField10AndNotify(int p, int* out) // retail 82706A38
{
    *out = *(int*)(p + 0x10);
    if (*(int*)(p + 0x10) != 0) {
        Fn_826ACC90();
    }
    return 0;
}

extern void Fn_823995C0();
extern int g_82C626C0;
void* ResetFields2C4(void* a, int p) // retail 82481A38
{
    *(int*)(p + 0x2c4) = 0;
    *(int*)(p + 0x1a4) = g_82C626C0;
    int v = g_82C626C0;
    *(char*)(p + 0x2c2) = 0;
    *(int*)(p + 0x1a8) = v;
    *(int*)(p + 0x180) = 0;
    Fn_823995C0();
    return a;
}

extern void Fn_82521CE0(int p);
void CallAdjustedAndVirt(int a, int p) // retail 825293A8
{
    int q = p - 0x840;
    if (p == 0) {
        q = 0;
    }
    Fn_82521CE0(q);
    q = p - 0x840;
    if (p == 0) {
        q = 0;
    }
    ((VFn0)**(void***)(q + 0x8f0))(0);
}

extern void Fn_82AD1BB8(int a, int b, int c);
void ForwardAdjusted58(int a, int p, int c, int d) // retail 82AD59A0
{
    Fn_82AD1BB8(a, d, *(int*)(p - 0x58));
}

extern void Fn_82A8B9B0(int a, int b);
extern void Fn_82A8A630(int a);
extern void Fn_82A8D0E0(int a);
void FreeComposite(int p) // retail 82A88BA8
{
    if (p != 0) {
        Fn_82A8B9B0(*(int*)(p + 0x20), *(int*)(p + 0x2c));
        Fn_82A8A630(*(int*)(p + 0x2c));
        Fn_82A8D0E0(*(int*)(p + 0x10));
        Free_82381960_1((void*)p);
    }
}

extern void Fn_8270AF50();
extern void Fn_82A74388(unsigned* p);
extern void* VT_820586D0[];
void DtorVT86D0(unsigned* p) // retail 82A74400
{
    *p = (unsigned)VT_820586D0;
    if (p[0x19] != 0) {
        Fn_8270AF50();
    }
    Fn_82A74388(p);
}

extern int Fn_827A3B00();
extern void Fn_827A3A30(int a, unsigned b, int c, int d);
void CheckThenFwd13EA4(int a, int b, int c) // retail 827A88D0
{
    int r = Fn_827A3B00();
    if (r >= 0) {
        Fn_827A3A30(a, 0x82013ea4, b, c);
    }
}

extern void Fn_82399FC8();
extern void* VT_8207C058[];
extern void* VT_820BF55C[];
unsigned* InitVT7C058(unsigned* p) // retail 82159BF8
{
    Fn_82399FC8();
    p[0x20] = 0x40000000;
    *p = (unsigned)VT_8207C058;
    p[6] = (unsigned)VT_820BF55C;
    p[0x1c] = 0;
    return p;
}

extern int Fn_8269BDD8(void* a, void* b, int c, int d);
extern int Fn_826D9790(int a, void* b);
unsigned QueryFn9790(int a) // retail 8269BD80
{
    char b30[32];
    char b40[8];
    Fn_8269BDD8(b30, b40, 0, 0);
    int r = Fn_826D9790(a, b30);
    unsigned v = *(unsigned*)(b40 + 4);
    if (r < 0) {
        v = 0;
    }
    return v;
}
