// Hand-decompiled small functions (PROVISIONAL names, signatures inferred from callers' register setup).

// retail 82A82A88: releases two optional owned members.
extern void Release_82381960(unsigned p);
struct OwnedPair { int pad[3]; unsigned a; unsigned b; };
void ReleaseOwnedPair(OwnedPair* obj) // retail 82A82A88
{
    if (obj->a != 0) {
        Release_82381960(obj->a);
    }
    if (obj->b != 0) {
        Release_82381960(obj->b);
    }
}

// retail 825BDCD8: shuts down and frees the global singleton (virtual slot 9 = shutdown).
struct ISingleton { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void Shutdown(); };
extern ISingleton* g_Singleton_82DE42F0;
extern void Free_825B03C0(void* p);
void SingletonShutdown() // retail 825BDCD8
{
    if (g_Singleton_82DE42F0 != 0) {
        g_Singleton_82DE42F0->Shutdown();
        Free_825B03C0(g_Singleton_82DE42F0);
    }
}

// retail 826CB908
extern int Query_82AB5EA8();
int QueryIs10001() // retail 826CB908
{
    return Query_82AB5EA8() == 0x10001;
}
