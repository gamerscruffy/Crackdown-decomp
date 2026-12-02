// Small functions whose retail form uses a cr0 compare (blocker: ours emits cr6; /GL- and -O2 do not change it).

extern void Fn_82832F50(int a);
void SetFlag158Once(char* p) // retail 828CD550
{
    if (!*(bool*)(p + 0x158)) {
        Fn_82832F50(*(int*)(p + 0x15c));
    }
    *(char*)(p + 0x158) = 1;
}

extern void Fn_82905C48();
extern void Fn_82905CA8(int a, int b);
void Release04After5C48(char* p) // retail 82907930
{
    Fn_82905C48();
    void* q = *(void**)(p + 4);
    if (q) {
        Fn_82905CA8((int)q, 1);
    }
}

extern int Call_82AB7B98(int a, int b, int c, int d);
void ClearFlag10IfNonPos(char* p, int a, int b) // retail 82950E58
{
    int r = Call_82AB7B98(a, 1, b, *(int*)(p + 0xc));
    if (r <= 0) {
        *(char*)(p + 0x10) = 0;
    }
}

extern int Chk_82A83C98();
extern void Fn_82A83950(int a);
void ChkThenCall83950(int a, int b, int c, int d) // retail 82A84110
{
    int r = Chk_82A83C98();
    if (r >= 0) {
        if (d != 0) {
            Fn_82A83950(a);
        }
    }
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
