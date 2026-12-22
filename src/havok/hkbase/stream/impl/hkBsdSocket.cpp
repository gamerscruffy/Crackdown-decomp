// .\stream\impl\hkBsdSocket.cpp
#include <xtl.h>

extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag); // retail 8294EF80 (hkOstream over a buffer)
extern void sub_8294ED58(void* pStream, const char* pText);                    // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                       // retail 8294F000 (hkOstream destructor)
extern void** g_pUnknown82D1AF94;                                              // retail 82D1AF94: the Havok error handler

// retail 82AAAEA0 - PROVISIONAL name: one-time XNet/Winsock startup (security bypass), reporting a failed WSAStartup
void hkBsdSocket_InitNetwork_82AAAEA0()
{
    static bool s_bInitialised = false;
    if (!s_bInitialised)
    {
        XNetStartupParams xnsp;
        memset(&xnsp, 0, sizeof(xnsp));
        xnsp.cfgSizeOfStruct = sizeof(xnsp);
        xnsp.cfgFlags = XNET_STARTUP_BYPASS_SECURITY;
        XNetStartup(&xnsp);
        WSADATA wsaData;
        if (WSAStartup(0x202, &wsaData) == -1)
        {
            char szBuffer[0x200];
            char stream[0x18];
            sub_8294EF80(stream, szBuffer, 0x200, true);
            sub_8294ED58(stream, "(Windows)WSAStartup failed with error!");
            ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
                g_pUnknown82D1AF94, 3, 0x321825F8, szBuffer, ".\\stream\\impl\\hkBsdSocket.cpp", 0x41);
            sub_8294F000(stream);
        }
        s_bInitialised = true;
    }
}

extern void** g_pUnknown82D1AF94;                  // retail 82D1AF94: the Havok error handler
extern void sub_8294E030(void* pDest, int nValue, int nSize); // retail 8294E030: memset
extern int sub_829297A0(const char* pHost);        // retail 829297A0: dotted address -> in_addr
extern int sub_82AAACA8(char* pThis);              // retail 82AAACA8: creates the socket
extern int sub_829296B8(int nSocket, void* pAddr, int nLen); // retail 829296B8: connect

// retail 82AAB018 - PROVISIONAL name: connects to pHost:nPort; returns 1 on failure, 0 on success
int hkBsdSocket_Connect_82AAB018(char* pThis, const char* pHost, int nPort)
{
    char addr[0x10];
    sub_8294E030(addr, 0, 0x10);
    *(short*)(addr + 0) = 2;
    *(short*)(addr + 2) = (short)nPort;
    if ((unsigned)((int)(signed char)pHost[0] - 0x30) < 10)
    {
        *(int*)(addr + 4) = sub_829297A0(pHost);
    }
    else
    {
        char szBuffer[0x200];
        char stream[0x18];
        sub_8294EF80(stream, szBuffer, 0x200, true);
        sub_8294ED58(stream, "Hostname lookup not supported on xbox");
        ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
            g_pUnknown82D1AF94, 3, 0, szBuffer, ".\\stream\\impl\\hkBsdSocket.cpp", 0xB6);
        sub_8294F000(stream);
    }
    if (*(int*)(pThis + 0x20) == -1 && sub_82AAACA8(pThis) != 0)
        return 1;
    if (sub_829296B8(*(int*)(pThis + 0x20), addr, 0x10) == -1)
    {
        ((void (*)(void*))(*(void***)pThis)[0xC / 4])(pThis);
        return 1;
    }
    return 0;
}
