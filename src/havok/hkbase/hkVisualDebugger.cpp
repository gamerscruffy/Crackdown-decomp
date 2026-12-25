// .\hkVisualDebugger.cpp
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag); // retail 8294EF80 (hkOstream over a buffer)
extern void* sub_8294ED58(void* pStream, const char* pText);                   // retail 8294ED58 (stream write)
extern void* sub_8294ED90(void* pStream, int nValue);                          // retail 8294ED90 (stream write int)
extern void sub_8294F000(void* pStream);                                       // retail 8294F000 (hkOstream destructor)
extern void** g_pUnknown82D1AF94;                                              // retail 82D1AF94: the Havok error handler
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern void* sub_8294E750(cThreadPool* pPool, unsigned nSize, int nType);              // retail 8294E750 (pool alloc)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void Grow_8294EB50(void* pArray, int nElemSize);                                // retail 8294EB50 (hkArray reserve one more)
extern void sub_8294EAC8(void* pArray, int nCapacity, int nElemSize);                  // retail 8294EAC8 (hkArray reserve)
extern void** g_pUnknown82D1AEE8;                                                      // retail 82D1AEE8: the Havok allocator (vslot 4 alloc(size, type))
extern int sub_8294DFF8(const char* pText);                                            // retail 8294DFF8 (strlen)
extern char* sub_8294E0E8(int nLength);                                                // retail 8294E0E8 (allocates a counted string buffer)
extern void sub_8294E020(void* pDst, const void* pSrc, int nSize);                     // retail 8294E020 (memcpy)
extern int g_nUnknown82D1AEEC[];                                                       // retail 82D1AEEC (shared empty counted string: count at +8, characters at +0xC)
extern void sub_82953410(void* pStream, int nValue);                                   // retail 82953410
extern void sub_82953108(void* pStream, int nValue);                                   // retail 82953108
extern void SendFloat(void* pStream, float fValue);                                    // retail 82953470
extern void* sub_82953E70(void* pStream);                                              // retail 82953E70
extern long long sub_82950088();                                                       // retail 82950088: timer ticks
extern long long sub_829500A0();                                                       // retail 829500A0
extern void sub_82950060(long long nA, long long nB);                                  // retail 82950060
extern void sub_829F1B88(void* pString, int nFlags);                                   // retail 829F1B88 (hkStringPtr deleting destructor)
extern void sub_829FA8B8(void* pPort);                                                 // retail 829FA8B8
extern void* sub_829FA328(void* pObj, void* pContexts, int pAddr, int pPort);          // retail 829FA328 (client connection constructor)
extern void sub_829FA7E0(void* pClient);                                               // retail 829FA7E0
extern void SL_829F9EF0();                                                             // retail 829F9EF0
extern char Vtbl_82052664[];                                                           // retail 82052664 (hkVisualDebugger vtable)
extern char Vtbl_820E5958[];                                                           // retail 820E5958 (base vtable the destructor leaves behind)
extern const float g_fUnknown82000A94;                                                 // retail 82000A94

static __forceinline void hkVisualDebugger_Release(char* pObj)
{
    if (pObj != 0 && *(unsigned short*)(pObj + 4) != 0)
    {
        short nCount = (short)(*(short*)(pObj + 6) - 1);
        *(short*)(pObj + 6) = nCount;
        if (nCount == 0)
            ((void (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
    }
}

static __forceinline void hkVisualDebugger_FreeArray(char* pArray, int nElemShift)
{
    unsigned nCap = *(unsigned*)(pArray + 8);
    if ((nCap & 0x80000000) == 0)
        sub_8294E7F0(t_pThreadPool, *(void**)pArray, nCap << nElemShift, 0x14);
}
extern void* (*g_pfnUnknown82BA3938)();                                        // retail 82BA3938: creates the socket server (82AAAA00)

// retail 829F1C08 - PROVISIONAL name: creates the visual debugger's socket server on nPort (one allowed) and logs the outcome
void hkVisualDebugger_CreateServer_829F1C08(char* pThis, int nPort)
{
    char szBuffer[0x200];
    char stream[0x18];
    int nLine;
    if (*(void**)(pThis + 8) == 0)
    {
        void** pServer = (void**)g_pfnUnknown82BA3938();
        *(void***)(pThis + 8) = pServer;
        if (pServer == 0)
        {
            sub_8294EF80(stream, szBuffer, 0x200, true);
            sub_8294ED58(stream, "Server could not be created, please check that you platform supports sockets with the hkBase library");
            nLine = 0x6E;
        }
        else
        {
            ((void (*)(void*, int))(*(void***)pServer)[0x1C / 4])(pServer, nPort);
            sub_8294EF80(stream, szBuffer, 0x200, true);
            void* p = sub_8294ED58(stream, "Server created and will poll for new client(s) on port ");
            p = sub_8294ED90(p, nPort);
            sub_8294ED58(p, " every frame");
            nLine = 0x6A;
        }
    }
    else
    {
        sub_8294EF80(stream, szBuffer, 0x200, true);
        sub_8294ED58(stream, "Server has already been created, only one server allowed per visual debugger instance");
        nLine = 0x73;
    }
    ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
        g_pUnknown82D1AF94, 0, -1, szBuffer, ".\\hkVisualDebugger.cpp", nLine);
    sub_8294F000(stream);
}

// retail 829F1D68 - PROVISIONAL name: removes the client entry at nIndex ({connection, client} pair array at this+0xC) releasing both references
void hkVisualDebugger_RemoveClient_829F1D68(char* pThis, int nIndex)
{
    char* pArray = pThis + 0xC;
    char* pEntry = *(char**)pArray + nIndex * 8;
    hkVisualDebugger_Release(*(char**)(pEntry + 4));
    hkVisualDebugger_Release(*(char**)pEntry);
    int nLast = *(int*)(pArray + 4) - 1;
    char* pData = *(char**)pArray;
    *(int*)(pArray + 4) = nLast;
    char* pSrc = pData + nLast * 8;
    *(int*)(pData + nIndex * 8) = *(int*)pSrc;
    *(int*)(pData + nIndex * 8 + 4) = *(int*)(pSrc + 4);
}

// retail 829F1E38 - PROVISIONAL name: if the connection of client nIndex is still alive (vslot 2 returns a non-zero flag), writes a command
// (5, 0, fValue) into the client's stream and flushes it (vslot 4 of the stream's sender)
void hkVisualDebugger_SendClientFloat_829F1E38(char* pThis, int nIndex, float fValue)
{
    char* pEntry = *(char**)(pThis + 0xC) + nIndex * 8;
    void* pConnection = *(void**)pEntry;
    if (pConnection != 0)
    {
        char aResult[4];
        char* pAlive = ((char* (*)(void*, char*))(*(void***)pConnection)[8 / 4])(pConnection, aResult);
        if (*pAlive != 0)
        {
            void* pStream = *(void**)(*(char**)(pEntry + 4) + 0x18);
            sub_82953410(pStream, 5);
            sub_82953108(pStream, 0);
            SendFloat(pStream, fValue);
            void* pSender = sub_82953E70(pStream);
            ((void (*)(void*))(*(void***)pSender)[0x10 / 4])(pSender);
        }
    }
}

// retail 829F1EF8 - PROVISIONAL name: per-frame client service; (re)starts the frame timer, then for every client from last to first updates
// it (vslot 5 of the client's sub-object, then SendClientFloat) or, when its connection died, logs "Client has died" and removes it
void hkVisualDebugger_ServiceClients_829F1EF8(char* pThis, float fTime)
{
    if (pThis[0x58] != 0)
    {
        char* pTimer = pThis + 0x60;
        long long nNow = sub_829500A0();
        long long nElapsed = *(long long*)(pTimer + 8);
        if (pTimer[0x20] != 0)
            nElapsed = (sub_82950088() - *(long long*)pTimer) + nElapsed;
        sub_82950060(nElapsed, nNow);
        pTimer[0x20] = 0;
        long long nTicks = sub_82950088();
        *(long long*)(pTimer + 8) = (*(long long*)(pTimer + 8) - *(long long*)pTimer) + nTicks;
        *(long long*)(pTimer + 0x18) = (*(long long*)(pTimer + 0x18) - *(long long*)(pTimer + 0x10)) + nTicks;
        *(int*)(pTimer + 0x24) = *(int*)(pTimer + 0x24) + 1;
    }
    pThis[0x58] = 1;
    ((void (*)(void*))(*(void***)pThis)[0xC / 4])(pThis);
    for (int i = *(int*)(pThis + 0x10) - 1; i >= 0; --i)
    {
        char* pEntry = *(char**)(pThis + 0xC) + i * 8;
        void* pConnection = *(void**)pEntry;
        bool bDead = true;
        if (pConnection != 0)
        {
            char aResult[4];
            if (*((char* (*)(void*, char*))(*(void***)pConnection)[8 / 4])(pConnection, aResult) != 0)
            {
                void* pSub = *(char**)(pEntry + 4) + 0xC;
                ((void (*)(void*, float))(*(void***)pSub)[0x14 / 4])(pSub, fTime);
                hkVisualDebugger_SendClientFloat_829F1E38(pThis, i, fTime);
                pConnection = *(void**)pEntry;
                if (pConnection != 0)
                {
                    char aResult2[4];
                    if (*((char* (*)(void*, char*))(*(void***)pConnection)[8 / 4])(pConnection, aResult2) != 0)
                        bDead = false;
                }
            }
        }
        if (bDead)
        {
            char szBuffer[0x200];
            char stream[0x18];
            sub_8294EF80(stream, szBuffer, 0x200, true);
            sub_8294ED58(stream, "Client has died, cleaning up (host name not available at present)");
            ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
                g_pUnknown82D1AF94, 0, -1, szBuffer, ".\\hkVisualDebugger.cpp", 0xF6);
            sub_8294F000(stream);
            hkVisualDebugger_RemoveClient_829F1D68(pThis, i);
        }
    }
    if (pThis[0x58] != 0)
    {
        *(long long*)(pThis + 0x60) = 0;
        *(long long*)(pThis + 0x68) = 0;
        *(long long*)(pThis + 0x70) = 0;
        *(long long*)(pThis + 0x78) = 0;
        pThis[0x80] = 0;
        *(int*)(pThis + 0x84) = 0;
        pThis[0x80] = 1;
        long long nStart = sub_82950088();
        *(long long*)(pThis + 0x60) = nStart;
        *(long long*)(pThis + 0x70) = nStart;
    }
}

// retail 829F2160 - PROVISIONAL name: removes the {a, b} entry whose first word is nKey (pair array at this+0x24, swap with last) and then
// calls every registered callback (fn array this+0x30, user data this+0x3C) as fn(nKey, 0, false, userData)
void hkVisualDebugger_RemoveRegisteredEntry_829F2160(char* pThis, int nKey)
{
    int nCount = *(int*)(pThis + 0x28);
    int nIndex = 0;
    for (; nIndex < nCount; nIndex++)
    {
        if (*(int*)(*(char**)(pThis + 0x24) + nIndex * 8) == nKey)
            break;
    }
    if (nIndex < nCount)
    {
        char* pArray = pThis + 0x24;
        char* pData = *(char**)pArray;
        int nLast = *(int*)(pArray + 4) - 1;
        char* pSlot = pData + nIndex * 8;
        char* pLast = pData + nLast * 8;
        *(int*)(pArray + 4) = nLast;
        *(int*)pSlot = *(int*)pLast;
        *(int*)(pSlot + 4) = *(int*)(pLast + 4);
        for (int i = 0; i < *(int*)(pThis + 0x34); i++)
        {
            char bFlag = 0;
            ((void (*)(int, int, char, int))(*(void***)(pThis + 0x30))[i])(nKey, 0, bFlag, (*(int**)(pThis + 0x3C))[i]);
        }
    }
}

// retail 829F2238 - PROVISIONAL name: removes callback pfn from the callback array (this+0x30) and its user data (this+0x3C), swapping with the last
void hkVisualDebugger_RemoveCallback_829F2238(char* pThis, void* pfn)
{
    char* pFns = pThis + 0x30;
    int nCount = *(int*)(pFns + 4);
    int nIndex = 0;
    for (; nIndex < nCount; nIndex++)
    {
        if ((*(void***)pFns)[nIndex] == pfn)
            break;
    }
    if (nIndex >= nCount)
        nIndex = -1;
    if (nIndex < 0)
        return;
    int nLast = *(int*)(pFns + 4) - 1;
    char* pData = *(char**)pFns;
    *(int*)(pFns + 4) = nLast;
    *(int*)(pData + nIndex * 4) = *(int*)(pData + nLast * 4);
    char* pUser = pThis + 0x3C;
    int nLastUser = *(int*)(pUser + 4) - 1;
    char* pUserData = *(char**)pUser;
    *(int*)(pUser + 4) = nLastUser;
    *(int*)(pUserData + nIndex * 4) = *(int*)(pUserData + nLastUser * 4);
}

extern const float g_fUnknown820525EC;                            // retail 820525EC
extern const char g_szUnknown820525F0[];                          // retail 820525F0 (timer/section name, text not recovered)

// retail 829F22C0 - PROVISIONAL name: closes every client (last to first), then deletes the server and logs each step
void hkVisualDebugger_Shutdown_829F22C0(char* pThis)
{
    ((void (*)(void*, int, const char*))(*(void***)g_pUnknown82D1AF94)[0x18 / 4])(g_pUnknown82D1AF94, 0x1293ADEF, g_szUnknown820525F0);
    char szBuffer[0x200];
    char stream[0x18];
    for (int i = *(int*)(pThis + 0x10) - 1; i >= 0; --i)
    {
        char* pClient = *(char**)(*(char**)(pThis + 0xC) + i * 8 + 4);
        void* pSub = pClient + 0xC;
        ((void (*)(void*, float))(*(void***)pSub)[0x14 / 4])(pSub, g_fUnknown820525EC);
        hkVisualDebugger_RemoveClient_829F1D68(pThis, i);
        sub_8294EF80(stream, szBuffer, 0x200, true);
        sub_8294ED58(stream, "Client deleted.");
        ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
            g_pUnknown82D1AF94, 0, -1, szBuffer, ".\\hkVisualDebugger.cpp", 0x56);
        sub_8294F000(stream);
    }
    void** pServer = *(void***)(pThis + 8);
    if (pServer != 0)
    {
        ((void (*)(void*, int))(*(void***)pServer)[0])(pServer, 1);
        *(void**)(pThis + 8) = 0;
        sub_8294EF80(stream, szBuffer, 0x200, true);
        sub_8294ED58(stream, "Server deleted.");
        ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
            g_pUnknown82D1AF94, 0, -1, szBuffer, ".\\hkVisualDebugger.cpp", 0x5D);
        sub_8294F000(stream);
    }
    ((void (*)(void*))(*(void***)g_pUnknown82D1AF94)[0x1C / 4])(g_pUnknown82D1AF94);
}

// retail 829F2460 - PROVISIONAL name: appends a counted copy of the string pName to the default-process name array (this+0x4C)
void hkVisualDebugger_AddDefaultProcess_829F2460(char* pThis, const char* pName)
{
    char** pString = (char**)((void* (*)(void*, int, int))(*(void***)g_pUnknown82D1AEE8)[0x10 / 4])(g_pUnknown82D1AEE8, 4, 0x13);
    if (pString != 0)
    {
        if (pName != 0)
        {
            int nLength = sub_8294DFF8(pName);
            char* pBuffer = sub_8294E0E8(nLength);
            *pString = pBuffer + 0xC;
            sub_8294E020(pBuffer + 0xC, pName, nLength + 1);
        }
        else
        {
            g_nUnknown82D1AEEC[2] = g_nUnknown82D1AEEC[2] + 1;
            *pString = (char*)g_nUnknown82D1AEEC + 0xC;
        }
    }
    char* pArray = pThis + 0x4C;
    if (*(int*)(pArray + 4) == (*(int*)(pArray + 8) & 0x3FFFFFFF))
        Grow_8294EB50(pArray, 4);
    (*(char***)pArray)[*(int*)(pArray + 4)] = (char*)pString;
    *(int*)(pArray + 4) = *(int*)(pArray + 4) + 1;
}

// retail 829F2538 - PROVISIONAL name: appends the pair {nKey, nValue} to the pair array (this+0x24) and then calls every registered callback
// (fn array this+0x30, user data this+0x3C) as fn(nKey, nValue, true, userData)
void hkVisualDebugger_AddRegisteredEntry_829F2538(char* pThis, int nKey, int nValue)
{
    char* pArray = pThis + 0x24;
    if (*(int*)(pArray + 4) == (*(int*)(pArray + 8) & 0x3FFFFFFF))
        Grow_8294EB50(pArray, 8);
    int nCount = *(int*)(pArray + 4);
    char* pSlot = *(char**)pArray + nCount * 8;
    *(int*)(pArray + 4) = nCount + 1;
    *(int*)pSlot = nKey;
    *(int*)(pSlot + 4) = nValue;
    for (int i = 0; i < *(int*)(pThis + 0x34); i++)
    {
        char bFlag = 1;
        ((void (*)(int, int, char, int))(*(void***)(pThis + 0x30))[i])(nKey, nValue, bFlag, (*(int**)(pThis + 0x3C))[i]);
    }
}

// retail 829F25F8 - PROVISIONAL name: registers a callback pfn and its user data (parallel arrays at this+0x30 / this+0x3C)
void hkVisualDebugger_AddCallback_829F25F8(char* pThis, int pfn, int nUserData)
{
    char* pFns = pThis + 0x30;
    if (*(int*)(pFns + 4) == (*(int*)(pFns + 8) & 0x3FFFFFFF))
        Grow_8294EB50(pFns, 4);
    (*(int**)pFns)[*(int*)(pFns + 4)] = pfn;
    *(int*)(pFns + 4) = *(int*)(pFns + 4) + 1;
    char* pUser = pThis + 0x3C;
    if (*(int*)(pUser + 4) == (*(int*)(pUser + 8) & 0x3FFFFFFF))
        Grow_8294EB50(pUser, 4);
    (*(int**)pUser)[*(int*)(pUser + 4)] = nUserData;
    *(int*)(pUser + 4) = *(int*)(pUser + 4) + 1;
}

// retail 829F2698 - PROVISIONAL name: hkVisualDebugger constructor (contexts array copied to this+0x18, each context told about the debugger via
// vslot 2; creates the default processes "DebugDisplay", "Shapes", "MousePicking"; pFactory (refcounted) stored at this+0x48)
void hkVisualDebugger_ctor_829F2698(char* pThis, char* pContexts, char* pFactory)
{
    *(void**)pThis = Vtbl_82052664;
    *(int*)(pThis + 8) = 0;
    *(short*)(pThis + 6) = 1;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0x80000000;
    char* pDst = pThis + 0x18;
    *(int*)pDst = 0;
    *(int*)(pDst + 4) = 0;
    *(int*)(pDst + 8) = 0x80000000;
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x28) = 0;
    *(int*)(pThis + 0x2C) = 0x80000000;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0x80000000;
    *(int*)(pThis + 0x3C) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0x80000000;
    *(char**)(pThis + 0x48) = pFactory;
    *(int*)(pThis + 0x4C) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x54) = 0x80000000;
    pThis[0x58] = 0;
    *(const char**)(pThis + 0x88) = "Frame Timer";
    *(long long*)(pThis + 0x60) = 0;
    *(long long*)(pThis + 0x68) = 0;
    *(long long*)(pThis + 0x70) = 0;
    *(long long*)(pThis + 0x78) = 0;
    pThis[0x80] = 0;
    *(int*)(pThis + 0x84) = 0;
    unsigned nWord = *(unsigned*)(pDst + 8);
    int nNeeded = *(int*)(pContexts + 4);
    int nCap = (int)(nWord & 0x3FFFFFFF);
    if (nCap < nNeeded)
    {
        if ((nWord & 0x80000000) == 0)
            sub_8294E7F0(t_pThreadPool, *(void**)pDst, nCap << 2, 0x14);
        *(void**)pDst = sub_8294E750(t_pThreadPool, *(int*)(pContexts + 4) << 2, 0x14);
        *(unsigned*)(pDst + 8) = (*(unsigned*)(pDst + 8) & 0x40000000) | (unsigned)*(int*)(pContexts + 4);
    }
    int nCount = *(int*)(pContexts + 4);
    int* pCopy = *(int**)pDst;
    *(int*)(pDst + 4) = nCount;
    if (nCount > 0)
    {
        int* pSrc = *(int**)pContexts;
        for (int k = 0; k < nCount; k++)
            pCopy[k] = pSrc[k];
    }
    for (int i = 0; i < *(int*)(pThis + 0x1C); i++)
    {
        void* pContext = (*(void***)pDst)[i];
        ((void (*)(void*, void*))(*(void***)pContext)[8 / 4])(pContext, pThis);
    }
    ((void (*)(void*, int, const char*))(*(void***)g_pUnknown82D1AF94)[0x18 / 4])(g_pUnknown82D1AF94, 0x1293ADEF, "Visual Debugger");
    char szBuffer[0x200];
    char stream[0x18];
    sub_8294EF80(stream, szBuffer, 0x200, true);
    sub_8294ED58(stream, "VDB Server instance has been created");
    ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
        g_pUnknown82D1AF94, 0, -1, szBuffer, ".\\hkVisualDebugger.cpp", 0x26);
    sub_8294F000(stream);
    SL_829F9EF0();
    hkVisualDebugger_AddDefaultProcess_829F2460(pThis, "DebugDisplay");
    hkVisualDebugger_AddDefaultProcess_829F2460(pThis, "Shapes");
    hkVisualDebugger_AddDefaultProcess_829F2460(pThis, "MousePicking");
    char* pRef = *(char**)(pThis + 0x48);
    if (pRef != 0 && *(unsigned short*)(pRef + 4) != 0)
        *(short*)(pRef + 6) = (short)(*(short*)(pRef + 6) + 1);
    ((void (*)(void*))(*(void***)g_pUnknown82D1AF94)[0x1C / 4])(g_pUnknown82D1AF94);
}

// retail 829F2920 - PROVISIONAL name: hkVisualDebugger destructor (Shutdown, tells every context via vslot 2 with null, deletes the default
// process names, releases the factory and frees the six arrays)
void hkVisualDebugger_dtor_829F2920(char* pThis)
{
    *(void**)pThis = Vtbl_82052664;
    hkVisualDebugger_Shutdown_829F22C0(pThis);
    for (int i = 0; i < *(int*)(pThis + 0x1C); i++)
    {
        void* pContext = (*(void***)(pThis + 0x18))[i];
        ((void (*)(void*, int))(*(void***)pContext)[8 / 4])(pContext, 0);
    }
    for (int i = 0; i < *(int*)(pThis + 0x50); i++)
    {
        char* pName = (*(char***)(pThis + 0x4C))[i];
        if (pName != 0)
            sub_829F1B88(pName, 1);
    }
    *(int*)(pThis + 0x50) = 0;
    hkVisualDebugger_Release(*(char**)(pThis + 0x48));
    hkVisualDebugger_FreeArray(pThis + 0x4C, 2);
    hkVisualDebugger_FreeArray(pThis + 0x3C, 2);
    hkVisualDebugger_FreeArray(pThis + 0x30, 2);
    hkVisualDebugger_FreeArray(pThis + 0x24, 3);
    hkVisualDebugger_FreeArray(pThis + 0x18, 2);
    hkVisualDebugger_FreeArray(pThis + 0xC, 3);
    *(void**)pThis = Vtbl_820E5958;
}

// retail 829F2B10 - PROVISIONAL name: adds a client for the accepted socket pSocket (host pAddr / port pPort): appends {pSocket, new client
// connection} to the client array (this+0xC), subscribes it to every default process by name (vslot 2 -> vslot 4 when found) and
// sends it the initial float command
void hkVisualDebugger_AddClient_829F2B10(char* pThis, int pSocket, int pAddr, int pPort)
{
    if (pPort != 0)
        sub_829FA8B8((void*)pPort);
    char* pArray = pThis + 0xC;
    int nOld = *(int*)(pArray + 4);
    int nNew = nOld + 1;
    int nCap = *(int*)(pArray + 8) & 0x3FFFFFFF;
    if (nCap < nNew)
    {
        int nWant = nCap << 1;
        if (nNew >= nWant)
            nWant = nNew;
        sub_8294EAC8(pArray, nWant, 8);
    }
    char* pEntry = *(char**)pArray + nOld * 8;
    *(int*)(pArray + 4) = nNew;
    *(int*)pEntry = pSocket;
    char* pObj = (char*)((void* (*)(void*, int, int))(*(void***)g_pUnknown82D1AEE8)[0x10 / 4])(g_pUnknown82D1AEE8, 0x50, 0x32);
    *(short*)(pObj + 4) = 0x50;
    *(void**)(pEntry + 4) = sub_829FA328(pObj, pThis + 0x18, pAddr, pPort);
    sub_829FA7E0(*(void**)(pEntry + 4));
    for (int i = 0; i < *(int*)(pThis + 0x50); i++)
    {
        char* pSub = *(char**)(pEntry + 4) + 8;
        int nResult = ((int (*)(void*, int))(*(void***)pSub)[8 / 4])(pSub, **(int**)(*(char**)(pThis + 0x4C) + i * 4));
        if (nResult >= 0)
        {
            pSub = *(char**)(pEntry + 4) + 8;
            ((void (*)(void*, int))(*(void***)pSub)[0x10 / 4])(pSub, nResult);
        }
    }
    hkVisualDebugger_SendClientFloat_829F1E38(pThis, *(int*)(pThis + 0x10) - 1, g_fUnknown82000A94);
}


// retail 829F2C58 - PROVISIONAL name: per-frame update; polls the server for a new client and restarts the frame timer
void hkVisualDebugger_Step_829F2C58(char* pThis)
{
    if (pThis[0x58] != 0 && pThis[0x80] != 0)
    {
        pThis[0x80] = 0;
        long long nNow = sub_82950088();
        *(long long*)(pThis + 0x68) = (*(long long*)(pThis + 0x68) - *(long long*)(pThis + 0x60)) + nNow;
        *(long long*)(pThis + 0x78) = (*(long long*)(pThis + 0x78) - *(long long*)(pThis + 0x70)) + nNow;
        *(int*)(pThis + 0x84) = *(int*)(pThis + 0x84) + 1;
    }
    if (*(void***)(pThis + 8) != 0)
    {
        void** pServer = *(void***)(pThis + 8);
        int pClient = (int)((int (*)(void*))(*(void***)pServer)[0x24 / 4])(pServer);
        if (pClient != 0)
        {
            char szBuffer[0x200];
            char stream[0x18];
            sub_8294EF80(stream, szBuffer, 0x200, true);
            sub_8294ED58(stream, "A new network client has been received (host name not availibe at present)");
            ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
                g_pUnknown82D1AF94, 0, -1, szBuffer, ".\\hkVisualDebugger.cpp", 0xBF);
            sub_8294F000(stream);
            hkVisualDebugger_AddClient_829F2B10(pThis, pClient, pClient + 8, pClient + 0x14);
        }
    }
    if (pThis[0x58] != 0)
    {
        pThis[0x80] = 1;
        long long nNow = sub_82950088();
        *(long long*)(pThis + 0x60) = nNow;
        *(long long*)(pThis + 0x70) = nNow;
    }
}
