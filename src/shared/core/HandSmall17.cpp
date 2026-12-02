// Hand-decompiled small functions, batch 17 (PROVISIONAL names).

typedef void (*VFn0)(void*);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void Fn_828CD008(int a);
int* DeletingDtor8CD008(int* p, unsigned flags) // retail 829000C8
{
    Fn_828CD008(p[3]);
    if (flags & 1) {
        Fn_828CD008(p[-1]);
    }
    return p;
}

extern int g_82D020B0, g_82D020B4, g_82D020B8;
extern char S_820750F4[];
extern void Free_82381170(int p, int a, const char* file, int line);
void FreeStaticBuffer20B0() // retail 82B65A50
{
    if (g_82D020B0 != 0) {
        Free_82381170(g_82D020B0, 0, S_820750F4, 0x24b);
    }
    g_82D020B0 = 0;
    g_82D020B4 = 0;
    g_82D020B8 = 0;
}

extern int g_82DE3EEC;
extern void Fn_82981F68(int a);
extern void Fn_82987B38(int a);
void ResetAndCallVirt30(int* p) // retail 824EDEB8
{
    p[3] = 0;
    *(char*)((int)p + 0x11) = 0;
    *(char*)(p + 4) = 0;
    if (p[2] != 0) {
        Fn_82981F68(g_82DE3EEC);
        Fn_82987B38(p[2]);
        p[2] = 0;
    }
    ((VFn0)VSLOT(p, 0x30))(p);
}

extern float Fn_82A04320();
int UpdateMinDistance(char* p, unsigned v) // retail 82A04438
{
    double d = Fn_82A04320();
    if (d < (double)*(float*)(p + 0x40)) {
        *(float*)(p + 0x40) = (float)d;
        *(unsigned*)(p + 0x50) = v;
    }
    return 1;
}

extern void Fn_8278B6B8(char* p, void* buf, int a);
typedef void (*CbFn)(void*, void*);
void CallWithBuffer144(char* p, int a) // retail 8278B820
{
    char buf[80];
    Fn_8278B6B8(p, buf, a);
    if (*(CbFn*)(p + 0x144) != 0) {
        (*(CbFn*)(p + 0x144))(p, buf);
    }
}

extern void Fn_8290FF18(int a);
extern float Fn_82AB8488();
extern char* g_82D1FF2C;
int GetScaledValue(int a, int b, float* out) // retail 82A1F990
{
    Fn_8290FF18(b);
    float x = Fn_82AB8488();
    *out = x;
    float s;
    if (g_82D1FF2C == 0) {
        s = 0.0f;
    } else {
        s = *(float*)(g_82D1FF2C + 0xc);
    }
    *out = x * s;
    return 1;
}

extern void* VT_8204D95C[];
void InitStruct4D95C(unsigned* p, unsigned a) // retail 829A18C8
{
    *(short*)((char*)p + 6) = 1;
    *p = (unsigned)VT_8204D95C;
    p[4] = 0;
    p[5] = 0x80000008;
    p[3] = (unsigned)(p + 6);
    p[8] = 0;
    p[9] = 0;
    p[10] = 0x80000000;
    p[0xe] = 0;
    p[0xf] = 0;
    p[0x10] = 0x80000000;
    *(short*)(p + 0x11) = 0;
    *(short*)((char*)p + 0x46) = 3;
    unsigned* q = p + 0x12;
    for (int i = 7; i != 0; i--) {
        *q++ = 0;
    }
    p[0xd] = a;
}

extern int g_82DE3F3C, g_82E506AC, g_831A4BD8;
extern void Fn_827101E0(int a);
extern void Fn_827102D0();
void SetGlobalAndCheck(int a) // retail 82503730
{
    g_82DE3F3C = a;
    Fn_827101E0(a + 0x18);
    if (g_82E506AC != g_831A4BD8) {
        Fn_827102D0();
    }
}

extern int Realloc_826E8EA0(int p, int n);
extern void Memset_82ABDE40(int p, int v, int n);
int PushBack32(int* v, unsigned x) // retail 82A6F828
{
    if (v[0] == v[1]) {
        int n = v[1] + 0x32;
        int m = Realloc_826E8EA0(v[2], n * 4);
        if (m == 0) {
            return (int)0x8007000E;
        }
        Memset_82ABDE40(m + (v[1] & 0x3fffffff) * 4, 0, 200);
        v[2] = m;
        v[1] = n;
    }
    *(unsigned*)(v[0] * 4 + v[2]) = x;
    v[0]++;
    return 0;
}

extern void Fn_82537CE0(int* p);
extern char Fn_82537B10(int* p);
void PumpAndFetch(int* p, unsigned* a, unsigned* b, unsigned* c) // retail 82537EA0
{
    Fn_82537CE0(p);
    if (0 < *(int*)(*p + 0x94)) {
        char ch;
        do {
            if (*(int*)(*p + 0x78) != 9) break;
            ch = Fn_82537B10(p);
        } while (ch != 0);
    }
    int q = *p;
    unsigned u2 = *(unsigned*)(q + 0x7c);
    unsigned u3 = *(unsigned*)(q + 0x80);
    *a = *(unsigned*)(q + 0x78);
    *b = u2;
    *c = u3;
}
