// Hand-decompiled small functions, batch 26 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn2)(void*, int, int);
typedef void (*VFn1I)(void*, int);
typedef int (*VFnI)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* Fn_82185520(int n);
extern void Free_82381960_1(void* p);
extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern int Fn_8213A2F8(int p, int n);
int InitSentinelNode(int p) // retail 82139D20
{
    int n = Fn_8213A2F8(p, 1);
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

extern void Fn_8294EB50(int* p, int n);
void AppendChild(int p, int c) // retail 8299E380
{
    if (*(unsigned*)(p + 0x60) == (*(unsigned*)(p + 100) & 0x3fffffff)) {
        Fn_8294EB50((int*)(p + 0x5c), 4);
    }
    *(int*)(*(int*)(p + 0x60) * 4 + *(int*)(p + 0x5c)) = c;
    *(int*)(p + 0x60) = *(int*)(p + 0x60) + 1;
    *(int*)(c + 0xc) = p;
}

extern void Fn_82A76B30();
int DtorFn76B30Free(unsigned a) // retail 82A72EE8
{
    if (a != 0) {
        Fn_82A76B30();
        Free_82381960_1((void*)a);
    }
    return 0;
}

extern int* g_82DE42B4;
extern void Fn_825B03C0(int* p);
void ShutdownGlobal82DE42B4() // retail 825BDA28
{
    if (g_82DE42B4 != 0) {
        ((VFn0)VSLOT(g_82DE42B4, 0x24))(g_82DE42B4);
        Fn_825B03C0(g_82DE42B4);
    }
}

void CallVirt0ThenVirt8(int* p) // retail 8249F660
{
    ((VFn2)VSLOT(p, 0))(p, *(int*)(p[1] + 0xec), 0);
    ((VFn0)VSLOT(p, 8))(p);
}

extern unsigned long long Fn_82B67484();
int StoreResult64(unsigned long long* p) // retail 827438C0
{
    *p = Fn_82B67484();
    return 1;
}

extern void Fn_823BEDD0(unsigned* p, unsigned a, int n);
unsigned PopBackOrErase(unsigned* p, unsigned a) // retail 823BE978
{
    if (a == *p) {
        *p = *p - 4;
    } else {
        Fn_823BEDD0(p, a, 1);
    }
    return a;
}

extern int Fn_829147A0(int a, int b);
extern int Fn_82914A58(int a, int b);
int TwoStageInit(int a, int b) // retail 829155A0
{
    int r = Fn_829147A0(a, b + 8);
    if (r >= 0) {
        r = Fn_82914A58(a, b);
        if (r >= 0) {
            r = 0;
        }
    }
    return r;
}

extern void* Fn_82A45758_dummy;
extern void Fn_82A45758(void* p, int a, int b, int c);
extern void* VT_82055384[];
unsigned* NewObjCC_A45758(int a, int b, int c) // retail 82A46960
{
    unsigned* p = (unsigned*)Fn_82185520(0xcc);
    if (p == 0) {
        return 0;
    }
    Fn_82A45758(p, a, b, c);
    *p = (unsigned)VT_82055384;
    return p;
}

extern int Fn_8217AA80(int a, int b);
bool CheckAt0BA0(int a, int b) // retail 8214BD00
{
    int r = b + 0x20;
    if (b == 0) {
        r = 0;
    }
    return Fn_8217AA80(a + 0xba0, r) != 0;
}

extern char Fn_822DA230(int a);
extern int Fn_822DF1F8(int a, int b);
int CheckThenFwd(int p, int b) // retail 823036B0
{
    if (Fn_822DA230(*(int*)(p + 0x10)) == 0) {
        return 0;
    }
    return Fn_822DF1F8(p, b);
}

extern void Fn_82313608(int p, int a);
extern void Fn_822DF0F8(int p);
struct Flag30Obj26 { char pad[0x20]; unsigned top : 1; unsigned f30 : 1; unsigned rest : 30; };
void MaybeSetFlag5A(int p) // retail 82312ED0
{
    bool b = ((Flag30Obj26*)p)->f30;
    if (b && *(char*)(p + 0x59) != 0) {
        *(char*)(p + 0x5a) = 1;
        Fn_82313608(p, 0);
    }
    Fn_822DF0F8(p);
}

void CallVirt0OnEach(int* p) // retail 8267F1C8
{
    int* end = (int*)*p;
    for (p = p + 4; p != end; p = p + 2) {
        ((VFn1I)VSLOT(p, 0))(p, 0);
    }
}

extern int Fn_821887E0();
void DeleteIfSet(int* p) // retail 82AB47E8
{
    if (*p != 0) {
        unsigned* o = (unsigned*)Fn_821887E0();
        if (o != 0) {
            ((VFn1I)VSLOT(o, 0))(o, 1);
        }
    }
}

extern void Fn_828A2C20(int a, int b, unsigned c);
void LoopCall2C20(int a, unsigned n, int c) // retail 828A2CC0
{
    unsigned i = 0;
    if (n != 0) {
        do {
            Fn_828A2C20(a, c, i);
            i = i + 1;
        } while (i < n);
    }
}

extern void Fn_82ABDE40(void* p, int v, int n);
void* CallAllocThenZero(int p, int n) // retail 828BA9D8
{
    void* r = ((void* (*)(int))*(void**)(p + 0xb8))(*(int*)(p + 0xb4));
    if (r != 0) {
        Fn_82ABDE40(r, 0, n);
    }
    return r;
}
