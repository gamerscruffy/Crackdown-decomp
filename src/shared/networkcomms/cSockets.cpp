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
