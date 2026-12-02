// Hand-decompiled small functions, batch 22 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn2)(void*, int, int);
typedef unsigned (*VFnU)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Free_82381960_1(void* p);

extern void Fn_8240A788();
int SetFloat4AfterInit(float f, int* p) // retail 8240AA78
{
    Fn_8240A788();
    ((float*)p)[1] = f;
    return 0;
}

extern void Fn_82524028();
void AdvanceCounter900(char* p) // retail 8252E430
{
    *(short*)(p + 0x4a) = *(short*)(p + 0x4a) + 1;
    *(double*)(p + 0x38) = (double)*(int*)(p + 0x900) + *(double*)(p + 0x38);
    Fn_82524028();
}

int CallCallback8(unsigned* p) // retail 828BB0F8
{
    ((void (*)(unsigned))p[2])(p[0]);
    return 0;
}

extern unsigned* Fn_82AEFEF0(int a, int b);
extern void Fn_82181848(unsigned a, int b);
void CallWithLookup8(int p, int a) // retail 8217E450
{
    unsigned* r = Fn_82AEFEF0(a, 1);
    Fn_82181848(*r, *(int*)(p + 8));
}

extern void Fn_82953638();
void CallInitThenVirt18(int a, int b, int c) // retail 82953880
{
    Fn_82953638();
    // retail passes a (this) in r3 across the call
    ((VFn2)VSLOT(*(int**)(a + 8), 0x18))(*(int**)(a + 8), b, c);
}

extern float Fn_82AB60E0(double d);
float g_8306F324;
void InitConstFloat8306F324() // retail 82B1F118
{
    g_8306F324 = (float)Fn_82AB60E0(0.1740000066347420);
}

extern int Fn_827437C0(int a, int b, void* out);
extern void Fn_826E0740(void* p);
int TryTempFF() // retail 8269B130
{
    char buf[16];
    if (Fn_827437C0(0xff, 0xff, buf) == 0) {
        Fn_826E0740(buf);
    }
    return 0;
}

extern int Fn_82ABB720(unsigned a, int b, int c, int d, int e, int f);
int CallABB720(int a, int b, int c, int d, int e) // retail 82ABB888
{
    int r = Fn_82ABB720(0x82acb7b0, a, b, c, d, e);
    if (r < 0) {
        return -1;
    }
    return r;
}

extern void* Fn_82185520(int n);
extern int Fn_82A1F6B8(void* p, int a);
int NewObj2C(int a) // retail 82A1F9F8
{
    void* p = Fn_82185520(0x2c);
    if (p == 0) {
        return 0;
    }
    return Fn_82A1F6B8(p, a);
}

extern int Fn_82A1FD10(void* p, int a);
int NewObj20(int a) // retail 82A20120
{
    void* p = Fn_82185520(0x20);
    if (p == 0) {
        return 0;
    }
    return Fn_82A1FD10(p, a);
}

extern void Fn_82978AB8();
extern void* VT_82047948[];
void DtorVT7948(unsigned* p) // retail 82959BE8
{
    if (p != 0) {
        Fn_82978AB8();
        *p = (unsigned)VT_82047948;
    }
}

extern void Fn_82958850(unsigned* p, int a);
extern void* VT_82047A84[];
void DtorVT7A84(unsigned* p) // retail 8295B690
{
    if (p != 0) {
        Fn_82958850(p, 1);
        *p = (unsigned)VT_82047A84;
    }
}

float Virt438Table(int* p) // retail 822A5F80
{
    int i = ((int (*)(void*))VSLOT(p, 0x438))(p);
    return ((float*)0x82D7AEC0)[i];
}

int ReleaseVirt14OrErr(int* p) // retail 8270AF08
{
    if (p == 0) {
        return 0x80070057;
    }
    ((VFn0)VSLOT(p, 0x14))(p);
    return 0;
}

extern void Fn_82504188(void* p);
void CallWithStackBuf32(int a, int b) // retail 824F2DF0
{
    char buf[32];
    Fn_82504188(buf);
}

extern int Fn_82460250();
void CallVirt58OnChild() // retail 826175F0
{
    int r = Fn_82460250();
    if (*(int*)(r + 0xc) != 0) {
        r = Fn_82460250();
        ((VFn0)VSLOT(*(int*)(r + 0xc), 0x58))(*(void**)(r + 0xc));
    }
}

extern void Fn_82190688();
extern void Fn_82157C08(int a);
void SetFlag9AAndNotify(int p) // retail 82189C28
{
    Fn_82190688();
    *(char*)(p + 0x9a) = 1;
    if (*(char*)(p + 0xe0) != 0) {
        Fn_82157C08(*(int*)(*(int*)(p + 0x58) + 0xc0));
    }
}

extern void Fn_826E5BA8(int a);
void CallVirt10ThenFree(int a, int* p) // retail 8269B1C0
{
    ((VFn0)VSLOT(p, 0x10))(p);
    Fn_826E5BA8(a);
}

extern void Fn_82832CE8(unsigned a, unsigned b, unsigned c, unsigned d, int e);
int AssertIfNull19C(unsigned a) // retail 828BBC60
{
    if (a == 0) {
        Fn_82832CE8(a, 0x82028e84, 0x8202dbf0, 0x8202e388, 0x19c);
    }
    return 0;
}

extern void Fn_82435770(void* a, long long b);
void* CopyAdjust8(void* a, int b) // retail 82434BC0
{
    Fn_82435770(a, *(long long*)(b - 8));
    return a;
}

extern void Fn_82953148(int a, float* b, int c, int d);
void SendFloat(float f, int a) // retail 82953470
{
    float v = f;
    Fn_82953148(a, &v, 4, 1);
}

extern void Fn_82763FC0();
void* DtorFn3FC0(void* p, unsigned flags) // retail 82764050
{
    Fn_82763FC0();
    if (flags & 1) {
        Free_82381960_1(p);
    }
    return p;
}

extern void Fn_827A3860();
void* DtorFn3860(void* p, unsigned flags) // retail 827A39E0
{
    Fn_827A3860();
    if (flags & 1) {
        Free_82381960_1(p);
    }
    return p;
}

extern void Fn_826D3A68();
int ScopedFn3A68(void* a) // retail 826DC038
{
    char buf[64];
    if (a != 0) {
        Fn_826D3A68();
        ScopeInit_82380BC0(buf, a, 0);
        ScopeDone_82380C78(buf);
    }
    return 0;
}

extern int Fn_823960F0();
void Copy2Bytes(int a, int p) // retail 82533510
{
    int r = Fn_823960F0();
    *(char*)(r + 0x1a4) = *(char*)(p + 0xd0);
    *(char*)(r + 0x1a5) = *(char*)(p + 0xd2);
}
