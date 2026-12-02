// Hand-decompiled small functions, batch 20 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef int (*VFnI)(void*);
typedef char (*VFnC)(void*);
typedef unsigned (*VFnU)(void*);
typedef void* (*VFnP)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void Free_82381960(void* p, unsigned tag);

extern void Free_82381960_1(void* p);
void FreeAndClear3(int* p) // retail 82A718A0
{
    if (*p != 0) {
        Free_82381960_1((void*)*p);
        *p = 0;
    }
    p[1] = 0;
    p[2] = 0;
}

extern int g_831A4680;
extern unsigned g_8319328C;
extern void Fn_827101E0(char* a, void* b);
unsigned* InitWithGlobal831A4680(unsigned* p, char* q) // retail 825AB638
{
    Fn_827101E0(q + 0x18, &g_831A4680);
    *p = g_8319328C;
    return p;
}

extern void Fn_827CB940(unsigned* p);
unsigned* DtorBody7CB940(unsigned* p, unsigned flags) // retail 827D0468
{
    Fn_827CB940(p);
    if (flags & 1) {
        Free_82381960(p, 0x24810000);
    }
    return p;
}

extern void Fn_82761918(unsigned* p);
unsigned* DtorBody761918(unsigned* p, unsigned flags) // retail 827623E8
{
    Fn_82761918(p);
    if (flags & 1) {
        Free_82381960(p, 0x24810000);
    }
    return p;
}

void ClearIfVirt8(int* p, int a, int q) // retail 82225350
{
    char c;
    if (*(int*)(q + 4) == 0x1b && (c = ((VFnC)VSLOT(p, 8))(p), c != 0)) {
        *(int*)(q + 4) = -1;
    }
}

extern char S_82697D80[];
extern void Fn_82699720(unsigned a, char* b, void* c);
void NotifyAndClear8(char* p) // retail 82695200
{
    if (*(char*)(p + 8) != 0) {
        Fn_82699720(*(unsigned*)(p + 4) + 0x5c, p, S_82697D80);
        *(char*)(p + 8) = 0;
    }
}

extern void Fn_823993C8(int a, int* p);
int CallVirt68ThenFn(int a, int* p) // retail 82614A08
{
    ((VFn0)VSLOT(p, 0x68))(p);
    Fn_823993C8(a, p);
    return a;
}

extern int g_82DE267C;
extern char S_82C3E470[];
extern int Fn_823925C0(int a, int b, void* c);
void AppendEntry18D4(char* p, int a) // retail 823CA9B8
{
    int v = Fn_823925C0(g_82DE267C, a, S_82C3E470);
    *(int*)((unsigned)*(unsigned char*)(p + 0x18d4) * 0x68 + (int)p + 0x1254) = v;
    *(char*)(p + 0x18d4) = *(char*)(p + 0x18d4) + 1;
}

extern void (*g_82D301C8)();
extern void Fn_82AC49F0(int a);
extern void Fn_82AB8180(int a, int b);
extern void Fn_82AB80D0();
void CrtAbortLike() // retail 82AB6388
{
    if (g_82D301C8 != 0) {
        g_82D301C8();
    }
    Fn_82AC49F0(0x19);
    Fn_82AB8180(0, 1);
    Fn_82AB80D0();
}

void CallVirt7CThen80(int* p) // retail 8230CE60
{
    ((VFn0)VSLOT(p, 0x7c))(p);
    ((VFn0)VSLOT(p, 0x80))(p);
}

int ReleaseRef04Virt0C(int* p) // retail 82A529B8
{
    int n = p[1] - 1;
    p[1] = n;
    if (n == 0) {
        ((VFn0)VSLOT(p, 0xc))(p);
        return 0;
    }
    return n;
}

extern int Fn_823508F8();
extern void Fn_826282F8(int a, int b);
int NotifyIfAbove3(char* p) // retail 826374D0
{
    if (*(float*)(*(int*)(p + 0x90) + 0x114) < 3.0f) {
        return 0;
    }
    int r = Fn_823508F8();
    Fn_826282F8(r, 1);
    return 1;
}

int DeleteSubobject8(int p) // retail 8260B7E8
{
    if (p != 0) {
        void* o = (void*)(p + 8);
        ((VFn1I)VSLOT(o, 0))(o, 1);
    }
    return 0;
}

extern void (*g_82D99100)();
int CallHookIfSet() // retail 8254B120
{
    if (g_82D99100 == 0) {
        return 0;
    }
    g_82D99100();
    return 1;
}

extern char S_82028E84[], S_8202C22C[], S_8202C030[];
extern void Fn_82832CE8(int a, void* b, void* c, void* d, int line);
int GetField14Checked(int p) // retail 82837338
{
    if (p == 0) {
        Fn_82832CE8(0, S_82028E84, S_8202C22C, S_8202C030, 0x91e);
    }
    return *(int*)(p + 0x14);
}

extern int Fn_8284CF58(int a);
extern int Fn_8284CFF0(int p, int a);
int LookupSlot26C(int p, int a) // retail 8284D8C8
{
    int u = Fn_8284CF58(a);
    int i = Fn_8284CFF0(p, u);
    return *(int*)(*(int*)(p + 0x26c) + i * 4);
}

extern void Fn_82518F10(int* p, int a);
void InitAndCallVirt46C(int a, unsigned p) // retail 82527840
{
    int* q = p != 0 ? (int*)(p - 0x840) : 0;
    Fn_82518F10(q, 2);
    ((VFn0)VSLOT(q, 0x46c))(q);
}

extern void* VT_82038CE0[];
extern unsigned* Fn_82919030(int a, int b, int c);
void MakeObject829195F8(int a, int b) // retail 829195F8
{
    unsigned* q = Fn_82919030(a, 0x7a, b);
    q[4] = 1;
    *q = (unsigned)VT_82038CE0;
    q[5] = 0;
    q[0x39] = q[0x39] | 0x40;
}

extern void Fn_822DEFD0();
void IncCounterAddByte50(int p) // retail 822ECA88
{
    unsigned char b = *(unsigned char*)(p + 0x50);
    int q = *(int*)(*(int*)(p + 0x10) + 0x104);
    *(short*)(q + 0x8a) = *(short*)(q + 0x8a) + 1;
    *(double*)(q + 0x78) = (double)b + *(double*)(q + 0x78);
    Fn_822DEFD0();
}

extern void Fn_82363730();
void CallVirt0And8OnSub5B0(char* p) // retail 8235F0E0
{
    Fn_82363730();
    int* q = (int*)(p + 0x5b0);
    ((VFn0)VSLOT(q, 0))(q);
    ((VFn0)VSLOT(q, 8))(q);
}

extern void Fn_8294E030(unsigned a, int b, unsigned n);
void ClearBuffer8294E030B(unsigned* p) // retail 8294F680
{
    Fn_8294E030(*p, 0, ((p[2] + 1) & 0xfffffff) << 4);
    p[1] = 0;
}

extern int Fn_826E5F00(int a, int b);
extern void Fn_826E5C68(int a, int* b, int c);
void StoreWithLookup(int a, int* b, int c) // retail 826E5EC0
{
    int r = Fn_826E5F00(a, 0x27);
    Fn_826E5C68(r, b, 4);
    *b = c;
}

unsigned CallSub34Deref(char* p) // retail 8213ACF0
{
    void* o = p + 0x34;
    unsigned* r = (unsigned*)((VFnP)VSLOT(o, 0))(o);
    return *r;
}

float GetFloatByVirt14(char* p) // retail 82480CA0
{
    char* o = p - 0x3630;
    unsigned u = ((VFnU)VSLOT(o, 0x14))(o);
    return *(float*)(((u & 0xff) + (u & 0xff) * 8) * 4 + *(int*)(p - 0x361c) + 0xac);
}

unsigned* CtorFill4F800000AndMemset(unsigned* p) // retail 8213E250
{
    p[0] = 0x4f800000;
    p[1] = 0x4f800000;
    p[2] = 0x4f800000;
    p[3] = 0x4f800000;
    Fn_8294E030((unsigned)p, 0xff, 0x10);
    return p;
}

int CallFnTable40(int p, int off, int a) // retail 8270CF00
{
    int o = *(int*)(p + 0xc);
    (*(void (**)(int, int))(o + off + 0x40))(o, a);
    return 0;
}

extern int Fn_82B67784(int a, int b, unsigned* out);
extern void Fn_82746010();
unsigned FetchOrZero(int a, int b) // retail 827466C8
{
    unsigned v;
    int r = Fn_82B67784(a, b, &v);
    if (r < 0) {
        Fn_82746010();
        v = 0;
    }
    return v;
}

extern float Fn_82ABD4F0(int a, double* out);
float SplitDouble(int a, float* out) // retail 8259E828
{
    double d;
    float r = Fn_82ABD4F0(a, &d);
    *out = (float)d;
    return r;
}

extern int Alloc_826E8E28(int n);
extern void Memset_82ABDE40(int p, int v, int n);
int CallocLike(int a, int n, int m) // retail 82A85BD8
{
    int r = Alloc_826E8E28(n * m);
    if (r != 0) {
        Memset_82ABDE40(r, 0, n * m);
    }
    return r;
}

extern unsigned* Fn_82AEFEF0(int a, int b);
extern void Fn_821F4C68(unsigned a, int b);
void Call1F4C68(char* p, int a) // retail 821F4B18
{
    unsigned* q = Fn_82AEFEF0(a, 1);
    Fn_821F4C68(*q, *(int*)(p + 8));
}

void CallVirt0OnTwo(char* p) // retail 8290B330
{
    unsigned* q = (unsigned*)(p + 8);
    int i = 2;
    do {
        void* o = (void*)*q;
        ((VFn0)VSLOT(o, 0))(o);
        i = i - 1;
        q = q + 1;
    } while (i != 0);
}

extern int Fn_82A70E68();
int IsSpecialChar(short c) // retail 82A70EB8
{
    int r = Fn_82A70E68();
    if (r != 0 || c == 0x3a || c == 0x2d) {
        r = 1;
    }
    return r;
}

extern char* Fn_82517FF0();
void SetFour7C(float v) // retail 8252E718
{
    char* q = Fn_82517FF0();
    int r = *(int*)(q + 0x944);
    if (r != 0) {
        *(float*)(r + 0x7c) = v;
        *(float*)(r + 0x80) = v;
        *(float*)(r + 0x84) = v;
        *(float*)(r + 0x88) = v;
    }
}

extern void Fn_82186A18(float a);
int DegToRadThenCall(float deg, int a) // retail 821414C0
{
    Fn_82186A18(deg * 0.017453f);
    return a;
}

extern void Fn_821C8A50();
extern void Fn_82187248(float a, int b);
void Call8A50ThenFloat(char* p, int a) // retail 821C85B8
{
    Fn_821C8A50();
    Fn_82187248(*(float*)(p + 8), a);
}

extern float Fn_82AB5CF8(float a);
int Log2Of64(char* p, float* o) // retail 82A4A590
{
    float r = Fn_82AB5CF8(*(float*)(p + 100));
    *o = r * 1.442695f;
    return 0;
}
