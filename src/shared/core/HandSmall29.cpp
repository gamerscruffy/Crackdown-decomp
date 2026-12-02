// Hand-decompiled small functions, batch 29 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef void (*VFn1I)(void*, int);
typedef void (*VFn2)(void*, int, int);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* Fn_82185520(int n);
extern void Free_82381960_1(void* p);
extern void* Fn_82793948(int a, int b);
extern void* Fn_82381650(int size, int tag, unsigned file, int line);
extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern int Fn_82A21240_dummy;
extern int* Fn_82A21240();
int FindEntryByName(char* name) // retail 82A212B8
{
    if (name != 0) {
        int* t = Fn_82A21240();
        int i = 0;
        int* e = t;
        if (0 < t[0x100]) {
            do {
                char* a = (char*)(*e + 0xc);
                char* b = name;
                char ca;
                char cb;
                do {
                    ca = *a;
                    cb = *b;
                    if (ca == 0) {
                        break;
                    }
                    a = a + 1;
                    b = b + 1;
                } while (ca == cb);
                if (ca == cb) {
                    return t[i];
                }
                i = i + 1;
                e = e + 1;
            } while (i < t[0x100]);
        }
    }
    return 0;
}

extern void Fn_8294EB50(int* p, int n);
void PushBack54(int p, int v) // retail 8298CFB8
{
    if (*(unsigned*)(p + 0x54) == (*(unsigned*)(p + 0x58) & 0x3fffffff)) {
        Fn_8294EB50((int*)(p + 0x50), 4);
    }
    *(int*)(*(int*)(p + 0x54) * 4 + *(int*)(p + 0x50)) = v;
    *(int*)(p + 0x54) = *(int*)(p + 0x54) + 1;
}

extern void Fn_82AB81A0(unsigned a);
void ReleaseBuf8(unsigned* p) // retail 82AC5F78
{
    if ((p[3] & 0x83) != 0 && (p[3] & 8) != 0) {
        Fn_82AB81A0(p[2]);
        *p = 0;
        p[2] = 0;
        p[1] = 0;
        p[3] = p[3] & 0xfffffbf7;
    }
}

extern void* VT_82406E38[];
unsigned* CloneObjC(int p) // retail 82406E38
{
    unsigned* o = (unsigned*)Fn_82381650(0xc, 0x33, 0x820a539c, 0x1b);
    if (o == 0) {
        return 0;
    }
    *o = (unsigned)VT_82406E38;
    o[1] = *(unsigned*)(p + 4);
    o[2] = *(unsigned*)(p + 8);
    return o;
}

extern void Fn_82A72AF0(unsigned* p);
void FreeMembers(int p) // retail 82A74148
{
    unsigned* q = *(unsigned**)(p + 0x34);
    if (q != 0) {
        ((VFn1I)VSLOT(q, 0))(q, 1);
    }
    q = *(unsigned**)(p + 0x14);
    if (q != 0) {
        Free_82381960_1((void*)*q);
        Free_82381960_1(q);
    }
    q = (unsigned*)(p + 0x18);
    Fn_82A72AF0(q);
    Free_82381960_1((void*)*q);
    *q = 0;
    *(int*)(p + 0x24) = 0;
    *(int*)(p + 0x1c) = 0;
    *(int*)(p + 0x20) = 0;
}

extern void* VT_8200DF9C[];
void NewObj30Copy(int p) // retail 82795718
{
    unsigned* o = (unsigned*)Fn_82793948(0x30, 0x10);
    if (o != 0) {
        o[2] = 0;
        o[3] = 0;
        o[1] = 3;
        *o = (unsigned)VT_8200DF9C;
    }
    if (o != 0) {
        *(long long*)(o + 4) = *(long long*)(p + 0x10);
        *(long long*)(o + 6) = *(long long*)(p + 0x18);
        *(long long*)(o + 8) = *(long long*)(p + 0x20);
        *(long long*)(o + 10) = *(long long*)(p + 0x28);
    }
}

extern int g_82DE231C;
void ToggleViaGlobal231C(int a) // retail 8270B368
{
    int* g = (int*)g_82DE231C;
    int* q = (int*)((int (*)(void*))VSLOT(g, 0xc))(g);
    int r = ((int (*)(void*))VSLOT(q, 0x28))(q);
    q = (int*)((int (*)(void*))VSLOT(g, 0xc))(g);
    ((VFn2)VSLOT(q, 8))(q, a, r == 0);
}
