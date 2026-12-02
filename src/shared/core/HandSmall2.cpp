// Hand-decompiled small functions, batch 2 (PROVISIONAL names).

struct PendingCounter { char pad[0x254]; unsigned m_pending; };
extern void Dispatch_82648ED8(PendingCounter* p);
int ConsumePending(PendingCounter* p) // retail 82648E20
{
    if (p->m_pending == 0) {
        return 0;
    }
    p->m_pending = p->m_pending - 1;
    Dispatch_82648ED8(p);
    return 1;
}

struct IVirt3 { virtual void v0(); virtual void v1(); virtual void v2(); virtual int Call(int a, int b); };
bool VirtCallNotEqual(IVirt3* p, int a, int b) // retail 82AB2700
{
    int r = p->Call(a, b);
    return b != r;
}

extern char g_InitDone_82D01FF4;
extern void Init_8271E070();
extern void Init_8271E2F0();
int EnsureInitialised() // retail 8271E500
{
    if (g_InitDone_82D01FF4 == 0) {
        g_InitDone_82D01FF4 = 1;
        Init_8271E070();
        Init_8271E2F0();
    }
    return 1;
}
