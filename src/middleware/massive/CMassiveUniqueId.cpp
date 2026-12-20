// Massive ad client SDK (third-party); PROVISIONAL raw-offset model.
// A holder for a heap-allocated 0x25-byte id string (see AI_Massive_MakeUniqueId_82A9EE90); the pointer is the first member.
extern void (*g_f82BA37F0)(void* p);          // SDK free hook
extern void* (*g_f82BA37F4)(unsigned nSize);  // SDK allocator hook
extern void* memset(void*, int, unsigned);
extern void* sub_82AB6918(void* pDst, const void* pSrc, unsigned nSize); // memcpy

// retail 82A9EA80 - PROVISIONAL name: free the id buffer
void AI_CMassiveUniqueId_Free_82A9EA80(int* pThis)
{
    if (*pThis != 0)
    {
        g_f82BA37F0((void*)*pThis);
        *pThis = 0;
    }
}

// retail 82A9EAD0 - PROVISIONAL name: replace the id with a copy of pSrc (0x25 bytes)
void AI_CMassiveUniqueId_Set_82A9EAD0(int* pThis, const void* pSrc)
{
    AI_CMassiveUniqueId_Free_82A9EA80(pThis);
    *pThis = (int)g_f82BA37F4(0x25);
    if (*pThis != 0)
    {
        memset((void*)*pThis, 0, 0x25);
        sub_82AB6918((void*)*pThis, pSrc, 0x25);
    }
}

// retail 82A9EDC8 - PROVISIONAL name: scalar deleting destructor
int* AI_CMassiveUniqueId_DeletingDtor_82A9EDC8(int* pThis, unsigned nFlags)
{
    AI_CMassiveUniqueId_Free_82A9EA80(pThis);
    if ((nFlags & 1) != 0 && pThis != 0)
        g_f82BA37F0(pThis);
    return pThis;
}

extern int sub_82929518(void* pXnAddr);   // XNetGetTitleXnAddr
extern int sub_82ABD620(char* pBuf, int nSize, const char* pFmt, ...); // _snprintf

// retail 82A9EC38 - PROVISIONAL name: allocate and format the console MAC address ("%02X:..." into 0x12 bytes) into *ppOut
void AI_Massive_FormatMacAddress_82A9EC38(char** ppOut)
{
    unsigned char xnAddr[0x24];
    if (sub_82929518(xnAddr) >= 0)
    {
        *ppOut = (char*)g_f82BA37F4(0x12);
        if (*ppOut != 0)
        {
            memset(*ppOut, 0, 0x12);
            // XNADDR::abEnet at +0x0A
            sub_82ABD620(*ppOut, 0x11, "%02X:%02X:%02X:%02X:%02X:%02X", xnAddr[0x0A], xnAddr[0x0B], xnAddr[0x0C], xnAddr[0x0D], xnAddr[0x0E], xnAddr[0x0F]);
        }
    }
}

extern int* g_f82D2B2C0;   // PROVISIONAL: lazily allocated 4-byte state used by the id generator

// retail 82A9EE28 - PROVISIONAL name: lazily allocate the id generator state
void AI_Massive_EnsureIdState_82A9EE28()
{
    if (g_f82D2B2C0 == 0)
    {
        g_f82D2B2C0 = (int*)g_f82BA37F4(4);
        if (g_f82D2B2C0 == 0)
            g_f82D2B2C0 = 0;
        else
            *g_f82D2B2C0 = 0;
    }
}

// retail 82A9EF20 - PROVISIONAL name: destroy the id generator state
int AI_Massive_FreeIdState_82A9EF20()
{
    if (g_f82D2B2C0 != 0)
    {
        AI_CMassiveUniqueId_DeletingDtor_82A9EDC8(g_f82D2B2C0, 1);
        g_f82D2B2C0 = 0;
    }
    return 1;
}
