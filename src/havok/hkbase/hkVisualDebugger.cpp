// .\hkVisualDebugger.cpp
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag); // retail 8294EF80 (hkOstream over a buffer)
extern void* sub_8294ED58(void* pStream, const char* pText);                   // retail 8294ED58 (stream write)
extern void* sub_8294ED90(void* pStream, int nValue);                          // retail 8294ED90 (stream write int)
extern void sub_8294F000(void* pStream);                                       // retail 8294F000 (hkOstream destructor)
extern void** g_pUnknown82D1AF94;                                              // retail 82D1AF94: the Havok error handler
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

extern void sub_829F1D68(void* pThis, int nIndex);                // retail 829F1D68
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
        sub_829F1D68(pThis, i);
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

extern long long sub_82950088();                                               // retail 82950088: timer ticks
extern void sub_829F2B10(void* pThis, int pClient, int pAddr, int pPort);      // retail 829F2B10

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
            sub_829F2B10(pThis, pClient, pClient + 8, pClient + 0x14);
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
