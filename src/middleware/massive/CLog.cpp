// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Base ctor 82A9B0C0(this, name).
extern void* sub_82A9B0C0(void* pThis, const char* pName);
extern void* sub_82A9EF90(unsigned nSize);                  // SDK operator new
extern void sub_82A9B0A0(void* p);                          // SDK operator delete
extern void AI_CMassiveObject_Destruct_82A9AFD0(char* pThis);
extern void* Vtbl_82060EDC;

// retail 82A9FF28 - CLog scalar deleting destructor
int* AI_CLog_DeletingDtor_82A9FF28(int* pThis, unsigned nFlags)
{
    *(void***)pThis = &Vtbl_82060EDC;
    AI_CMassiveObject_Destruct_82A9AFD0((char*)pThis);
    if ((nFlags & 1) != 0)
        sub_82A9B0A0(pThis);
    return pThis;
}

extern int* g_f82D2B2C4;   // PROVISIONAL: CLog singleton
extern int g_f82D2B2C8;    // PROVISIONAL: set when the singleton was just created

// retail 82A9FF80 - PROVISIONAL name: create the CLog singleton; returns 1 if newly created
int AI_CLog_CreateSingleton_82A9FF80(int nInitTag, const char* pLogPath) // args passed by the caller (init tag, log path) but unused here
{
    if (g_f82D2B2C4 == 0)
    {
        int* pFlag = (int*)sub_82A9EF90(0x14);
        if (pFlag == 0)
        {
            g_f82D2B2C4 = 0;
        }
        else
        {
            sub_82A9B0C0(pFlag, "CLog");
            *(void***)pFlag = &Vtbl_82060EDC;
            g_f82D2B2C4 = pFlag;
        }
        g_f82D2B2C8 = 1;
        return 1;
    }
    return 0;
}
