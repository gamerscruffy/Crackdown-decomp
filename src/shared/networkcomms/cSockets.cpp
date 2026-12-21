// cSockets.cpp - z:\rtw\depts\prog\libraries\shared\networkcomms\cSockets.cpp
// Raw-offset pass; names are PROVISIONAL.
#include <xtl.h>
#include <winsockx.h>
#include <string.h>
#include "fundamental/Memory.h"
#include <new>

extern "C" unsigned long __stdcall GetTickCount();
extern void sub_82B672E4(void* pLock); // retail 82B672E4

// retail 82460370: connection constructor
char* sub_82460370(void* pMem)
{
    char* p = (char*)pMem;
    *p = 0;
    *(int*)(p + 0x50070) = 0;
    *(int*)(p + 0x28010) = 0;
    *(int*)(p + 0x8) = -1;
    *(int*)(p + 0xC) = -1;
    p[1] = 0;
    p[2] = 0;
    p[4] = 0;
    *(int*)(p + 0x50014) = 0;
    *(short*)(p + 0x5001C) = 0;
    *(int*)(p + 0x50018) = 0;
    *(int*)(p + 0x50020) = 0;
    *(unsigned long*)(p + 0x50024) = GetTickCount();
    sub_82B672E4(p + 0x50028);
    sub_82B672E4(p + 0x50044);
    p[3] = 0;
    return p;
}
extern int sub_829295E0(int nFamily, int nType, int nProtocol);    // retail 829295E0 (socket)
extern int sub_82929618(int nSocket, long nCmd, unsigned long* p); // retail 82929618 (ioctlsocket)
extern int sub_829296A0(int nSocket, const void* pAddr, int nLen); // retail 829296A0 (bind)
extern int sub_829296B8(int nSocket, const void* pAddr, int nLen); // retail 829296B8 (connect)
extern int sub_829297A8();                                         // retail 829297A8 (last error)
extern int g_n82C62484;                                            // retail 82C62484

// retail 82462590: opens a non-blocking TCP socket bound to port 1000 and starts connecting.
int sub_82462590(char* pSockets, const char* pProtocol)
{
    struct sAddr
    {
        unsigned short m_nFamily;
        unsigned short m_nPort;
        unsigned int m_nAddr;
        char m_Zero[8];
    };
    int nSocket = sub_829295E0(2, 1, 6);
    if (nSocket == -1)
        return -1;
    sAddr addr;
    addr.m_nFamily = 2;
    addr.m_nAddr = 0;
    addr.m_nPort = 1000;
    unsigned long nNonBlocking = 1;
    if (sub_82929618(nSocket, 0x8004667E, &nNonBlocking) == -1)
        return -1;
    if (sub_829296A0(nSocket, &addr, 0x10) == -1)
        return -1;
    *(unsigned short*)(pSockets + 0x9E) = 0x3EA;
    if (sub_829296B8(nSocket, pSockets + 0x9C, 0x10) == -1 && sub_829297A8() != 0x2733)
        return g_n82C62484;
    return nSocket;
}
extern int sub_82462318(char* pSockets, int nArg);
extern unsigned int g_uSocketFailed_82C62484; // result code

// retail 82462318 - PROVISIONAL name: opens a VDP socket bound to nPort; returns the socket, -1 if none, or the failure code if bind fails.
int cSockets_OpenVdpSocket_82462318(char* pSockets, int nPort)
{
    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0xFE);
    if (s == INVALID_SOCKET)
        return -1;
    addr.sin_port = (u_short)nPort;
    if (bind(s, (const sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
        return g_uSocketFailed_82C62484;
    return (int)s;
}
extern unsigned int g_uSocketOk_8308DE8C;     // result code

// 82462228 - PROVISIONAL name: creates the TCP connection object and stores it at +0x88.
unsigned int* cSockets_OpenTcp_82462228(unsigned int* pOut, char* pThis)
{
    void* pMem = operator new(0x50074, (eMemType)0x3d, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcomms\\cSockets.cpp", 0x4af);
    char* pConn = pMem ? sub_82460370(pMem) : 0;
    int nSocket = sub_82462590(pThis, "tcp");
    if (nSocket != -1)
    {
        *(int*)(pConn + 8) = nSocket;
        int n = cSockets_OpenVdpSocket_82462318(pThis, 1000);
        if (n != -1)
        {
            *(int*)(pConn + 0xc) = n;
            pConn[4] = 1;
            *(unsigned short*)(pThis + 0x9e) = 1000;
            *(int*)(pConn + 0x50060) = *(int*)(pThis + 0x9c);
            *(int*)(pConn + 0x50064) = *(int*)(pThis + 0xa0);
            *(int*)(pConn + 0x50068) = *(int*)(pThis + 0xa4);
            *(int*)(pConn + 0x5006c) = *(int*)(pThis + 0xa8);
            pConn[1] = 1;
            *(char**)(pThis + 0x88) = pConn;
            *pOut = g_uSocketOk_8308DE8C;
            return pOut;
        }
    }
    *pOut = g_uSocketFailed_82C62484;
    return pOut;
}

extern char* g_pSockets_82DE3E98;  // 82DE3E98
extern void* g_pUnknown82D98EF4;   // 82D98EF4

// retail 82461E60 - PROVISIONAL name: creates a connection around an accepted socket and opens its VDP socket.
unsigned int* cSockets_AcceptConnection_82461E60(unsigned int* pOut, char* pUnused, int nSocket, int* pAddr)
{
    unsigned int uOk = g_uSocketOk_8308DE8C;
    char* pSockets = g_pSockets_82DE3E98;
    void* pMem = operator new(0x50074, (eMemType)0x3d, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcomms\\cSockets.cpp", 0x42e);
    char* pConn = pMem ? sub_82460370(pMem) : 0;
    *(int*)(pConn + 8) = nSocket;
    pConn[1] = 2;
    int n = cSockets_OpenVdpSocket_82462318(pSockets, 1000);
    if (n != -1)
    {
        *(int*)(pConn + 0xc) = n;
        pConn[4] = 1;
        *(unsigned short*)((char*)pAddr + 2) = 1000;
        *(int*)(pConn + 0x50060) = pAddr[0];
        *(int*)(pConn + 0x50064) = pAddr[1];
        *(int*)(pConn + 0x50068) = pAddr[2];
        *(int*)(pConn + 0x5006c) = pAddr[3];
        *(char**)(pSockets + 0x88) = pConn;
        typedef void (*tNotify)(void*, void*, unsigned char, int, int);
        tNotify pfn = (tNotify)(*(void***)g_pUnknown82D98EF4)[4];
        pfn(g_pUnknown82D98EF4, pConn + 0x50070, (unsigned char)pConn[1], 0, 0);
        *pOut = uOk;
        return pOut;
    }
    *pOut = g_uSocketFailed_82C62484;
    return pOut;
}

extern int sub_82929730(int nSocket, char* pBuf, int nLen, int nFlags, void* pFrom, int* pFromLen); // retail 82929730 (recvfrom)

// retail 82461CB8 - PROVISIONAL name: polls the discovery socket and queues a matching reply on the list at +0xF4.
unsigned int* cSockets_PollDiscovery_82461CB8(unsigned int* pOut, char* pSockets)
{
    int nSocket = *(int*)(pSockets + 0x78);
    if (nSocket == -1)
    {
        *pOut = g_uSocketFailed_82C62484;
        return pOut;
    }
    int nFromLen = 0x10;
    char aBuf[0x400];
    unsigned int* pFrom = (unsigned int*)(pSockets + 0x8c);
    if (sub_82929730(nSocket, aBuf, sizeof(aBuf), 0, pFrom, &nFromLen) == -1)
    {
        if (sub_829297A8() != 0x2733)
        {
            *pOut = g_uSocketFailed_82C62484;
            return pOut;
        }
    }
    else
    {
        char aPacket[0x8c];
        memcpy(aPacket, aBuf, sizeof(aPacket));
        if (*(unsigned int*)aBuf == 0x3ea &&
            (unsigned int)memcmp(pSockets + 0xec, aPacket + 4, 8) == g_uSocketOk_8308DE8C)
        {
            char* p = (char*)operator new(0x74, (eMemType)0x3d, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcomms\\cSockets.cpp", 0x3f7);
            p[0x31] = 0;
            *(int*)(p + 0x70) = 0;
            wcsncpy((wchar_t*)(p + 0x10), (const wchar_t*)(aPacket + 0xc), 0xf);
            *(wchar_t*)(p + 0x2e) = 0;
            ((unsigned int*)p)[0] = pFrom[0];
            ((unsigned int*)p)[1] = pFrom[1];
            ((unsigned int*)p)[2] = pFrom[2];
            ((unsigned int*)p)[3] = pFrom[3];
            unsigned __int64 u = *(unsigned short*)(aPacket + 0x72);
            u = (u << 32) | *(unsigned int*)(aPacket + 0x74);
            u = (u << 16) | *(unsigned short*)(aPacket + 0x78);
            *(unsigned __int64*)(p + 0x32) = u;
            for (int i = 0; i < 8; ++i)
                ((unsigned short*)(p + 0x3a))[i] = ((const unsigned short*)(aPacket + 0x7a))[i];
            memcpy(p + 0x4a, aPacket + 0x4e, 0x24);
            char* pHead = *(char**)(pSockets + 0xf4);
            if (pHead)
                *(char**)(p + 0x70) = pHead;
            *(char**)(pSockets + 0xf4) = p;
        }
    }
    *pOut = g_uSocketOk_8308DE8C;
    return pOut;
}
