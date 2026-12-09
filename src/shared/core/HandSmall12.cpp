// Hand-decompiled small functions, batch 12 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1)(void*, int);
typedef void (*VFn2)(void*, void*, void*);
typedef int (*VFnI)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* VT_82033818[];
extern void Free_828CD008(unsigned p);
unsigned* ScalarDtorA(unsigned* p, unsigned flags) // retail 829197D8
{
    *p = (unsigned)VT_82033818;
    if (flags & 1) {
        Free_828CD008(p[-1]);
    }
    return p;
}

extern void Sub_82518950(void* p);
void CallVirt4B0ThenSub(int* p) // retail 82526EB8
{
    ((VFn0)VSLOT(p, 0x4b0))(p);
    Sub_82518950(p);
}

extern void* Alloc_82185520(int n);
extern void* VT_820538C4[];
// blocker: retail cmplwi cr0 + shared epilogue (ours cr6)
void* NewObj8() // retail 82A0DD60
{
    unsigned* p = (unsigned*)Alloc_82185520(8);
    if (p == 0) {
        p = 0;
    } else {
        p[1] = 0xffffffff;
        *p = (unsigned)VT_820538C4;
    }
    return p;
}

void CallVirtA4OnSubObject(char* p) // retail 821F6C00
{
    unsigned v = *(unsigned*)(*(int*)(p + 0xf8) + 0x10);
    int* o = v != 0 ? (int*)(v - 0x20) : 0;
    ((VFn1)VSLOT(o, 0xa4))(o, (int)(p + 0x100));
    *(char*)(p + 0x8e) = 1;
}

extern void Memset_8294E030(void* p, int c, int n);
unsigned* InitFloatMax8(unsigned* p) // retail 822C8EB8
{
    p[0] = 0x4f800000;
    p[1] = 0x4f800000;
    p[2] = 0x4f800000;
    p[3] = 0x4f800000;
    p[4] = 0x4f800000;
    p[5] = 0x4f800000;
    p[6] = 0x4f800000;
    p[7] = 0x4f800000;
    Memset_8294E030(p + 4, 0xff, 0x10);
    return p;
}

extern void Pre_82354130();
extern void Post_8237DAB8(void* p, int v);
void PreThenPostIfNot3(int* p, int a) // retail 82368FE0
{
    Pre_82354130();
    if (a != 3) {
        int v = ((VFnI)VSLOT(p, 0x46c))(p);
        Post_8237DAB8(p + 0x120, v);
    }
}

extern void Sub_82989B68(void* p);
void CallVirt50ThenSub(char* p) // retail 82989DA0
{
    void* o = *(void**)(p + 0x50);
    ((VFn0)VSLOT(o, 0x50))(o);
    Sub_82989B68(p);
}

struct Scope96 { char b[96]; };
extern void ScopeInit_82380BC0(void* s, unsigned v, int k);
extern void ScopeDone_82380C78(void* s);
void ReleaseTwoSlotsFB8(char* p) // retail 82220470
{
    char s[64];
    unsigned* pp = (unsigned*)(p + 0xfb8);
    unsigned i = 2;
    do {
        if (*pp != 0) {
            ScopeInit_82380BC0(&s, *pp, 2);
            ScopeDone_82380C78(&s);
            *pp = 0;
        }
        i = i - 1;
        pp = pp + 1;
    } while (i != 0);
}

extern void Lookup_826D8B18(int b, int* out);
int StoreIfTypeIs2(int a, int b, int* c) // retail 826D5B00
{
    int loc[4];
    Lookup_826D8B18(b, loc);
    if (loc[0] == 0 || *c != 2) {
        return 0x80070057;
    }
    *(int*)(loc[0] + 0x1c) = c[1];
    return 0;
}

extern char Check_8234C4B8(void* p);
int IsActiveAndHasTarget(char* p) // retail 8234C548
{
    if (*(char*)(p + 0x12) == 0 || Check_8234C4B8(p) != 0 || *(int*)(p + 0x44) == 0) {
        return 0;
    }
    return 1;
}

extern unsigned Ctor_82A47D40(unsigned m, int a, int b, int c);
// blocker: retail cmplwi cr0 + shared epilogue (ours cr6)
unsigned NewObj90(int a, int b, int c) // retail 82A47DA8
{
    unsigned m = (unsigned)Alloc_82185520(0x90);
    if (m == 0) {
        return 0;
    }
    return Ctor_82A47D40(m, a, b, c);
}

int GetSlotC4Choice(int* p) // retail 822A5C68
{
    char c = ((VFnI)VSLOT(p, 0xc4))(p);
    return (-(c == 0) & 3U) + 1;
}

extern void Draw_82257E20(float d, unsigned a, int b, int c, int e);
void CallDraw82257E20(char* p, int x, int c) // retail 82360EA0
{
    Draw_82257E20((float)*(unsigned*)(p + 0x98), *(unsigned*)(p + 0x184), 1, c, 0);
}

extern void Emit_82219370(float d, int a, int b, int c, int e, int f, int g, int h, int i, char j);
int EmitEvent642(int a, int b, unsigned* c) // retail 82226030
{
    Emit_82219370(0.0f, b, 0x642, *c & 0xff, c[6], 0, 0, 1, 1, 1);
    return 1;
}

extern unsigned gDat_8308DEBC;
unsigned* CallVirt34ThenLoad(unsigned* p, int* q) // retail 82468910
{
    ((VFn0)VSLOT(q, 0x34))(q);
    *p = gDat_8308DEBC;
    return p;
}

struct Scope64 { char b[64]; };
extern int Find_82299000();
extern void Touch_82A6FA60(int p);
int TouchFound() // retail 826E2E70
{
    Scope64 s;
    int l = Find_82299000();
    if (l == 0) {
        return 0x80070057;
    }
    Touch_82A6FA60(l);
    ScopeInit_82380BC0(&s, l, 0);
    ScopeDone_82380C78(&s);
    return 0;
}

extern unsigned Create_82A0E030(unsigned m);
// blocker: retail cmplwi cr0 + shared epilogue (ours cr6)
unsigned NewObjCWrapped() // retail 82A0E090
{
    unsigned m = (unsigned)Alloc_82185520(0xc);
    if (m == 0) {
        return 0;
    }
    return Create_82A0E030(m);
}

extern int Arg_82AF0CD8(int b, int i);
int CallFnAt0C(char* p, int b) // retail 821FA990
{
    void (*fn)(int, int) = *(void (**)(int, int))(p + 0xc);
    int u = Arg_82AF0CD8(b, 1);
    int v = Arg_82AF0CD8(b, 2);
    fn(u, v);
    return 0;
}

extern unsigned Find_826DDE80(int a, unsigned t);
extern void Use_826ED1D0(unsigned o, void* buf);
extern unsigned gDat_835AAB54;
int FindAndUse(int a, int b) // retail 826E0958
{
    int buf[2];
    unsigned r = Find_826DDE80(a, gDat_835AAB54);
    if (r == 0) {
        return 0x80300016;
    }
    buf[0] = 1;
    buf[1] = b;
    Use_826ED1D0(r, buf);
    return 0;
}

int CallVirt30ReturnArg(int a, int* p) // retail 821F2498
{
    ((VFn0)VSLOT(p, 0x30))(p);
    return a;
}

unsigned GetMemberA9Plus14IfVirt(int* p) // retail 82488AA0
{
    char c = ((VFnI)VSLOT(p, 0x1a4))(p);
    if (c == 0) {
        return 0;
    }
    return (unsigned)p[0xa9] + 0x14;
}
