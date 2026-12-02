// Hand-decompiled small functions, batch 19 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1)(void*, void*);
typedef char (*VFnC)(void*);
typedef int (*VFnI)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern char Fn_822F88D0();
extern void Fn_822F8ED0(int a);
void CallIfNot88D0(int a) // retail 822F9408
{
    char c = Fn_822F88D0();
    if (c == 0) {
        Fn_822F8ED0(a);
    }
}

extern void Fn_8219F950();
extern void Fn_8219F8D8();
void MaybeTransition(int p, int a, int b, int c) // retail 8219FCE8
{
    if (a == 1 && b == 3 && (c == 4 || c == 3) &&
        (*(int*)(p + 0x1c8) == 2 || *(int*)(p + 0x1c8) == 3)) {
        Fn_8219F950();
        Fn_8219F8D8();
    }
}

extern unsigned Fn_824B72A0(int b, int a);
int FindAndOffset3630(int a, int b) // retail 82480C28
{
    if (b != 0) {
        unsigned r = Fn_824B72A0(b, a);
        if (r != 0) {
            return r + 0x3630;
        }
    }
    return 0;
}

extern char* Get_821FA3D8();
bool GetFlag6BE() // retail 82674D18
{
    char* q = Get_821FA3D8();
    return *(char*)(q + 0x6be) != 0;
}

extern int g_82DE23D4;
extern void Fn_822213D0(int a);
void ResetHandle04(int* p) // retail 822216D0
{
    if (p[1] != -1) {
        Fn_822213D0(g_82DE23D4);
    }
    p[1] = -1;
}

extern char g_82E4C6C0[];
extern int g_82E4C78C;
extern void Fn_82258B50(void* p);
void ShutdownStaticE4C6C0() // retail 82B56470
{
    char s[64];
    Fn_82258B50(g_82E4C6C0);
    if (g_82E4C78C != 0) {
        ScopeInit_82380BC0(s, (void*)g_82E4C78C, 1);
        ScopeDone_82380C78(s);
        g_82E4C78C = 0;
    }
}

extern void Fn_8215FD00(char* p, int a);
void SetTargetAndNotify(char* p, char* q) // retail 8215FDE8
{
    *(char**)(p + 0x84) = q;
    Fn_8215FD00(p, *(int*)(q + 4));
    void* o = *(void**)(p + 0x80);
    ((VFn1)VSLOT(o, 8))(o, q);
}

extern void Fn_82394808(int a, int b, int c);
void CallVirt150Then4808(int* p, int a) // retail 82397B38
{
    int r = ((VFnI)VSLOT(p, 0x150))(p);
    Fn_82394808(p[0x26], r, a);
}

extern int g_82E523F0;
typedef void (*VFn1I)(void*, int);
void CallVirt4OnSub34(int* p) // retail 82369138
{
    if (p[0x28] != 0) {
        int* q = (int*)(p[0x28] + 0x34);
        ((VFn1I)VSLOT(q, 4))(q, g_82E523F0);
    }
    ((VFn0)VSLOT(p, 0x4cc))(p);
}

extern void Fn_829107E0();
extern void Fn_829109E0(int a, int b);
void DispatchOnFlags458(int a, int p) // retail 82911498
{
    if ((*(unsigned*)(*(int*)(p + 0xc) + 0x458) & 0x40) != 0) {
        Fn_829107E0();
    }
    if ((*(unsigned*)(*(int*)(p + 0xc) + 0x458) & 0x80) != 0) {
        Fn_829109E0(a, p);
    }
}

void ReleaseAtNeg0C(char* p) // retail 826340F0
{
    char s[64];
    if (*(int*)(p - 0xc) != 0) {
        ScopeInit_82380BC0(s, *(void**)(p - 0xc), 0);
        ScopeDone_82380C78(s);
    }
    *(int*)(p - 0xc) = 0;
    *(int*)(p - 8) = 0;
    *(int*)(p - 4) = 0;
}

extern void Fn_8282CA30(unsigned* a, unsigned* b);
void InitListHead(unsigned* p) // retail 8282CAA8
{
    p[1] = (unsigned)p | 1;
    *p = (unsigned)(p + 1) | 1;
    Fn_8282CA30(p + 0xb7, p);
    Fn_8282CA30(p + 0xdf, p);
    p[9] = 0;
    p[0xb1] = 0xffffffff;
}

extern void Fn_82987E48(unsigned* p);
unsigned* CtorInitFloat4F800000(unsigned* p) // retail 8247F628
{
    p[0] = 0x4f800000;
    p[1] = 0x4f800000;
    p[2] = 0x4f800000;
    p[3] = 0x4f800000;
    Fn_82987E48(p + 4);
    *(char*)((int)p + 0xd9) = 0;
    *(char*)((int)p + 0xda) = 0;
    *(char*)((int)p + 0xdb) = 0;
    *(char*)(p + 0x37) = 0;
    *(char*)(p + 0x36) = 0;
    return p;
}

extern void Fn_829D9E18(char* p, int a);
void CallIfVirt0True(char* p, int a) // retail 8234D4B8
{
    void* o = *(void**)(p + 0x40);
    char c = ((VFnC)VSLOT(o, 0))(o);
    if (c != 0) {
        Fn_829D9E18(p, a);
    }
}

extern void Fn_821326B0(int* p);
void CallVirt68A4Then(int* p, int a) // retail 82396B40
{
    ((VFn0)VSLOT(p, 0x68))(p);
    ((VFn1I)VSLOT(p, 0xa4))(p, a);
    Fn_821326B0(p);
}

extern int Fn_82915600();
extern int Fn_82791390(int a);
int ChainedCheckB(int a) // retail 829156F8
{
    int r = Fn_82915600();
    if (r >= 0 && (r = Fn_82791390(a), r >= 0)) {
        r = 0;
    }
    return r;
}

extern int Fn_823508F8();
extern void Fn_826282F8(int a, int b);
int NotifyIfMatch90(int p, int a) // retail 82637480
{
    if (*(int*)(p + 0x90) == a) {
        int r = Fn_823508F8();
        Fn_826282F8(r, 1);
        return 1;
    }
    return 0;
}
