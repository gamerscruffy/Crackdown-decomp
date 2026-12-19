// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Base ctor 82A9B0C0(this, name).
extern void* sub_82A9B0C0(void* pThis, const char* pName);
extern void sub_82AA3538(void* pSub);
extern const char Glob_820603C8[]; // "CNetworkManager"
extern void* Vtbl_820603C4;

// retail 82A9CD88 - CNetworkManager::CNetworkManager
void* AI_CNetworkManager_Construct_82A9CD88(int* pThis)
{
    sub_82A9B0C0(pThis, Glob_820603C8);
    *(void***)pThis = &Vtbl_820603C4;
    *(unsigned short*)(pThis + 5) = 0;
    *(unsigned short*)((char*)pThis + 0x16) = 0;
    pThis[6] = 0;
    pThis[7] = 0;
    *(unsigned long long*)(pThis + 8) = 0;
    *(unsigned long long*)(pThis + 10) = 0;
    *(unsigned long long*)(pThis + 0xC) = 0;
    *(unsigned long long*)(pThis + 0xE) = 0;
    *(unsigned long long*)(pThis + 0x10) = 0;
    pThis[0x12] = 0;
    pThis[0x13] = 0;
    pThis[0x14] = 0;
    *(unsigned short*)(pThis + 0x15) = 0;
    pThis[0x16] = 0;
    pThis[0x17] = 0;
    sub_82AA3538(pThis + 0x18);
    return pThis;
}

extern int sub_82ABD620(char* pBuf, int nSize, const char* pFmt, ...); // _snprintf
extern const char Glob_82061158[];                                      // "%d.%d.%d.%d"

// retail 82AA08A8 - PROVISIONAL name/owner (called from the CNetworkManager connect/disconnect paths): format an IPv4 address
char* AI_CNetworkManager_FormatAddress_82AA08A8(void* /*pThis*/, unsigned* pAddress, char* pBuffer, int nSize)
{
    if (pAddress == 0 || nSize < 0x10 || pBuffer == 0)
    {
        return 0;
    }
    unsigned nAddr = *pAddress;
    sub_82ABD620(pBuffer, nSize, Glob_82061158, nAddr >> 0x18, (nAddr >> 0x10) & 0xFF, (nAddr >> 8) & 0xFF, nAddr & 0xFF);
    return pBuffer;
}
