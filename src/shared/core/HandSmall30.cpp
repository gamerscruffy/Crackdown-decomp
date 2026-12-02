// Hand-decompiled small functions, batch 30 (PROVISIONAL names).

extern long long Fn_827BCD60();
long long ClampNegativeResult(void) // retail 827BFBF8
{
    long long r = Fn_827BCD60();
    if (-1 < (int)r) {
        r = 0;
    }
    return r;
}

extern void Fn_8258DDD8(unsigned p, unsigned short* v);
void SetEntry48(int p, unsigned short v) // retail 82585318
{
    unsigned short local = v;
    Fn_8258DDD8((unsigned)*(unsigned short*)(p + 0x48) * 0x10 + *(unsigned*)(p + 0x50), &local);
}

extern void Fn_8297DDF0(unsigned p);
unsigned AdjustPtr50IfNonNull(int a, int b, unsigned p) // retail 829A7D78
{
    if (p != 0) {
        Fn_8297DDF0(p);
    }
    return p + 0x50;
}

extern void Fn_826ACB80(int p, unsigned a, unsigned b);
int PageAlignRange(int a, int p) // retail 8270D2C8
{
    Fn_826ACB80(p, *(unsigned*)(p + 0x20) & 0xfffff000, *(unsigned*)(p + 0x30) & 0xfffff000);
    return 0;
}

extern void Fn_827A3A30(int a, unsigned c, int b, int b2, int s);
void CallWithAlignShift(int a, int b, int n) // retail 827A6D38
{
    Fn_827A3A30(a, 0x820139f8, b, b, ((-n) & 3U) << 2);
}

extern float Fn_82AB5CF8();
double Log10Fn(void) // retail 82AB5E78
{
    double d = (double)Fn_82AB5CF8();
    return d * 0.4342944819032518;
}

extern void Fn_8294F888(int a, int b, void* out);
unsigned CallWithTemp16(int a, int b, unsigned c) // retail 8294FF58
{
    char tmp[16];
    Fn_8294F888(a, b, tmp);
    return c;
}

extern float Fn_82AB60E0(double x);
float g_82DF02A8;
void InitHalfPi(void) // retail 82AFFC10
{
    double d = (double)Fn_82AB60E0(1.5707699954509735);
    g_82DF02A8 = (float)d;
}

extern void Fn_82A98058();
extern void Fn_82A97E10(int a, int b, int c);
void HalveAndCall(int a, int b, int c) // retail 82A94B50
{
    Fn_82A98058();
    Fn_82A97E10(a, b, c / 2);
}

extern int* Fn_8269B3C8(int a, int b);
void SetupHeader10(int a, int v) // retail 826FB058
{
    int* p = Fn_8269B3C8(a, 0);
    p[4] = v;
    p[3] = 0x10;
}

extern int Fn_823E9118();
bool Fn_823E8EF8_IsSet(void) // retail 823E8EF8
{
    return Fn_823E9118() != 0;
}

extern void Fn_82AC1CA0(int p, int n);
void CallCb140ThenExit(int p) // retail 82A7AED8
{
    if (*(void (**)())(p + 0x140) != 0) {
        (*(void (**)())(p + 0x140))();
    }
    Fn_82AC1CA0(p, 1);
}

extern char Fn_82AB4F28(char c, int p);
char Call4F28Plus8(int p, char c) // retail 82188CD8
{
    return Fn_82AB4F28(c, p + 8);
}

extern char Fn_82AB4E50(char c, int p);
char Call4E50Plus8(int p, char c) // retail 82188C60
{
    return Fn_82AB4E50(c, p + 8);
}

extern void Fn_82AC7B88(int n);
void Call7B88One(void) // retail 82AB90D4
{
    Fn_82AC7B88(1);
}
