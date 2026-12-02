// Hand-decompiled small functions, batch 14 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1)(void*, int);
typedef int (*VFnI)(void*);
typedef void (*VFn2)(void*, void*, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);
extern void Free_82381960(unsigned p);
extern int Run_82A70180();
int RunThenFree0() // retail 82A70340
{
    int r = Run_82A70180();
    Free_82381960(0);
    return r;
}

extern void Fn_8254D638(void* p, void* b, int n);
void AdvanceBy4IfFlag(char* p) // retail 825492C0
{
    char b[16];
    if (*(char*)(p + 0x4c) != 0) {
        Fn_8254D638(p, b, 4);
        *(int*)(p + 0x48) = *(int*)(p + 0x48) + 4;
    }
}

extern int Query_82929750(int v);
int QueryOrRelease(int* p) // retail 82AAAD70
{
    if (p[8] != -1) {
        int r = Query_82929750(p[8]);
        if (0 < r && r != -1) {
            return r;
        }
        ((VFn0)VSLOT(p, 0xc))(p);
    }
    return 0;
}

extern unsigned* Get_82AEFEF0(int b, int i);
extern void Use_821E8920(unsigned a, int b);
void UseFirstOf(char* p, int b) // retail 821E8648
{
    unsigned* q = Get_82AEFEF0(b, 1);
    Use_821E8920(*q, *(int*)(p + 8));
}

extern int Map_821A9B18(unsigned v);
extern void Use_82158BB8(char* p, int v);
void MapMemberF4(char* p) // retail 82158458
{
    int u = Map_821A9B18(*(unsigned*)(*(int*)(p + 0x9d8) + 0xf4));
    Use_82158BB8(p, u);
}

extern void Touch_8291AAB8(char* p, int i);
unsigned GetEntryTouchIfSet(char* p, int i) // retail 8291ABB8
{
    if (*(int*)(*(int*)(p + 0xc) + i * 4) != 0) {
        Touch_8291AAB8(p, i);
    }
    return *(unsigned*)(*(int*)(p + 0x10) + i * 4);
}

extern unsigned Find_826DDE80(int a, unsigned t);
extern unsigned gDat_835AAB48;
int FindOutMember8(int a, unsigned* out) // retail 826E1E18
{
    if (out == 0) {
        return 0x80070057;
    }
    *out = 0;
    int o = Find_826DDE80(a, gDat_835AAB48);
    if (o == 0) {
        return 0x80300016;
    }
    *out = *(unsigned*)(o + 8);
    return 0;
}

extern unsigned Get_826D94F8(int v);
extern void Use_826D8B18(unsigned u, void* b);
void UseIfRegistered(char* p) // retail 82692CA8
{
    char b[16];
    if (*(int*)(p + 4) != 0 && gDat_835AAB48 != 0) {
        unsigned u = Get_826D94F8(*(int*)(p + 4));
        if (u != 0) {
            Use_826D8B18(u, b);
        }
    }
}

extern void Log_82833018(char* p, const char* a, const char* b);
extern char gS_820782F8[];
extern char gS_8202BA10[];
extern char gS_8202BA00[];
void LogBracketed(char* p, const char* s) // retail 82833798
{
    if ((*(unsigned*)(p + 8) & 0x10) != 0) {
        Log_82833018(p, gS_820782F8, gS_8202BA10);
    }
    Log_82833018(p, gS_820782F8, s);
    if ((*(unsigned*)(p + 8) & 0x10) != 0) {
        Log_82833018(p, gS_820782F8, gS_8202BA00);
    }
}

extern void Copy_82ABDF90(void* d, void* s, unsigned n);
void CopyPacketAndDispatch(char* p, char* q) // retail 8265DEB0
{
    *(char*)(p + 8) = 1;
    *(int*)(p + 0xc) = 3;
    *(char*)(p + 0x14) = *(char*)(q + 4);
    *(char*)(p + 0x15) = *(char*)(q + 5);
    Copy_82ABDF90(p + 0x16, q + 6, 0xc4);
    *(char*)(p + 0xda) = *(char*)(q + 0xca);
    ((VFn0)VSLOT(p, 0))(p);
}

extern void Pre_822E4618();
typedef void (*FnPtr2)(int, void*);
void PreThenCallMember8(int a, char* q) // retail 822E38A0
{
    Pre_822E4618();
    (*(FnPtr2*)(q + 8))(a, q);
}

extern char* Get_823DD510();
extern void Set_8213C1C0(void* p, int b, int c, int d);
void SetupEntry(int a, int b, unsigned c, unsigned* d) // retail 823DFE00
{
    char* o = Get_823DD510();
    *(int*)(o + 0x30) = 0;
    *(char*)(o + 0x2c) = 1;
    *(unsigned*)(o + 0x50) = d[0];
    *(unsigned*)(o + 0x54) = d[1];
    Set_8213C1C0(o + 0x60, b, 0, -1);
    if (*(unsigned*)(o + 0x28) != c) {
        *(unsigned*)(o + 0x28) = c;
        *(char*)(o + 0x24) = 1;
    }
}

extern unsigned gDat_82DE3F3C;
extern void Log_82414F30(void* a, unsigned b);
extern void Next_82155110(unsigned a, unsigned* b, int c, int d);
extern char gData_82C434C0[];
void LogIfMatchThenNext(unsigned a, unsigned* b, int c, int d) // retail 824F7648
{
    if (gDat_82DE3F3C == a) {
        Log_82414F30(gData_82C434C0, *b);
    }
    Next_82155110(a, b, c, d);
}

void UnlinkFirstNode(char* p) // retail 8244B108
{
    char s[64];
    int** head = *(int***)(p + 4);
    int* n = *head;
    if (n != (int*)head) {
        *(int*)n[1] = n[0];
        *(int*)(n[0] + 4) = n[1];
        ScopeInit_82380BC0(s, n, 0);
        ScopeDone_82380C78(s);
        *(int*)(p + 8) = *(int*)(p + 8) - 1;
    }
}

int WriteByteToMember8(char* p, char c) // retail 8294ED08
{
    void* o = *(void**)(p + 8);
    ((VFn2)VSLOT(o, 0xc))(o, &c, 1);
    return (int)p;
}

extern unsigned char Get_82A26C90();
int IsGet82A26C90() // retail 82161580
{
    return Get_82A26C90() != 0;
}

extern void Reg_823781C0(unsigned a, unsigned* p);
extern unsigned gDat_82DE2648;
extern void* VT_820E6A88[];
unsigned* DtorVT6A88(unsigned* p, unsigned flags) // retail 82227BE8
{
    char s[72];
    Reg_823781C0(gDat_82DE2648, p + 2);
    *p = (unsigned)VT_820E6A88;
    if (flags & 1) {
        ScopeInit_82380BC0(s, p, 1);
        ScopeDone_82380C78(s);
    }
    return p;
}

extern int* Get_821F2BB8(int v);
void CallVirt20IfFound(int a, int b, int c) // retail 821F3188
{
    if (b != 0) {
        int* o = Get_821F2BB8(b);
        if (o != 0) {
            ((VFn1)VSLOT(o, 0x20))(o, c);
        }
    }
}

extern void Log_8279A4A8(char* p, const char* s, int b);
extern char gS_820116D8[];
int FailIfPending(char* p, int b) // retail 8279DC40
{
    int r = 0;
    if (0 < *(int*)(p + 0x58)) {
        Log_8279A4A8(p, gS_820116D8, b);
        r = 0x80004005;
    }
    return r;
}

extern int Use_826EA000(unsigned o, int z);
// blocker: retail cmplwi cr0 + shared epilogue (ours cr6)
int FindAndUseA(int a) // retail 826E1870
{
    unsigned r = Find_826DDE80(a, gDat_835AAB48);
    if (r == 0) {
        return 0x80300016;
    }
    return Use_826EA000(r, 0);
}

void SetField6FCOfVirt13C(char* p, unsigned v) // retail 82159E08
{
    unsigned t = *(unsigned*)(p + 0x124);
    int* o = t != 0 ? (int*)(t - 0x20) : 0;
    int r = ((VFnI)VSLOT(o, 0x13c))(o);
    *(unsigned*)(r + 0x6fc) = v;
}

typedef int (*F3)(void*, int, int);
void ClearField114(char* p) // retail 8280D0C0
{
    int r = (*(F3*)*(unsigned**)(p + 4))(p, 0, 0x118);
    *(int*)(r + 0x114) = 0;
}

int CallVirt14ReturnArg(int a, char* p) // retail 82953840
{
    void* o = *(void**)(p + 8);
    ((VFn0)VSLOT(o, 0x14))(o);
    return a;
}

extern unsigned g_82D23024;
extern unsigned g_82D23020;
extern char g_82BA2CB4;
extern int g_82D22C20;
extern void F_82B66810();
extern void Atexit_82AB55D8(void (*f)());
int* GetStaticInitOnce() // retail 82A1E4F8
{
    if ((g_82D23024 & 1) == 0) {
        g_82D23024 = g_82D23024 | 1;
        if (g_82BA2CB4 != 0) {
            g_82D23020 = 0;
        }
        g_82BA2CB4 = 0;
        Atexit_82AB55D8(F_82B66810);
    }
    return &g_82D22C20;
}
