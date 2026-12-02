// Hand-decompiled small functions, batch 11 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1)(void*, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void Sub_82989B68(void* p);
void CallVirt48ThenSub(char* p) // retail 82989D10
{
    void* o = *(void**)(p + 0x50);
    ((VFn0)VSLOT(o, 0x48))(o);
    Sub_82989B68(p);
}

extern int Query_82B67F34(int a, int b);
extern void Fail_82746010();
// blocker: retail cmpwi cr0 + shared epilogue (ours cr6)
int IsQueryNonNegative(int a) // retail 82AD6C10
{
    int r = Query_82B67F34(a, 0);
    if (r >= 0) {
        return 1;
    }
    Fail_82746010();
    return 0;
}

extern unsigned gTblA_82D0BFE8[];
extern unsigned gTblB_82D0AFE8[];
extern unsigned gTblC_82D09FE8[];
extern unsigned gMax_82D0CFE8;
void SetTableEntry(unsigned idx, unsigned a, unsigned b, unsigned c) // retail 8293C2F0
{
    unsigned i = idx & 0xffff;
    gTblA_82D0BFE8[i] = a;
    gTblB_82D0AFE8[i] = b;
    gTblC_82D09FE8[i] = c;
    if (gMax_82D0CFE8 < idx) {
        gMax_82D0CFE8 = idx;
    }
}

int GetMember14AfterRelease(char* p) // retail 826FEE90
{
    if (*(unsigned**)(p + 0x14) != 0) {
        ((VFn0)VSLOT(*(void**)(p + 0x14), 0))(*(void**)(p + 0x14));
    }
    return *(int*)(p + 0x14);
}

extern void* Alloc_823818E0(int n, unsigned tag);
extern unsigned Ctor_82823BA8(void* m);
// blocker: retail cmplwi cr0 + shared epilogue (ours cr6)
unsigned NewObj9C() // retail 82824CD0
{
    void* m = Alloc_823818E0(0x9c, 0x64870000);
    unsigned r;
    if (m != 0) {
        r = Ctor_82823BA8(m);
    } else {
        r = 0;
    }
    return r;
}

extern unsigned char Get_82A1CD08();
int IsGet82A1CD08() // retail 82184998
{
    return Get_82A1CD08() != 0;
}

extern void Release_825184E8();
void ReleaseThenVirt8(char* p) // retail 8252A8D0
{
    Release_825184E8();
    if (*(void**)(p + 0x840) != 0) {
        ((VFn0)VSLOT(*(void**)(p + 0x840), 8))(*(void**)(p + 0x840));
    }
}

extern char* Get_823C65A0();
extern int Wait_82744C90(int a, int b, int c, int d);
int IsWaitOk() // retail 8266C578
{
    char* p = Get_823C65A0();
    return Wait_82744C90(*(int*)(p + 0x10), 0, 0, -1) == 0;
}

typedef void (*VFn2)(void*, int, int);
extern void Prep_8298B220(void* m);
void PrepThenVirt60(char* p, int a, int b) // retail 82489C60
{
    char* m = *(char**)(p + 0x2a4);
    if (m != 0) {
        Prep_8298B220(m);
        ((VFn2)VSLOT(*(void**)(m + 0x50), 0x60))(*(void**)(m + 0x50), a, b);
    }
}

extern void Init_827101E0(char* p, void* t);
extern void Base_82517C58(void* a, void* b);
extern char gData_831A4680[];
void* CtorWithSub18(void* a, char* b) // retail 82522A70
{
    Init_827101E0(b + 0x18, gData_831A4680);
    Base_82517C58(a, b);
    return a;
}

extern void Base_82953518(void* p, void* q, char f);
extern void* VT_820529F4[];
void* CtorVT529F4(void** p, void* q) // retail 829FD1C0
{
    // blocker: retail passes the 1 via a stack temp (addi r11,r1,0x50 / lbz r5)
    Base_82953518(p, q, 1);
    *p = VT_820529F4;
    return p;
}

extern void* Alloc_82185520(int n);
extern void* VT_820538E4[];
// blocker: retail cmplwi cr0 + shared epilogue (ours cr6)
void* NewObjC() // retail 82A0DE18
{
    void** p = (void**)Alloc_82185520(0xc);
    if (p == 0) {
        p = 0;
    } else {
        *(char*)(p + 1) = 0;
        *p = VT_820538E4;
    }
    return p;
}
