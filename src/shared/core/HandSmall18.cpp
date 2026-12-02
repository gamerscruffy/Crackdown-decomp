// Hand-decompiled small functions, batch 18 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef int (*VFnI)(void*);
typedef char (*VFnC)(void*);
typedef void (*VFn4)(void*, void*, int, int);
typedef void (*VFn3)(void*, void*, int, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Free_82381960(void* p, unsigned tag);

extern void Fn_826DD628(int p, int a);
int FreeIfNonNull(int p) // retail 826DBF40
{
    if (p != 0) {
        Fn_826DD628(p, 1);
    }
    return 0;
}

extern void Fn_825188E0();
void Call188E0ThenVirt4B0(int* p) // retail 82526EF8
{
    Fn_825188E0();
    ((VFn0)VSLOT(p, 0x4b0))(p);
}

extern void Fn_82A01648(double d);
extern void Fn_82A012F0();
int SignedDelta(double a, char* p) // retail 82A01770
{
    double d = (float)(a - (double)*(float*)(p + 0x20));
    if (d < 0.0) {
        Fn_82A01648(-d);
        return 1;
    }
    Fn_82A012F0();
    return 1;
}

extern float g_82BA9090;
extern float Fn_82AB60E0(float a);
void SetAngleFactor410(double deg, int p) // retail 82169168
{
    float r;
    if (180.0 <= deg) {
        r = g_82BA9090;
    } else {
        r = Fn_82AB60E0((float)(deg * 0.01745329238474369));
    }
    *(float*)(p + 0x410) = r;
}

extern void Fn_8247D8E0();
extern void Fn_82392140(char* p);
void CallIf1C0Set(char* p) // retail 8247D250
{
    Fn_8247D8E0();
    if (*(char*)(p + 0x1c0) != 0) {
        Fn_82392140(p);
    }
}

extern void Fn_821EA918(int a, int b);
void ConditionalNotify04(int p, char c) // retail 82175058
{
    if (c != 0) {
        Fn_821EA918(*(int*)(p + 4), p);
    }
    *(int*)(p + 4) = 0;
}

extern int Fn_82744570();
int FetchUnless3E5(char* p, int* out) // retail 8242A8B0
{
    if (*(int*)(p + 0x4c) == 0x3e5) {
        return 0;
    }
    *out = Fn_82744570();
    return 1;
}

extern void Fn_825B90F8(int a, int b);
void ReleaseTwoAt6D4(char* p) // retail 82519020
{
    int* q = (int*)(p + 0x6d4);
    int i = 2;
    do {
        if (*q != 0) {
            Fn_825B90F8(*q, 0);
        }
        i = i - 1;
        q = q + 1;
    } while (i != 0);
}

extern char* Get_821FA3D8();
extern int Fn_8265B540(int a);
int CallIf6BFSet(int a) // retail 8265B370
{
    char* q = Get_821FA3D8();
    if (*(char*)(q + 0x6bf) == 0) {
        return 0;
    }
    return Fn_8265B540(a);
}

extern int g_82D07E74;
extern char g_82B65E60[];
extern void Fn_8292FB60();
extern void AtExit_82AB55D8(void* p);
void StaticInitOnce7E74() // retail 82B47B38
{
    bool b = g_82D07E74 == 0;
    g_82D07E74 = g_82D07E74 + 1;
    if (b) {
        Fn_8292FB60();
    }
    AtExit_82AB55D8(g_82B65E60);
}

extern int Fn_826E04C8(int a);
int AnyOfThree(char* p) // retail 826438C0
{
    if (Fn_826E04C8(*(int*)(*(int*)(p + 0xe8) + 4)) == 0 &&
        Fn_826E04C8(*(int*)(*(int*)(p + 0xec) + 4)) == 0 &&
        Fn_826E04C8(*(int*)(*(int*)(p + 0xf0) + 4)) == 0) {
        return 0;
    }
    return 1;
}

extern int Fn_82793CB8(int a, int b);
bool EqualsByKey(int a, int b) // retail 82793E48
{
    bool r;
    if (b == 0 || *(int*)(b + 4) != *(int*)(a + 4)) {
        r = false;
    } else {
        r = Fn_82793CB8(a + 0x10, b + 0x10) != 0;
    }
    return r;
}

extern void* VT_820E5958[];
extern void** gObj_82D1AEE8;
unsigned* DtorVT5958E(unsigned* p, unsigned flags) // retail 8213E408
{
    *p = (unsigned)VT_820E5958;
    if (flags & 1) {
        ((VFn4)VSLOT(gObj_82D1AEE8, 0x14))(gObj_82D1AEE8, p, *(unsigned short*)(p + 1), 0x12);
    }
    return p;
}

extern void Fn_828219E8();
void VectorPush828219E8(int* v, unsigned* x) // retail 82823F88
{
    if ((unsigned)v[2] < v[1] + 1U) {
        Fn_828219E8();
    }
    *(unsigned*)(v[1] * 4 + v[0]) = *x;
    v[1] = v[1] + 1;
}

extern void Fn_82AC7B88(int n);
void CallAC7B88With2() // retail 82ABFBA8
{
    Fn_82AC7B88(2);
}

extern int Fn_82912D98(int a);
void SwapBySlot(unsigned* p, int a, int mode) // retail 829132B0
{
    if (mode == 1) {
        int i = Fn_82912D98(a);
        if (i < 3) {
            unsigned t = p[i - 1];
            p[i - 1] = p[3];
            p[3] = t;
        } else {
            unsigned t = p[2];
            p[2] = p[0];
            p[0] = t;
        }
    }
}

extern void Fn_8272A1D0(int a, int b, int n, int c);
void CallWithRangeCount(int p) // retail 8272A610
{
    Fn_8272A1D0(*(int*)(p + 4), *(int*)(p + 8), (*(int*)(p + 8) - *(int*)(p + 4)) >> 2, 0);
}

extern void* VT_820171F0[];
extern void Fn_827B76F0();
unsigned* DtorVT171F0(unsigned* p, unsigned flags) // retail 827C3D58
{
    *p = (unsigned)VT_820171F0;
    Fn_827B76F0();
    if (flags & 1) {
        Free_82381960(p, 0x24810000);
    }
    return p;
}

extern void Fn_827059A8();
void ReleaseMembers0C10(char* p) // retail 826D19A8
{
    char s[64];
    if (*(int*)(p + 0xc) != 0) {
        ScopeInit_82380BC0(s, *(void**)(p + 0xc), 0);
        ScopeDone_82380C78(s);
    }
    int q = *(int*)(p + 0x10);
    if (q != 0) {
        *(int*)(q + 0xc) = *(int*)(q + 0xc) - 1;
        Fn_827059A8();
    }
}

extern char D_82047650[];
void CallVirt0Then14B(int a, void* p) // retail 82956790
{
    ((VFn3)VSLOT(p, 0))(p, D_82047650, 1, a);
    ((VFn0)VSLOT(p, 0x14))(p);
}

extern int g_82DE2574;
extern unsigned Fn_82284B60(int a);
unsigned GetStat2574() // retail 8224F1C0
{
    unsigned r = 0;
    if (g_82DE2574 != 0) {
        int q = g_82DE2574;
        r = Fn_82284B60(g_82DE2574);
        if (r == 0) {
            if (*(int*)(q + 0x108) != 0) {
                return *(unsigned*)(**(int**)(q + 0x104) + 8);
            }
            r = 0;
        }
    }
    return r;
}

extern void Fn_824C7FE8();
extern void Fn_824B81B0(int a, int* q);
void CheckState4(int a, int p) // retail 824B8FC8
{
    Fn_824C7FE8();
    int* q = (int*)(p - 0x3630);
    char c = ((VFnC)VSLOT(q, 0x14))(q);
    if (c == 4) {
        Fn_824B81B0(a, q);
    }
}

extern int Fn_82792AA8();
extern int Fn_82791390(int a);
int ChainedCheck(int a) // retail 827935F8
{
    int r = Fn_82792AA8();
    if (-1 < r && (r = Fn_82791390(a), -1 < r)) {
        r = 0;
    }
    return r;
}
