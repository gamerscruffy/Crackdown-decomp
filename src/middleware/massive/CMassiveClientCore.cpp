// Massive ad client SDK (third-party); PROVISIONAL raw model (class name from the "CMassiveClientCore" strings).
extern long long sub_82A9B068(void* pThis, int nCode, const char* pMsg, ...);
extern void sub_82A9FDA8(void* pThis, void* pRequest);
extern const char Glob_82061E2C[]; // "Asset Failed To Download: %s"

// retail 82AA52E0 - PROVISIONAL name: an asset request finished; report failure if its status is 0x54 and drop the pending count
void AI_CMassiveClientCore_OnAssetDone_82AA52E0(char* pThis, int* pRequest)
{
    if (pRequest[5] == 0x54)
    {
        int nName = ((int(*)(void*))(*(void***)pRequest)[2])(pRequest);
        sub_82A9B068(pThis, -598, Glob_82061E2C, nName);
        *(int*)(pThis + 0x10) = 0x17;
    }
    int nPending = *(int*)(pThis + 0x70) - 1;
    if (*(int*)(pThis + 0x70) == 0)
    {
        nPending = 0;
    }
    *(int*)(pThis + 0x70) = nPending;
    sub_82A9FDA8(pThis, pRequest);
}
