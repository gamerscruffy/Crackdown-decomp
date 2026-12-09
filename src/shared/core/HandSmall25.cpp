// Hand-decompiled small functions, batch 25 (PROVISIONAL names).

typedef void (*VFn0)(void*);
typedef int (*VFnI)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* Fn_82185520(int n);
extern void Free_82381960_1(void* p);
extern void ScopeInit_82380BC0(void* s, void* v, int k);
extern void ScopeDone_82380C78(void* s);

extern void Fn_826B3070(int a);
int CallB3070Field4(int p) // retail 8261BA98
{
    Fn_826B3070(*(int*)(p + 4));
    return 0;
}

extern void* Fn_8215D900(void* p, int a, int b);
void* NewObj188(int a, int b) // retail 8215D8A8
{
    void* p = Fn_82185520(0x188);
    if (p == 0) {
        return 0;
    }
    return Fn_8215D900(p, a, b);
}

extern int Fn_82191FC0();
void AddByteE0ToCounter() // retail 82189C78
{
    int r = Fn_82191FC0();
    *(short*)(r + 0x4a) = *(short*)(r + 0x4a) + 1;
    *(double*)(r + 0x38) = (double)*(unsigned char*)(r + 0xe0) + *(double*)(r + 0x38);
}

extern int Fn_823E9C30();
bool IsNonZeroC30() // retail 823EA5D0
{
    return Fn_823E9C30() != 0;
}

extern void* VT_82055720[];
unsigned* NewObj50() // retail 82A49560
{
    unsigned* p = (unsigned*)Fn_82185520(0x50);
    if (p == 0) {
        return 0;
    }
    p[0x13] = 0;
    p[1] = 0;
    *p = (unsigned)VT_82055720;
    p[2] = 0;
    p[0x11] = 0xffffffff;
    p[0x12] = 0xffffffff;
    return p;
}

extern void Fn_828FEF00(int p);
void ResetIfFlag30(int a, int p) // retail 82901A68
{
    if (*(char*)(p + 0x30) != 0) {
        Fn_828FEF00(p);
        *(char*)(p + 0x30) = 0;
        int v = *(int*)(p + 0xc);
        *(int*)(p + 0xc) = *(int*)(p + 0x24);
        *(int*)(p + 0x18) = v;
    }
}

extern int Fn_827BB380(int p, int n);
int PushWord(int p, int v) // retail 827BCD60
{
    int r = Fn_827BB380(p, 1);
    if (r >= 0) {
        r = 0;
        *(int*)(*(int*)(p + 0x110) * 4 + *(int*)(p + 0x10c)) = v;
        *(int*)(p + 0x110) = *(int*)(p + 0x110) + 1;
    }
    return r;
}

extern void Fn_82760E80();
extern void Fn_82757EC0(unsigned* p);
extern void* VT_820052B0[];
void DtorVT52B0(unsigned* p) // retail 82762340
{
    *p = (unsigned)VT_820052B0;
    Fn_82760E80();
    if (p[0x20] != 0) {
        Free_82381960_1((void*)p[0x20]);
    }
    Fn_82757EC0(p);
}

extern void* Fn_82793948(int a, int b);
extern void* Fn_82810C30(void* p, int a);
void* NewObj14(int p) // retail 82810F30
{
    void* o = Fn_82793948(0x14, 0x10);
    if (o == 0) {
        return 0;
    }
    return Fn_82810C30(o, *(int*)(p + 0x10));
}

extern void Fn_82435770(void* a, int b);
void* CopyAdjust4(void* a, int b) // retail 82434AC0
{
    Fn_82435770(a, *(int*)(b - 4));
    return a;
}

void ScopedKeep1_8240AB68(int a, void* p) // retail 8240AB68
{
    char buf[80];
    if (p != 0) {
        ScopeInit_82380BC0(buf, p, 1);
        ScopeDone_82380C78(buf);
    }
}

extern void** g_82D1FF10;
void DeleteGlobal82D1FF10() // retail 82A12848
{
    if (g_82D1FF10 != 0) {
        ((void (*)(void*, int))*(void***)g_82D1FF10)(g_82D1FF10, 1);
    }
    g_82D1FF10 = 0;
}

extern int Fn_826F1550(int p, int i, int v);
int ForEachEntry(int p) // retail 826F0FA0
{
    int r = 0;
    int i = 0;
    if (0 < *(int*)(p + 0x6c)) {
        int off = 0;
        do {
            r = Fn_826F1550(p, i, *(int*)(off + *(int*)(p + 0x70)));
            if (r < 0) {
                break;
            }
            i = i + 1;
            off = off + 4;
        } while (i < *(int*)(p + 0x6c));
    }
    return r;
}

extern int Fn_826D8B18(int a, int* out);
int SetField8Checked(int a, int b, int* p) // retail 826D5578
{
    int t[4];
    Fn_826D8B18(b, t);
    if (t[0] == 0 || p[0] != 2) {
        return 0x80070057;
    }
    *(int*)(t[0] + 8) = p[1];
    return 0;
}

extern void Fn_823623A0();
void AddByte2D4ToCounter(int p) // retail 82364268
{
    Fn_823623A0();
    unsigned char b = *(unsigned char*)(*(int*)(p + 0x58) + 0x2d4);
    *(short*)(p + 0x4a) = *(short*)(p + 0x4a) + 1;
    *(double*)(p + 0x38) = (double)b + *(double*)(p + 0x38);
}

extern void Fn_82A51AA0();
extern void Fn_82A540B8(unsigned a, void* p, unsigned b);
int DtorFn51AA0(void* a) // retail 82A51A50
{
    Fn_82A51AA0();
    if (a != 0) {
        Fn_82A540B8(0x82d2af68, a, 0xa7820007);
    }
    return 0;
}

extern void Fn_823DF7F0(int a, int b);
extern int Fn_823224B0(int a);
extern int g_82DE409C;
void ReleaseAndReset(int p) // retail 82589240
{
    int r = *(int*)(p + 0xc);
    if ((unsigned)r != 0) {
        int h = Fn_823224B0(0);
        Fn_823DF7F0(h, r);
        int v = g_82DE409C;
        *(int*)(p + 0xc) = 0;
        *(int*)(p + 0x14) = v;
    }
}

extern int g_83083A94;
extern int g_83083A98;
extern int g_83083A9C;
void ClearGlobal83083A94() // retail 8240B040
{
    char buf[64];
    if (g_83083A94 != 0) {
        ScopeInit_82380BC0(buf, (void*)g_83083A94, 0);
        ScopeDone_82380C78(buf);
    }
    g_83083A94 = 0;
    g_83083A98 = 0;
    g_83083A9C = 0;
}

extern void Fn_82185AD0(void* p, int a, int b, int c);
extern void* VT_8207CB18[];
unsigned* NewObjD4(int a, int b, int c) // retail 82A454F0
{
    unsigned* p = (unsigned*)Fn_82185520(0xd4);
    if (p == 0) {
        return 0;
    }
    Fn_82185AD0(p, a, b, c);
    *p = (unsigned)VT_8207CB18;
    return p;
}
