// Hand-decompiled small functions, batch 21 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef int (*VFnI)(void*);
typedef char (*VFnC)(void*);
typedef unsigned (*VFnU)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Free_82381960_1(void* p);

extern int Fn_82486760(int* p);
int CallUnlessVirt450(int* p) // retail 82363148
{
    char c = ((VFnC)VSLOT(p, 0x450))(p);
    if (c == 0) {
        return Fn_82486760(p);
    }
    return 0;
}

float GetFloatByVirt14B(char* p) // retail 82480CF8
{
    char* o = p - 0x3630;
    unsigned u = ((VFnU)VSLOT(o, 0x14))(o);
    return *(float*)(((u & 0xff) + (u & 0xff) * 8) * 4 + *(int*)(p - 0x361c) + 0xb0);
}

extern char S_8203F840[], S_8203F7F8[], S_8203F7B8[];
extern int Fn_82942A78(int a, void* b);
void WriteStrings940BA8(int a, int b) // retail 82940BA8
{
    int u = Fn_82942A78(a, S_8203F840);
    u = Fn_82942A78(u, S_8203F7F8);
    if ((unsigned)b == 0x28) {
        Fn_82942A78(u, S_8203F7B8);
    }
}

extern void Fn_82AC7B88(int n);
void CallAC7B88With1A() // retail 82AD147C
{
    Fn_82AC7B88(1);
}
void CallAC7B88With6() // retail 82ACE504
{
    Fn_82AC7B88(6);
}
void CallAC7B88With1B() // retail 82ACC480
{
    Fn_82AC7B88(1);
}

extern void Fn_82708738(unsigned p);
int DestroyAndFree(unsigned p) // retail 8270AB48
{
    char s[64];
    int r;
    if (p == 0) {
        r = (int)0x80070057;
    } else {
        Fn_82708738(p);
        ScopeInit_82380BC0(s, (void*)p, 0);
        ScopeDone_82380C78(s);
        r = 0;
    }
    return r;
}

extern void Fn_82197B48();
extern void Fn_8219F8D8(char* p);
void StartRunning19C(char* p) // retail 8219F358
{
    *(char*)(p + 0x19c) = 1;
    Fn_82197B48();
    if (*(int*)(p + 0x120) != 0) {
        if (*(int*)(p + 0x1c4) == 1) {
            *(int*)(p + 0x1c4) = 2;
        }
        Fn_8219F8D8(p);
    }
}

int CanProceed49C(char* p) // retail 822DA230
{
    if ((*(unsigned char*)(p + 0x49c) & 4) == 0) {
        void* o = *(void**)(p + 0x104);
        char c = ((VFnC)VSLOT(o, 0xc4))(o);
        if (c != 0) {
            return 0;
        }
    }
    return 1;
}

extern void Fn_823963D8();
void Call3963D8ThenVirt400(int* p) // retail 82486B58
{
    Fn_823963D8();
    ((VFn1I)VSLOT(p, 0x400))(p, 0);
}

void CallVirt0Range(int a, unsigned* b, unsigned* e) // retail 82452E40
{
    for (; b != e; b = b + 2) {
        ((VFn1I)VSLOT(b, 0))(b, 0);
    }
}

extern void Fn_82A496B0(unsigned a);
extern void Fn_82A4FA60(unsigned a);
void ResetHandle2(unsigned* p) // retail 8225B488
{
    if (p[1] == 0) {
        Fn_82A496B0(*p);
    } else {
        Fn_82A4FA60(**(unsigned**)(p[1] + 0x48));
        p[1] = 0;
    }
    *p = 0;
    *(char*)(p + 4) = 0;
}

extern int g_830CAC48, g_830CAC4C, g_830CAC50;
void FreeStaticBuffer830CAC48() // retail 82580288
{
    char s[64];
    if (g_830CAC48 != 0) {
        ScopeInit_82380BC0(s, (void*)g_830CAC48, 0);
        ScopeDone_82380C78(s);
    }
    g_830CAC48 = 0;
    g_830CAC4C = 0;
    g_830CAC50 = 0;
}

extern int Fn_82AC3D40(int a);
int IsValidHandle(int a, int b) // retail 82A9B028
{
    if (b == 0 || Fn_82AC3D40(b) == 0) {
        return 0;
    }
    return 1;
}

extern void Fn_823C49A0(int a, int b);
unsigned* SetupAndReturn1(unsigned* p, int q) // retail 82475BE0
{
    Fn_823C49A0(*(int*)(q + 0x40), *(char*)(*(int*)(*(int*)(q + 0x40) + 0x4d8) + 0x13f) != 0);
    *p = 1;
    return p;
}

extern char Fn_822B76A8(float a, unsigned b, int c, int d);
bool CheckAngle538(int a, int b, int c, int d, int e) // retail 82360578
{
    unsigned v = *(unsigned*)(b + 0x141c);
    unsigned q = v != 0 ? v - 0x20 : 0;
    char r = Fn_822B76A8(*(float*)(a + 0x538) * 0.017453f, q, d, e);
    return r == 0;
}

extern void* VT_820587D8[];
extern void Fn_82A74388(unsigned* p);
unsigned* DtorVT587D8(unsigned* p, unsigned flags) // retail 82A74780
{
    *p = (unsigned)VT_820587D8;
    Free_82381960_1((void*)p[0x21]);
    Fn_82A74388(p);
    if (flags & 1) {
        Free_82381960_1(p);
    }
    return p;
}

extern void Fn_826E6E58(unsigned a);
void ClearIfNonNull3(unsigned* p) // retail 82A80F18
{
    if (p != 0) {
        if (p[1] != 0) {
            Fn_826E6E58(p[1]);
        }
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
}
