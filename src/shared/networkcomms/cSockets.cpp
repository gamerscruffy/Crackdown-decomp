// cSockets.cpp - z:\rtw\depts\prog\libraries\shared\networkcomms\cSockets.cpp
// Raw-offset pass; names are PROVISIONAL.
#include <xtl.h>
#include <winsockx.h>
#include <string.h>
#include "fundamental/Memory.h"
#include <new>
#include <string>
#include "fundamental/Fundamental.h"
#include "fundamental/cLog.h"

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

// retail 824615B0 - PROVISIONAL name/owner: shuts down both directions of a socket, then closes it (Winsock errors are fetched
// via WSAGetLastError and discarded).
extern int sub_82929608(int sock, int how); // shutdown
extern int sub_829295F8(int sock);          // closesocket
extern int sub_829297A8();                  // WSAGetLastError
void CWNet_SocketShutdownClose_824615B0(void* pThis, int sock)
{
    if (sub_82929608(sock, 2) == -1)
        sub_829297A8();
    if (sub_829295F8(sock) == -1)
        sub_829297A8();
}

#include "fundamental/cThread.h"

extern char* g_pCWNetSocketOwner_82DE3E98; // PROVISIONAL name: net manager object (flag at +7, lock at +0x108)
extern void sub_82B672C4(void* pLock);     // enter
extern void sub_82B672D4(void* pLock);     // leave
int* CWNet_Pump_82461678(int* pResult, char* pUnused);

// retail 82461340 - PROVISIONAL name: net worker loop body. Runs 82461678 under the lock while the current thread stays registered
// with its +9 flag clear and the owner's +7 flag is not 1; always returns 0.
int CWNet_WorkerLoop_82461340()
{
    char cTemp[8];
    if (g_pCWNetSocketOwner_82DE3E98[7] != 1 && Fun_Runtime::cThreadManager::RetCurrentThread() != 0)
    {
        do
        {
            if (*((char*)Fun_Runtime::cThreadManager::RetCurrentThread() + 9) != 0)
                break;
            sub_82B672C4(g_pCWNetSocketOwner_82DE3E98 + 0x108);
            CWNet_Pump_82461678((int*)cTemp, g_pCWNetSocketOwner_82DE3E98);
            sub_82B672D4(g_pCWNetSocketOwner_82DE3E98 + 0x108);
        } while (Fun_Runtime::cThreadManager::RetCurrentThread() != 0);
    }
    return 0;
}

// retail 82461608 - PROVISIONAL name: closes the two sockets at +8 and +0xC (resetting each to -1), then frees the object.
char* CWNet_SocketPair_Destroy_82461608(char* pThis)
{
    if (*(int*)(pThis + 8) != -1)
    {
        CWNet_SocketShutdownClose_824615B0(g_pCWNetSocketOwner_82DE3E98, *(int*)(pThis + 8));
        *(int*)(pThis + 8) = -1;
    }
    if (*(int*)(pThis + 0xC) != -1)
    {
        CWNet_SocketShutdownClose_824615B0(g_pCWNetSocketOwner_82DE3E98, *(int*)(pThis + 0xC));
        *(int*)(pThis + 0xC) = -1;
    }
    operator delete(pThis);
    return pThis;
}

extern int g_nCWNetDefault_8308DE8C; // PROVISIONAL name

// retail 82460E98 - PROVISIONAL name: if the argument's flag at +6 is clear, runs 82461678 on the net manager; otherwise stores the
// 8308DE8C default into the result. Returns the result pointer.
char* CWNet_ResolveDefault_82460E98(char* pOut, char* pIn)
{
    if (pIn[6] == 0)
    {
        CWNet_Pump_82461678((int*)pOut, g_pCWNetSocketOwner_82DE3E98);
        return pOut;
    }
    *(int*)pOut = g_nCWNetDefault_8308DE8C;
    return pOut;
}

extern int LinearHelper_82AB9DE0(int, int, int); // retail 82AB9DE0 (string copy)
extern void sub_82460F98(char* pThis);
extern void CWNet_OpenNetworkLog_82461260(char* pThis);

// retail 82460BA8 - PROVISIONAL name: resets the session flags at +4..+0x10, copies a 15-character name into +0x58 (terminating +0x76),
// calls virtual slot 3, runs the 82460F98/82461260 refreshers and stores the 8308DE8C default into the result.
char* CWNet_ResetSession_82460BA8(char* pResult, char* pThis, char* pName)
{
    pThis[4] = 0;
    pThis[6] = 0;
    pThis[7] = 0;
    pThis[8] = 0;
    pThis[9] = 0;
    pThis[0xA] = 0;
    pThis[0xB] = 0;
    pThis[5] = 0;
    pThis[0xC] = 0;
    pThis[0xF] = 0;
    pThis[0x10] = 0;
    pThis[0xE] = 0;
    pThis[0xD] = 0;
    LinearHelper_82AB9DE0((int)(pThis + 0x58), (int)pName, 0xF);
    *(short*)(pThis + 0x76) = 0;
    (*(void (**)(char*))(*(char**)pThis + 0xC))(pThis);
    sub_82460F98(pThis);
    CWNet_OpenNetworkLog_82461260(pThis);
    *(int*)pResult = g_nCWNetDefault_8308DE8C;
    return pResult;
}

#include <xtl.h>
#include <xonline.h>

// retail 824601E0 - PROVISIONAL name: starts up XNet with a zeroed parameter block (size 0x0D, flags 1, +6 = 0x10, +7 = 0x40), then
// XOnline. Returns this.
char* CWNet_StartupNetwork_824601E0(char* pThis)
{
    XNetStartupParams params;
    memset(&params, 0, sizeof(params));
    params.cfgSizeOfStruct = 0xD;
    params.cfgFlags = 1;
    params.cfgSockDefaultRecvBufsizeInK = 0x10;
    params.cfgSockDefaultSendBufsizeInK = 0x40;
    XNetStartup(&params);
    XOnlineStartup();
    return pThis;
}

extern char* g_pCWNetGlobal_82D98EF4; // PROVISIONAL name: object with a vtable and a flag at +0xD
int* CWNet_SendMessage_82460440(int* pResult, char* pCtx, int bStream, unsigned short nTag, char* pData, int nLen);

// retail 82460F00 - PROVISIONAL name: when the global's +0xD flag is clear, optionally (arg 4 == 0) calls its virtual slot 7, then
// forwards to 82460440 with the net manager's object at +0x88; always stores the 8308DE8C default into the result.
char* CWNet_Dispatch_82460F00(char* pResult, char* pUnused, char cA, char cB, char* pData, int nArg)
{
    char* pManager = g_pCWNetSocketOwner_82DE3E98;
    char* pGlobal = g_pCWNetGlobal_82D98EF4;
    char tmp[0x30];
    if (pGlobal[0xD] == 0)
    {
        char c = pData[0];
        if (cB == 0)
            (*(void (**)(char*, char*, int))(*(char**)pGlobal + 0x1C))(tmp, pGlobal, 0);
        char* pObj = *(char**)(pManager + 0x88);
        if (pObj != 0)
            CWNet_SendMessage_82460440((int*)tmp, pObj, cA, (unsigned char)c, pData, nArg);
    }
    *(int*)pResult = g_nCWNetDefault_8308DE8C;
    return pResult;
}

extern int g_CWNetSockets_82D98EE8[2];      // PROVISIONAL name: two handles
extern int sub_829297B8(int handle);        // PROVISIONAL: handle close
extern void sub_829293F0(void* pArg);

// retail 82460D60 - PROVISIONAL name: net manager shutdown. Clears flags +8/+0xB of the argument; when its +0xC flag is set, closes
// the two global handles, destroys the socket pair at +0x88, closes the sockets at +0x78/+0x7C, runs 829293F0 (at +0xAC) when +6 is set
// and +5 clear. Then frees the linked list at +0xF4 (next at +0x70) and the manager itself.
char* CWNet_Shutdown_82460D60(char* pResult, char* pArg)
{
    pArg[0xB] = 0;
    pArg[8] = 0;
    if (pArg[0xC] != 0)
    {
        char* pManager = g_pCWNetSocketOwner_82DE3E98;
        sub_829297B8(g_CWNetSockets_82D98EE8[0]);
        sub_829297B8(g_CWNetSockets_82D98EE8[1]);
        if (*(char**)(pManager + 0x88) != 0)
        {
            CWNet_SocketPair_Destroy_82461608(*(char**)(pManager + 0x88));
            *(int*)(pManager + 0x88) = 0;
        }
        if (*(int*)(pManager + 0x78) != -1)
        {
            CWNet_SocketShutdownClose_824615B0(pManager, *(int*)(pManager + 0x78));
            *(int*)(pManager + 0x78) = -1;
        }
        if (*(int*)(pManager + 0x7C) != -1)
        {
            CWNet_SocketShutdownClose_824615B0(pManager, *(int*)(pManager + 0x7C));
            *(int*)(pManager + 0x7C) = -1;
        }
        if (pManager[6] != 0 && pManager[5] == 0)
            sub_829293F0(pManager + 0xAC);
    }
    char* pOwner = g_pCWNetSocketOwner_82DE3E98;
    if (pOwner != 0)
    {
        while (*(char**)(pOwner + 0xF4) != 0)
        {
            char* pNode = *(char**)(pOwner + 0xF4);
            *(char**)(pOwner + 0xF4) = *(char**)(pNode + 0x70);
            if (pNode != 0)
                operator delete(pNode);
        }
        operator delete(pOwner);
        g_pCWNetSocketOwner_82DE3E98 = 0;
    }
    *(int*)pResult = g_nCWNetDefault_8308DE8C;
    return pResult;
}

extern int g_nCWNetState_82DE3F90;      // PROVISIONAL name: 2 or 4 means unavailable
extern int g_nCWNetError_82C623EC;      // PROVISIONAL name: result when the queue cannot be read
extern int g_nCWNetEnabled_82DE3EA0;    // PROVISIONAL name

// retail 82460108 - PROVISIONAL name: pops the head of the message queue at the manager's +0x100. Formats the node's text (+0x10) into
// pBuf, returns the node's bytes +0x31/+0x30 through pOutB/pOutA and advances the head to node+0x70. Result is -0x3FB when the
// queue is empty, g_nCWNetError when the state is 2/4 or the feature is off.
int* CWNet_PopMessage_82460108(int* pResult, int nUnused, wchar_t* pBuf, char* pOutA, char* pOutB)
{
    if (g_nCWNetState_82DE3F90 == 2 || g_nCWNetState_82DE3F90 == 4 || g_nCWNetEnabled_82DE3EA0 == 0)
    {
        *pResult = g_nCWNetError_82C623EC;
        return pResult;
    }
    char* pManager = g_pCWNetSocketOwner_82DE3E98;
    int nDefault = g_nCWNetDefault_8308DE8C;
    char* pNode = *(char**)(pManager + 0x100);
    if (pNode == 0)
    {
        *pResult = -0x3FB;
        return pResult;
    }
    wsprintfW(pBuf, (LPCWSTR)(pNode + 0x10));
    *pResult = nDefault;
    *pOutB = (*(char**)(pManager + 0x100))[0x31];
    char* pHead = *(char**)(pManager + 0x100);
    *pOutA = pHead[0x30];
    *(char**)(pManager + 0x100) = *(char**)(pHead + 0x70);
    return pResult;
}

// retail 82460020 - PROVISIONAL name: reads the head of the list at the manager's +0xF4 (as opposed to the queue head at +0x100): copies
// its 15-character name (+0x10) into pName (terminating +0x1E), returns bytes +0x31/+0x30 through pOutB/pOutA and points +0x100 at the
// node's next (+0x70). Result is -0x3FB when the list is empty, g_nCWNetError when the state is 2/4 or the feature is off.
int* CWNet_ReadHead_82460020(int* pResult, int nUnused, char* pName, char* pOutA, char* pOutB)
{
    if (g_nCWNetState_82DE3F90 == 2 || g_nCWNetState_82DE3F90 == 4 || g_nCWNetEnabled_82DE3EA0 == 0)
    {
        *pResult = g_nCWNetError_82C623EC;
        return pResult;
    }
    char* pManager = g_pCWNetSocketOwner_82DE3E98;
    int nDefault = g_nCWNetDefault_8308DE8C;
    char* pNode = *(char**)(pManager + 0xF4);
    if (pNode == 0)
    {
        *pResult = -0x3FB;
        return pResult;
    }
    LinearHelper_82AB9DE0((int)pName, (int)(pNode + 0x10), 0xF);
    *pResult = nDefault;
    *(short*)(pName + 0x1E) = 0;
    *pOutB = (*(char**)(pManager + 0xF4))[0x31];
    char* pHead = *(char**)(pManager + 0xF4);
    *pOutA = pHead[0x30];
    *(char**)(pManager + 0x100) = *(char**)(pHead + 0x70);
    return pResult;
}

// retail 824609A8 - PROVISIONAL name: receive handler. Under the context's lock (+0x50028) clears +0x50020, stamps +0x50024 with
// GetTickCount, copies the 2-byte field at pData+2 to +0x5001C (flagging +3 when the leading word is 0 and the field is not 0x7B), then
// forwards (ctx[1], +0x50070, pData+4, nLength-2) to virtual slot 7 of the global object.
int* CWNet_OnReceive_824609A8(int* pResult, char* pCtx, char* pData, int nLength)
{
    char tmp[0x30];
    void* pLock = pCtx + 0x50028;
    sub_82B672C4(pLock);
    *(int*)(pCtx + 0x50020) = 0;
    *(unsigned*)(pCtx + 0x50024) = GetTickCount();
    unsigned short nLead = *(unsigned short*)pData;
    pCtx[0x5001C] = pData[2];
    pCtx[0x5001D] = pData[3];
    if (nLead == 0 && *(unsigned short*)(pCtx + 0x5001C) != 0x7B)
        pCtx[3] = 1;
    char* pGlobal = g_pCWNetGlobal_82D98EF4;
    (*(void (**)(char*, char*, int, int, char*, int))(*(char**)pGlobal + 0x1C))(tmp, pGlobal, pCtx[1], *(int*)(pCtx + 0x50070), pData + 4, (unsigned short)(nLength - 2));
    sub_82B672D4(pLock);
    *pResult = g_nCWNetDefault_8308DE8C;
    return pResult;
}

#include <string.h>
extern int sub_82929750(int sock, char* pBuf, int nLen, int nFlags); // send
// retail 82460B08 (PROVISIONAL name): classifies a socket error (WSA 0x2734..0x274C): the three "connection lost" codes 0x2746, 0x274A and 0x274C set the closed flag (ctx +3); always returns the default result code in *pOut.
int* sub_82460B08(int* pOut, char* pCtx, int nError)
{
    int nDefault = g_nCWNetDefault_8308DE8C;
    switch (nError)
    {
    case 0x2746:
    case 0x274A:
    case 0x274C:
        pCtx[3] = 1;
        break;
    case 0x2734:
    case 0x2735:
    case 0x2736:
    case 0x2737:
    case 0x2738:
    case 0x2739:
    case 0x273A:
    case 0x273B:
    case 0x273C:
    case 0x273D:
    case 0x273E:
    case 0x273F:
    case 0x2740:
    case 0x2741:
    case 0x2742:
    case 0x2743:
    case 0x2744:
    case 0x2745:
    case 0x2747:
    case 0x2748:
    case 0x2749:
    case 0x274B:
    default:
        break;
    }
    *pOut = nDefault;
    return pOut;
}

// retail 824608A0 - PROVISIONAL name: flushes the context's pending send buffer (+0x28014, length at +0x50014) through the socket at
// +8, resending on WSAEWOULDBLOCK (0x2733) and compacting the buffer after a partial send. Any other socket error is reported
// through 82460B08.
int* CWNet_FlushSend_824608A0(int* pResult, char* pCtx)
{
    int* pLen = (int*)(pCtx + 0x50014);
    char* pBuf = pCtx + 0x28014;
    bool bBlocked = false;
    *pResult = g_nCWNetDefault_8308DE8C;
    if (*pLen == 0)
        return pResult;
    int n = sub_82929750(*(int*)(pCtx + 8), pBuf, *pLen, 0);
    for (;;)
    {
        if (n == -1)
        {
            int nErr = sub_829297A8();
            if (nErr != 0x2733)
            {
                char tmp[0x30];
                *pResult = *sub_82460B08((int*)tmp, pCtx, nErr);
                return pResult;
            }
            bBlocked = true;
        }
        if (!bBlocked)
        {
            int nLen = *pLen;
            if (n == nLen)
            {
                *pLen = 0;
                return pResult;
            }
            int nRemain = nLen - n;
            *pLen = nRemain;
            memmove(pBuf, pBuf + n, nRemain);
        }
        n = sub_82929750(*(int*)(pCtx + 8), pBuf, *pLen, 0);
        if (n != -1)
            bBlocked = false;
    }
}

extern int sub_82929768(int sock, char* pBuf, int nLen, int nFlags, char* pAddr, int nAddrLen); // sendto
extern int g_nCWNetSendFailed_82C62484; // PROVISIONAL name

// retail 82460440 - PROVISIONAL name: queues one message under the context's lock (+0x50044). A stream message (bStream != 0) is
// appended to the send buffer as {len + 6, tag, data} and flushed; a datagram (needs +4 set and nLen < 0x3FC) is sent with
// sendto to the address at +0x50060. Fatal socket errors (0x2746/0x2749/0x274C) set the +3 flag.
int* CWNet_SendMessage_82460440(int* pResult, char* pCtx, int bStream, unsigned short nTag, char* pData, int nLen)
{
    void* pLock = pCtx + 0x50044;
    *pResult = g_nCWNetDefault_8308DE8C;
    sub_82B672C4(pLock);
    if (bStream != 0)
    {
        int* pUsed = (int*)(pCtx + 0x50014);
        if ((unsigned)(*pUsed + nLen + 6) <= 0x28000)
        {
            *(int*)(pCtx + *pUsed + 0x28014) = nLen + 6;
            *pUsed += 4;
            *(unsigned short*)(pCtx + *pUsed + 0x28014) = nTag;
            *pUsed += 2;
            memcpy(pCtx + *pUsed + 0x28014, pData, nLen);
            *pUsed += nLen;
            char tmp[0x30];
            CWNet_FlushSend_824608A0((int*)tmp, pCtx);
            sub_82B672D4(pLock);
            return pResult;
        }
    }
    else
    {
        if (pCtx[4] == 0 || nLen >= 0x3FC)
        {
            sub_82B672D4(pLock);
            return pResult;
        }
        char buf[0x400];
        *(unsigned short*)buf = (nTag != 0x7B) ? (unsigned short)(nLen + 2) : 0;
        *(unsigned short*)(buf + 2) = nTag;
        memcpy(buf + 4, pData, nLen);
        *pResult = sub_82929768(*(int*)(pCtx + 0xC), buf, nLen + 4, 0, pCtx + 0x50060, 0x10);
        if (*pResult != -1)
        {
            sub_82B672D4(pLock);
            return pResult;
        }
        int nErr = sub_829297A8();
        if (nErr == 0x2746 || nErr == 0x2749 || nErr == 0x274C)
            pCtx[3] = 1;
    }
    *pResult = g_nCWNetSendFailed_82C62484;
    sub_82B672D4(pLock);
    return pResult;
}

extern int* sub_8245EF60(int* pOut, char* pCtx);
int* CWNet_OpenListener_82462130(int* pResult, char* pManager);

// retail 8245F420 - PROVISIONAL name: connection start. Sets ctx+0x15C = 3, runs 8245EF60 and on success (result >= 0) either, when the
// state is not 2/4 and ctx+0x160 is set, raises the manager's +5/+6 flags under its lock and runs 82462130, or clears +6 and runs
// 82462130 unlocked; finally sets ctx+0x118 = 2.
int* CWNet_StartConnect_8245F420(int* pResult, char* pCtx)
{
    int tmp[12];
    *pResult = g_nCWNetDefault_8308DE8C;
    *(int*)(pCtx + 0x15C) = 3;
    int nResult = *sub_8245EF60(tmp, pCtx);
    *pResult = nResult;
    if (nResult < 0)
        return pResult;
    if (g_nCWNetState_82DE3F90 != 2 && g_nCWNetState_82DE3F90 != 4)
    {
        if (pCtx[0x160] != 0)
        {
            char* pManager = g_pCWNetSocketOwner_82DE3E98;
            sub_82B672C4(pManager + 0x108);
            pManager[6] = 1;
            pManager[5] = 1;
            int nInner = *CWNet_OpenListener_82462130(tmp + 1, pManager);
            sub_82B672D4(pManager + 0x108);
            *pResult = nInner;
            *(int*)(pCtx + 0x118) = 2;
            return pResult;
        }
        g_pCWNetSocketOwner_82DE3E98[6] = 0;
        *pResult = *CWNet_OpenListener_82462130(tmp + 1, g_pCWNetSocketOwner_82DE3E98);
    }
    *(int*)(pCtx + 0x118) = 2;
    return pResult;
}

extern char* g_pCWNetObject_82D98EE0;   // PROVISIONAL names: three global net objects with virtual teardown
extern char* g_pCWNetObject_82D98F00;
extern char* g_pCWNetObject_82D98F04;
extern int g_nCWNetDefault_8308C334;

typedef void (*tVirtSlot)(char* pThis, int nArg);

// retail 8245F2F8 - PROVISIONAL name: tears down the three global net objects (82D98EE0, 82D98F00, 82D98F04). Each is shut down through a
// virtual slot (4 for the first, 2 for the others), destroyed through its deleting destructor and cleared.
int* CWNet_DestroyObjects_8245F2F8(int* pResult)
{
    int tmp[3];
    if (g_pCWNetObject_82D98EE0 != 0)
    {
        (*(void (**)(int*, char*))(*(char**)g_pCWNetObject_82D98EE0 + 0x10))(&tmp[0], g_pCWNetObject_82D98EE0);
        if (g_pCWNetObject_82D98EE0 != 0)
        {
            (*(tVirtSlot*)(*(char**)g_pCWNetObject_82D98EE0 + 0x8))(g_pCWNetObject_82D98EE0, 1);
            g_pCWNetObject_82D98EE0 = 0;
        }
    }
    if (g_pCWNetObject_82D98F00 != 0)
    {
        (*(void (**)(int*, char*))(*(char**)g_pCWNetObject_82D98F00 + 0x8))(&tmp[1], g_pCWNetObject_82D98F00);
        if (g_pCWNetObject_82D98F00 != 0)
        {
            (*(tVirtSlot*)(*(char**)g_pCWNetObject_82D98F00))(g_pCWNetObject_82D98F00, 1);
            g_pCWNetObject_82D98F00 = 0;
        }
    }
    if (g_pCWNetObject_82D98F04 != 0)
    {
        (*(void (**)(int*, char*))(*(char**)g_pCWNetObject_82D98F04 + 0x8))(&tmp[2], g_pCWNetObject_82D98F04);
        if (g_pCWNetObject_82D98F04 != 0)
        {
            (*(tVirtSlot*)(*(char**)g_pCWNetObject_82D98F04))(g_pCWNetObject_82D98F04, 1);
            g_pCWNetObject_82D98F04 = 0;
        }
    }
    *pResult = g_nCWNetDefault_8308C334;
    return pResult;
}

extern int sub_824623D0(char* pManager, int nPort);
extern int sub_829296D0(int sock, int nBacklog);      // listen
extern int sub_829293D0(void* pA, void* pB);
extern int sub_829293E0(void* pA, void* pB);

// retail 82462130 - PROVISIONAL name: opens the listening socket on port 0x3EA (stored at +0x7C), listens, and when +4 is set and +6 is
// clear runs the two 829293D0/E0 setup calls on +0xAC/+0xB4 (setting +6), then calls virtual slot 4 of the global object and sets +0xC/+0xD.
int* CWNet_OpenListener_82462130(int* pResult, char* pManager)
{
    int nSocket = sub_824623D0(pManager, 0x3EA);
    *(int*)(pManager + 0x7C) = nSocket;
    if (nSocket == -1 || sub_829296D0(nSocket, 0x7FFFFFFF) == -1)
    {
        *pResult = g_nCWNetSendFailed_82C62484;
        return pResult;
    }
    if (pManager[4] != 0 && pManager[6] == 0)
    {
        int n1 = sub_829293D0(pManager + 0xAC, pManager + 0xB4);
        int n2 = sub_829293E0(pManager + 0xAC, pManager + 0xB4);
        if (n1 != 0 || n2 != 0)
        {
            *pResult = g_nCWNetSendFailed_82C62484;
            return pResult;
        }
        pManager[6] = 1;
    }
    char* pGlobal = g_pCWNetGlobal_82D98EF4;
    (*(void (**)(char*, char*, int, int, int))(*(char**)pGlobal + 0x10))(pGlobal, pManager + 0x84, 1, 1, 1);
    pManager[0xC] = 1;
    pManager[0xD] = 1;
    *pResult = g_nCWNetDefault_8308DE8C;
    return pResult;
}

extern int* sub_824617A8(int* pOut, char* pManager);
extern int* sub_82461B30(int* pOut, char* pManager);
extern int* sub_824619A8(int* pOut, char* pManager);
extern unsigned int* cSockets_PollDiscovery_82461CB8(unsigned int* pOut, char* pSockets);

// retail 82461678 - PROVISIONAL name: per-frame socket pump. Result is the failure default when the global's +0xD flag is already set;
// otherwise (manager flag +0xD set) runs one of 824617A8 / 82461B30 / PollDiscovery / 824619A8 depending on the +0xC, +0xB, +0xE flags
// and the +0x88 object; a negative step result is returned and raises the global's +0xD flag.
int* CWNet_Pump_82461678(int* pResult, char* pUnused)
{
    char* pManager = g_pCWNetSocketOwner_82DE3E98;
    int tmp[2];
    int nValue = g_nCWNetDefault_8308DE8C;
    if (g_pCWNetGlobal_82D98EF4[0xD] != 0)
    {
        nValue = g_nCWNetSendFailed_82C62484;
    }
    else if (pManager[0xD] != 0)
    {
        if (pManager[0xC] != 0)
        {
            if (*(int*)(pManager + 0x88) == 0)
            {
                int n = *sub_824617A8(tmp, pManager);
                if (n < 0)
                {
                    g_pCWNetGlobal_82D98EF4[0xD] = 1;
                    nValue = n;
                }
            }
            else
                sub_82461B30(tmp, pManager);
        }
        else if (pManager[0xB] != 0)
        {
            int n = *(int*)cSockets_PollDiscovery_82461CB8((unsigned int*)tmp, pManager);
            if (n < 0)
            {
                g_pCWNetGlobal_82D98EF4[0xD] = 1;
                nValue = n;
            }
        }
        else if (*(int*)(pManager + 0x88) != 0)
        {
            int* p = (pManager[0xE] != 0) ? sub_824619A8(tmp, pManager) : sub_82461B30(tmp + 1, pManager);
            int n = *p;
            if (n < 0)
            {
                g_pCWNetGlobal_82D98EF4[0xD] = 1;
                nValue = n;
            }
        }
    }
    *pResult = nValue;
    return pResult;
}

extern int sub_82929788(int sock, int hEvent, int nEvents);                       // PROVISIONAL: WSAEventSelect-style
extern int sub_829297C0(int nCount, int* pHandles, int bWaitAll, int nTimeout, int bAlertable); // PROVISIONAL: wait for multiple events
extern int sub_82929730(int nSocket, char* pBuf, int nLen, int nFlags, void* pFrom, int* pFromLen);
extern int* sub_824605E0(int* pOut, char* pObj);
// retail 82462CF0 (PROVISIONAL name): maps a socket error to a result code: 0x2734 yields the default code, any other error the send-failed code.
int* sub_82462CF0(int* pOut, char* pManager, int nError)
{
    switch (nError)
    {
    case 0x2734:
        *pOut = g_nCWNetDefault_8308DE8C;
        return pOut;
    case 0x2735:
    case 0x2736:
    case 0x2737:
    case 0x2738:
    case 0x2739:
    case 0x273A:
    case 0x273B:
    case 0x273C:
    case 0x273D:
    case 0x273E:
    case 0x273F:
    case 0x2740:
    case 0x2741:
    case 0x2742:
    case 0x2743:
    case 0x2744:
    case 0x2745:
    case 0x2746:
    case 0x2747:
    case 0x2748:
    case 0x2749:
    case 0x274A:
    case 0x274B:
    case 0x274C:
    default:
        *pOut = g_nCWNetSendFailed_82C62484;
        return pOut;
    }
}
extern "C" unsigned long __stdcall GetTickCount();
extern char g_b82DE450A; // retail 82DE450A (PROVISIONAL name)
// retail 82460A90 - PROVISIONAL name: keep-alive watchdog of the CWNet connection object. With the 82DE450A flag set it just stamps the
// current tick at +0x50024; otherwise, once more than 30000 ms have passed since a non-zero stamp, it clears the stamp and sets the
// object's disconnected flag at +3.
void CWNet_KeepAlive_82460A90(char* pObj)
{
    if (g_b82DE450A)
    {
        *(unsigned long*)(pObj + 0x50024) = GetTickCount();
        return;
    }
    unsigned long nStamp = *(unsigned long*)(pObj + 0x50024);
    if (GetTickCount() - nStamp > 30000 && nStamp != 0)
    {
        *(unsigned long*)(pObj + 0x50024) = 0;
        *(char*)(pObj + 3) = 1;
    }
}
extern char g_bCWNetFastPoll_82BAA3A1; // PROVISIONAL name
int* CWNet_OnReceive_824609A8(int* pResult, char* pCtx, char* pData, int nLength);

// retail 82461B30 - PROVISIONAL name: one poll step of the connected socket object at +0x88. Subscribes both of its sockets to the two
// global events, waits on them (timeout 1000, or 1 when the 82BAA3A1 flag is clear), then either runs 824605E0 (event 0, marking the
// global's +0xD flag when the object's +3 is set) or receives a datagram and hands it to the receive handler; finally runs 82460A90 on
// the object. A negative subscribe result or an unhandled receive error is returned.
int* CWNet_PollConnected_82461B30(int* pResult, char* pManager)
{
    int tmp[4];
    char* pObj = *(char**)(pManager + 0x88);
    int nValue = sub_82929788(*(int*)(pObj + 8), g_CWNetSockets_82D98EE8[0], 1);
    if (nValue >= 0)
    {
        pObj = *(char**)(pManager + 0x88);
        nValue = sub_82929788(*(int*)(pObj + 0xC), g_CWNetSockets_82D98EE8[1], 1);
        if (nValue >= 0)
        {
            int nWait = sub_829297C0(2, g_CWNetSockets_82D98EE8, 0, g_bCWNetFastPoll_82BAA3A1 ? 1000 : 1, 0);
            if (nWait != 0xC0 && nWait != 0x102)
            {
                if (nWait == 0)
                {
                    if (*sub_824605E0(tmp, *(char**)(pManager + 0x88)) < 0)
                    {
                        *pResult = g_nCWNetSendFailed_82C62484;
                        return pResult;
                    }
                    if ((*(char**)(pManager + 0x88))[3] != 0)
                    {
                        g_pCWNetGlobal_82D98EF4[0xD] = 1;
                        nValue = g_nCWNetDefault_8308DE8C;
                        *pResult = nValue;
                        return pResult;
                    }
                }
                else
                {
                    char buf[0x400];
                    char addr[0x10];
                    int nAddrLen = 0x10;
                    int n = sub_82929730(*(int*)(*(char**)(pManager + 0x88) + 0xC), buf, 0x400, 0, addr, &nAddrLen);
                    if (n == -1)
                    {
                        int nErr = sub_829297A8();
                        if (*sub_82462CF0(tmp, pManager, nErr) == g_nCWNetSendFailed_82C62484)
                        {
                            *pResult = g_nCWNetSendFailed_82C62484;
                            return pResult;
                        }
                    }
                    CWNet_OnReceive_824609A8(tmp, *(char**)(pManager + 0x88), buf, n);
                }
            }
            CWNet_KeepAlive_82460A90(*(char**)(pManager + 0x88));
            nValue = g_nCWNetDefault_8308DE8C;
        }
    }
    *pResult = nValue;
    return pResult;
}

extern int g_nCWNetDefault_8308DEBC; // PROVISIONAL name

// retail 82463E38 - PROVISIONAL name: walks the list at +0xC; for each entry whose object has +0x40 set, calls its vtable slot 0x15
// and stops at the first negative result. Returns that result, or the global default when the list is exhausted.
int* CWNet_ForEachActive_82463E38(int* pResult, char* pOwner)
{
    int tmp[4];
    int nValue;
    int* pNode = *(int**)(pOwner + 0xC);
    for (;;)
    {
        if (pNode == 0)
        {
            nValue = g_nCWNetDefault_8308DEBC;
            break;
        }
        int* pItem = (int*)pNode[2];
        int* pNext = (int*)pNode[1];
        if (pItem[0x10] != 0)
        {
            int* pRet = ((int*(*)(int*, int*))((int*)pItem[0])[0x15])(tmp, pItem);
            nValue = *pRet;
            if (nValue < 0)
                break;
        }
        pNode = pNext;
    }
    *pResult = nValue;
    return pResult;
}

extern int g_nCWNetListFailed_82C624B8; // PROVISIONAL name
extern void sub_82549F80(char* pList, int* pNode); // PROVISIONAL: list node remove

// retail 82463D48 - PROVISIONAL name: tears down every entry of the list at +0xC. Calls vtable slot 5 (result < 0 marks failure), clears
// the byte at +0x20 + (item->+0x30 & 0xFFFF) when that index is <= 999, checks the global default, deletes the item through vtable slot 2
// and unlinks the node. Returns 82C624B8 if any step failed, else the default.
int* CWNet_ReleaseAll_82463D48(int* pResult, char* pOwner)
{
    int tmp[4];
    bool bFailed = false;
    int* pNode = *(int**)(pOwner + 0xC);
    while (pNode != 0)
    {
        char* pItem = (char*)pNode[2];
        int* pNext = (int*)pNode[1];
        int* pRet = ((int*(*)(int*, char*))((int*)*(int*)pItem)[5])(tmp, pItem);
        if (*pRet < 0)
            bFailed = true;
        unsigned int nIndex = *(unsigned int*)(pItem + 0x30) & 0xFFFF;
        if (nIndex <= 999)
            *(pOwner + nIndex + 0x20) = 0;
        if (g_nCWNetDefault_8308DEBC < 0)
            bFailed = true;
        ((void(*)(char*, int))((int*)*(int*)pItem)[2])(pItem, 1);
        sub_82549F80(pOwner + 4, pNode);
        pNode = pNext;
    }
    *pResult = bFailed ? g_nCWNetListFailed_82C624B8 : g_nCWNetDefault_8308DEBC;
    return pResult;
}

// retail 82463EC8 - PROVISIONAL name: per-entry update pass over the list at +0xC. For each item: if +0x40 is set call vtable slot 0x16;
// call slot 0x17, and when it returns exactly 1 the item is finished: slot 5 is called, its byte at +0x20 + (+0x30 & 0xFFFF) cleared
// (index <= 999), then the item is deleted via slot 2 and unlinked. Any negative result is returned immediately.
int* CWNet_UpdateAll_82463EC8(int* pResult, char* pOwner)
{
    int tmp[4];
    int nValue;
    int* pNode = *(int**)(pOwner + 0xC);
    for (;;)
    {
        if (pNode == 0)
        {
            nValue = g_nCWNetDefault_8308DEBC;
            break;
        }
        char* pItem = (char*)pNode[2];
        int* pNext = (int*)pNode[1];
        int* pVtbl = (int*)*(int*)pItem;
        if (*(int*)(pItem + 0x40) != 0)
        {
            nValue = *((int*(*)(int*, char*))pVtbl[0x16])(tmp, pItem);
            if (nValue < 0)
                break;
        }
        nValue = *((int*(*)(int*, char*))((int*)*(int*)pItem)[0x17])(tmp, pItem);
        if (nValue < 0)
            break;
        if (nValue == 1)
        {
            nValue = *((int*(*)(int*, char*))((int*)*(int*)pItem)[5])(tmp, pItem);
            if (nValue < 0)
                break;
            unsigned int nIndex = *(unsigned int*)(pItem + 0x30) & 0xFFFF;
            if (nIndex <= 999)
                *(pOwner + nIndex + 0x20) = 0;
            nValue = g_nCWNetDefault_8308DEBC;
            if (nValue < 0)
                break;
            ((void(*)(char*, int))((int*)*(int*)pItem)[2])(pItem, 1);
            sub_82549F80(pOwner + 4, pNode);
        }
        pNode = pNext;
    }
    *pResult = nValue;
    return pResult;
}

extern char* g_pSessionOwner_82DE3EA0;
extern void sub_82468F80(int* pOut, int* pNode); // PROVISIONAL
extern void sub_82392140(int nObj);              // cNonGameBase::Unknown82392140

// retail 824635C8 - PROVISIONAL name: for the session owner's list at +0x2BC, searches each entry's sub-list (entry->+0xC->+0x68->+0xC)
// for the node whose +0x10 equals pTarget; on a hit runs 82468F80 on it and keeps its result (a negative one stops the walk). Afterwards
// clears +0xC4 of pTarget->+0x40 and notifies it through cNonGameBase::Unknown82392140.
int* CWNet_ReleaseTarget_824635C8(int* pResult, char* pTarget)
{
    int tmp[4];
    int nValue = g_nCWNetDefault_8308DEBC;
    char* pEntry = *(char**)(g_pSessionOwner_82DE3EA0 + 0x2BC);
    *pResult = nValue;
    while (pEntry != 0)
    {
        int* pNode = 0;
        char* pHead = *(char**)(*(char**)(pEntry + 0xC) + 0x68);
        if (pHead != 0)
            pNode = *(int**)(pHead + 0xC);
        while (pNode != 0)
        {
            if (pNode[4] == (int)pTarget)
            {
                sub_82468F80(tmp, pNode + 2);
                nValue = tmp[0];
                goto found;
            }
            pNode = (int*)pNode[1];
        }
        nValue = g_nCWNetDefault_8308DEBC;
    found:
        if (nValue < 0)
            break;
        pEntry = *(char**)(pEntry + 4);
    }
    if (pEntry == 0)
        nValue = g_nCWNetDefault_8308DEBC;
    *pResult = nValue;
    if (nValue >= 0 && *(int*)(pTarget + 0x40) != 0)
    {
        *(int*)(*(int*)(pTarget + 0x40) + 0xC4) = 0;
        sub_82392140(*(int*)(pTarget + 0x40));
    }
    return pResult;
}

extern void sub_82465478(int* pRetOut, void* pComm, int nType, int nMsgId, void* pMessage, int nSize); // cNetComm::SendMessageTo

// retail 824636D8 - PROVISIONAL name: wraps a payload in a 13-byte big-endian header (id 0x12, this->+0x30 & 0xFFFF, the value at
// message vtable slot 0x15, 0) and sends it to the session-owner list entry whose comm +0x50 byte equals message->+0x14; adds the sent
// size to this->+4.
void CWNet_SendWrapped_824636D8(char* pThis, int* pMessage)
{
    char rec[0x400 + 0x20];
    int nLen = pMessage[2];
    unsigned int nId = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int nType = *(unsigned int*)((char*)pMessage[0] + 0x54);
    unsigned int nZero = 0;
    rec[0] = 0x12;
    rec[1] = (char)(nId >> 24);
    rec[2] = (char)(nId >> 16);
    rec[3] = (char)(nId >> 8);
    rec[4] = (char)nId;
    rec[5] = (char)(nType >> 24);
    rec[6] = (char)(nType >> 16);
    rec[7] = (char)(nType >> 8);
    rec[8] = (char)nType;
    rec[9] = (char)(nZero >> 24);
    rec[10] = (char)(nZero >> 16);
    rec[11] = (char)(nZero >> 8);
    rec[12] = (char)nZero;
    memcpy(rec + 13, (void*)pMessage[1], nLen);
    int nSize = nLen + 13;
    char* pEntry = *(char**)(g_pSessionOwner_82DE3EA0 + 0x2BC);
    unsigned int nTarget = (unsigned char)pMessage[5];
    while (pEntry != 0)
    {
        if (*(unsigned char*)(*(char**)(pEntry + 0xC) + 0x50) == nTarget)
        {
            void* pComm = *(void**)(pEntry + 0xC);
            if (pComm != 0)
            {
                int ret[4];
                sub_82465478(ret, pComm, 1, 0x12, rec, nSize);
                *(int*)(pThis + 4) += nSize;
            }
            return;
        }
        pEntry = *(char**)(pEntry + 4);
    }
}

extern int* g_pCWNetObjectList_82D98EFC; // PROVISIONAL name: object holding the list at +0xC
extern void sub_82462E60(char* pSrc, float* pOut); // retail 82462E60
extern char* RetClassById_PROVISIONAL(unsigned int nId); // Fun_Runtime::cClass::RetClass(unsigned int)
extern void* sub_8213B9D8(char* pFactory, char* pName, float* pMatrix, int a, int b, unsigned nId, int c, int d, float f);

// retail 82463900 - PROVISIONAL name: handles a remote "spawn object" record (id at +1, class id at +5, name at +0x19, matrix at +0x39).
// Finds the existing object with the matching id in the list at +0xC of the global at 82D98EFC, else spawns one from the record (result 2 if
// that fails). The object then receives the record through vtable slot 9 and its +0x10 counter grows by 0x69.
int* CWNet_ApplySpawnRecord_82463900(int* pResult, char* pRec)
{
    float matrix[12];
    char name[0x20];
    float fZero = *(float*)0x820722DC;
    float fOne = *(float*)0x820722CC;
    unsigned int nId = *(unsigned int*)(pRec + 1) & 0xFFFF;
    unsigned int nClass = *(unsigned int*)(pRec + 5);
    int nDefault = g_nCWNetDefault_8308DEBC;
    int* pObj = 0;
    matrix[0] = fOne; matrix[1] = fZero; matrix[2] = fZero;
    matrix[4] = fOne; matrix[5] = fZero; matrix[6] = fZero;
    matrix[8] = fOne; matrix[9] = fZero; matrix[10] = fZero;
    int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC);
    while (pNode != 0)
    {
        if ((*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == nId)
        {
            pObj = (int*)pNode[2];
            break;
        }
        pNode = (int*)pNode[1];
    }
    if (pObj == 0)
    {
        sub_82462E60(pRec + 0x39, matrix);
        memcpy(name, pRec + 0x19, 0x20);
        char* pFactory = RetClassById_PROVISIONAL(nClass);
        char* pSpawned = (char*)sub_8213B9D8(pFactory, name, matrix, 0, 0, nId & 0xFFFF, 0, 2, fZero);
        if (pSpawned == 0)
        {
            *pResult = 2;
            return pResult;
        }
        pObj = *(int**)(pSpawned + 0xC4);
    }
    int* pVtbl = (int*)pObj[0];
    pObj[4] += 0x69;
    int tmp[4];
    ((void(*)(int*, int*, char*))pVtbl[9])(tmp, pObj, pRec);
    *pResult = nDefault;
    return pResult;
}

extern int g_nCWNetLastBroadcast_82D98EF0; // PROVISIONAL name: tick of the last broadcast
extern void cMemoryBlock_ctor_PROVISIONAL(char* pBlock, void* pMem, int n);   // cMemoryBlock::cMemoryBlock(void*)
extern void cMemoryBlock_Deallocate_PROVISIONAL(char* pBlock);                // cMemoryBlock::Deallocate
extern int sub_829293C0(void* p, int n);

// retail 824629B8 - PROVISIONAL name: at most once per 2000 ms, frees the chain of memory blocks hanging off +0xF4 and broadcasts a
// 16-byte discovery packet (0x3E9, the 8 bytes at +0xEC, *this) to 255.255.255.255:0 through the socket at +0x78. A WSA failure is
// mapped to an 0x8007xxxx HRESULT-style code.
int* CWNet_BroadcastDiscovery_824629B8(int* pResult, char* pThis)
{
    *pResult = g_nCWNetDefault_8308DE8C;
    if (GetTickCount() - g_nCWNetLastBroadcast_82D98EF0 > 2000)
    {
        char* pBlockMem = *(char**)(pThis + 0xF4);
        while (pBlockMem != 0)
        {
            char blk[0x20];
            char* pNext = *(char**)(pBlockMem + 0x70);
            cMemoryBlock_ctor_PROVISIONAL(blk, pBlockMem, 1);
            cMemoryBlock_Deallocate_PROVISIONAL(blk);
            pBlockMem = pNext;
        }
        *(int*)(pThis + 0xF4) = 0;
        unsigned long long nQuad = *(unsigned long long*)(pThis + 0xEC);
        *pResult = sub_829293C0(pThis + 0xEC, 8);
        int msg[4];
        msg[0] = 0x3E9;
        msg[1] = (int)(nQuad >> 32);
        msg[2] = (int)nQuad;
        msg[3] = *(int*)pThis;
        short addr[8];
        int* pAddr = (int*)addr;
        addr[0] = 2;
        addr[1] = 0x3E9;
        pAddr[1] = -1;
        int n = sub_82929768(*(int*)(pThis + 0x78), (char*)msg, 0x10, 0, (char*)addr, 0x10);
        if (n != 0x10 && n == -1)
        {
            int nErr = sub_829297A8();
            if (nErr > 0)
                nErr = (nErr & 0xFFFF) | 0x80070000;
            *pResult = nErr;
        }
        g_nCWNetLastBroadcast_82D98EF0 = GetTickCount();
    }
    return pResult;
}

extern int sub_829295E0(int nFamily, int nType, int nProtocol);                              // socket
extern int sub_82929630(int nSocket, int nLevel, int nOptName, int* pVal, int nLen);         // setsockopt
extern int sub_829296A0(int nSocket, char* pAddr, int nLen);                                 // bind
extern int sub_82929618(int nSocket, int nCmd, int* pArg);                                   // ioctlsocket

// retail 82462AD0 - PROVISIONAL name: creates the non-blocking UDP broadcast socket stored at pThis+0x78: SO_REUSEADDR, bind to port
// 0x3E9, FIONBIO, SO_BROADCAST. Any failure returns 82C62484.
int* CWNet_CreateBroadcastSocket_82462AD0(int* pResult, char* pThis)
{
    int nDefault = g_nCWNetDefault_8308DE8C;
    int nSocket = sub_829295E0(2, 2, 0x11);
    *(int*)(pThis + 0x78) = nSocket;
    if (nSocket != -1)
    {
        int nOne = 1;
        int nOn = 1;
        int nOn2 = 1;
        short addr[8];
        addr[0] = 2;
        *(int*)(addr + 2) = 0;
        addr[1] = 0x3E9;
        if (sub_82929630(nSocket, 0xFFFF, 4, &nOne, 4) == 0 &&
            sub_829296A0(*(int*)(pThis + 0x78), (char*)addr, 0x10) == 0 &&
            sub_82929618(*(int*)(pThis + 0x78), 0x8004667E, &nOn) == 0 &&
            sub_82929630(*(int*)(pThis + 0x78), 0xFFFF, 0x20, &nOn2, 4) == 0)
        {
            *pResult = nDefault;
            return pResult;
        }
    }
    *pResult = g_nCWNetSendFailed_82C62484;
    return pResult;
}

// retail 82462BD0 - PROVISIONAL name: builds and broadcasts a 0x8C-byte "advertise session" packet (0x3EA, the 8-byte id at pQuad, the
// name copied from the global's +0x58, the global's +0xF/+0x10 bytes, 0x24 bytes at owner+0xC4, the 8-byte value at owner+0xAC and 16
// bytes at owner+0xB4) to 255.255.255.255:0x3E9 using the owner socket at +0x78. Send errors are ignored.
int* CWNet_BroadcastAdvert_82462BD0(int* pResult, int nUnused1, int nUnused2, unsigned long long* pQuad)
{
    char* pOwner = (char*)g_pCWNetSocketOwner_82DE3E98;
    char pkt[0x8C + 8];
    short addr[8];
    int nResult = g_nCWNetDefault_8308DE8C;
    *(int*)(pkt + 0) = 0x3EA;
    LinearHelper_82AB9DE0((int)(pkt + 0xC), (int)((char*)g_pCWNetGlobal_82D98EF4 + 0x58), 0xF);
    *(short*)(pkt + 0x2A) = 0;
    pkt[0x4D] = ((char*)g_pCWNetGlobal_82D98EF4)[0xF];
    pkt[0x4C] = ((char*)g_pCWNetGlobal_82D98EF4)[0x10];
    unsigned long long nId = *pQuad;
    *(int*)(pkt + 8) = (int)nId;
    *(int*)(pkt + 4) = (int)(nId >> 32);
    unsigned long long nMac = *(unsigned long long*)(pOwner + 0xAC);
    *(short*)(pkt + 0x72) = (short)(nMac >> 48);
    *(int*)(pkt + 0x74) = (int)(nMac >> 16);
    *(short*)(pkt + 0x78) = (short)nMac;
    for (int i = 0; i < 8; i++)
        *(short*)(pkt + 0x7A + i * 2) = *(short*)(pOwner + 0xB4 + i * 2);
    memcpy(pkt + 0x4E, pOwner + 0xC4, 0x24);
    addr[0] = 2;
    *(int*)(addr + 2) = -1;
    addr[1] = 0x3E9;
    int n = sub_82929768(*(int*)(pOwner + 0x78), pkt, 0x8C, 0, (char*)addr, 0x10);
    if (n != 0x8C && n == -1)
        sub_829297A8();
    *pResult = nResult;
    return pResult;
}

// retail 824623D0 - PROVISIONAL name: creates a TCP socket bound to port 0x3EA. Returns the socket, -1 if the bind fails (socket closed
// first) or if socket() fails with WSA errors 0x273B/0x273F/0x2742/0x2747/0x276D, else 82C62484 for other socket() errors.
int CWNet_CreateTcpListenSocket_824623D0()
{
    short addr[8];
    *(int*)(addr + 0) = 0;
    *(int*)(addr + 2) = 0;
    *(int*)(addr + 4) = 0;
    *(int*)(addr + 6) = 0;
    *(int*)(addr + 2) = 0;
    addr[0] = 2;
    addr[1] = 0x3EA;
    int nSocket = sub_829295E0(2, 1, 6);
    if (nSocket == -1)
    {
        unsigned int nIdx = sub_829297A8() - 0x273B;
        if (nIdx <= 0x32)
        {
            if (nIdx == 0 || nIdx == 4 || nIdx == 7 || nIdx == 0xC || nIdx == 0x32)
            {
                sub_829295F8(-1);
                return -1;
            }
        }
        return g_nCWNetSendFailed_82C62484;
    }
    if (sub_829296A0(nSocket, (char*)addr, 0x10) == -1)
    {
        sub_829295F8(nSocket);
        return -1;
    }
    return nSocket;
}

extern int sub_829293E0(char* pA, char* pB);   // PROVISIONAL
extern int sub_82929400(char* pSrc, char* pSrc2, char* pOut); // PROVISIONAL

// retail 82462678 - PROVISIONAL name: under the owner lock, picks entry nIndex of the list at +0xF4 (chain via +0x70) and makes it the
// connection target: when the owner's +4 flag is set the entry's address at +0x32 is validated (829293E0) and converted (82929400)
// into a sockaddr {2, 0x3EA, addr} stored at +0x9C, else the entry's first 16 bytes are copied there. Then OpenTcp runs; if it
// succeeds the socket at +0x78 is shut down and reset. Returns 82C62484 when the entry is missing or validation fails.
int* CWNet_SelectAndOpen_82462678(int* pResult, int nUnused, unsigned int nIndex)
{
    char* pOwner = (char*)g_pCWNetSocketOwner_82DE3E98;
    char* pLock = pOwner + 0x108;
    sub_82B672C4(pLock);
    char* pEntry = *(char**)(pOwner + 0xF4);
    int i = 0;
    while (pEntry != 0 && i != (int)(nIndex & 0xFF))
    {
        pEntry = *(char**)(pEntry + 0x70);
        i++;
    }
    if (pEntry == 0)
    {
        sub_82B672D4(pLock);
        *pResult = g_nCWNetSendFailed_82C62484;
        return pResult;
    }
    if (*(unsigned char*)(pOwner + 4) != 0)
    {
        char* pAddr = pEntry + 0x32;
        if (sub_829293E0(pAddr, pEntry + 0x3A) != 0)
        {
            sub_82B672D4(pLock);
            *pResult = g_nCWNetSendFailed_82C62484;
            return pResult;
        }
        *(pOwner + 6) = 1;
        short* pDst = (short*)(pOwner + 0xAC);
        pDst[0] = ((short*)pAddr)[0];
        pDst[1] = ((short*)pAddr)[1];
        pDst[2] = ((short*)pAddr)[2];
        pDst[3] = ((short*)pAddr)[3];
        if (sub_82929400(pEntry + 0x4A, (char*)pDst, pOwner + 0xE8) != 0)
        {
            ((char*)g_pCWNetGlobal_82D98EF4)[0xD] = 1;
            sub_82B672D4(pLock);
            *pResult = g_nCWNetSendFailed_82C62484;
            return pResult;
        }
        int sa[4];
        *(short*)((char*)sa + 0) = 2;
        *(short*)((char*)sa + 2) = 0x3EA;
        sa[1] = *(int*)(pOwner + 0xE8);
        int* pD = (int*)(pOwner + 0x9C);
        pD[0] = sa[0]; pD[1] = sa[1]; pD[2] = sa[2]; pD[3] = sa[3]; // ORIGINAL BUG: copies sa[2]/sa[3], never initialised
    }
    else
    {
        int* pD = (int*)(pOwner + 0x9C);
        int* pS = (int*)pEntry;
        pD[0] = pS[0]; pD[1] = pS[1]; pD[2] = pS[2]; pD[3] = pS[3];
    }
    unsigned int tmp[4];
    int nValue = (int)*cSockets_OpenTcp_82462228(tmp, pOwner);
    if (nValue >= 0)
    {
        *(pOwner + 0xE) = 1;
        *(pOwner + 0xB) = 0;
        CWNet_SocketShutdownClose_824615B0(pOwner, *(int*)(pOwner + 0x78));
        *(int*)(pOwner + 0x78) = -1;
    }
    sub_82B672D4(pLock);
    *pResult = nValue;
    return pResult;
}

extern void sub_82929460(int nValue); // PROVISIONAL
extern unsigned int sub_82929470(int nValue); // PROVISIONAL: returns state 0-3

// retail 82462848 - PROVISIONAL name: resolves the address passed in (pA, pB) into the owner's +0xE8, then polls it with 82929470 until
// state 2 (ready); state 3 is an error (sets the global flag, returns 82C62484). Once ready, under the owner lock sets +5/+6, builds the
// sockaddr {2, 0x3EA, +0xE8} at +0x9C and runs OpenTcp; on success sets +0xE/+0xD and clears +0xB.
int* CWNet_ResolveAndOpen_82462848(int* pResult, int nUnused1, int nUnused2, char* pA, char* pB)
{
    char* pOwner = (char*)g_pCWNetSocketOwner_82DE3E98;
    char* pResolved = pOwner + 0xE8;
    if (sub_82929400(pA, pB, pResolved) != 0)
    {
        ((char*)g_pCWNetGlobal_82D98EF4)[0xD] = 1;
        *pResult = g_nCWNetSendFailed_82C62484;
        return pResult;
    }
    sub_82929460(*(int*)pResolved);
    for (;;)
    {
        unsigned int nState = sub_82929470(*(int*)pResolved);
        if (nState == 3)
        {
            ((char*)g_pCWNetGlobal_82D98EF4)[0xD] = 1;
            *pResult = g_nCWNetSendFailed_82C62484;
            return pResult;
        }
        if (nState == 2)
            break;
    }
    char* pLock = pOwner + 0x108;
    sub_82B672C4(pLock);
    int sa[4];
    pOwner[6] = 1;
    pOwner[5] = 1;
    *(short*)((char*)sa + 0) = 2;
    *(short*)((char*)sa + 2) = 0x3EA;
    sa[1] = *(int*)pResolved;
    int* pD = (int*)(pOwner + 0x9C);
    pD[0] = sa[0]; pD[1] = sa[1]; pD[2] = sa[2]; pD[3] = sa[3]; // ORIGINAL BUG: copies sa[2]/sa[3], never initialised
    unsigned int tmp[4];
    int nValue = (int)*cSockets_OpenTcp_82462228(tmp, pOwner);
    if (nValue >= 0)
    {
        pOwner[0xE] = 1;
        pOwner[0xD] = 1;
        pOwner[0xB] = 0;
    }
    sub_82B672D4(pLock);
    *pResult = nValue;
    return pResult;
}

extern int sub_829296F8(int nfds, int* pRead, int* pWrite, int* pExcept, void* pTimeout); // select
extern int sub_829297C8(int nSocket, int* pSet);                                            // __WSAFDIsSet
extern int sub_82929670(int nSocket, char* pAddr, int* pLen);                               // getpeername-style

// retail 824619A8 - PROVISIONAL name: connect-completion poll for the socket object at +0x88. Calls select with an empty read set and the
// socket in the write and except sets (no timeout). An except hit clears +0xF (set again and 82C62484 returned if +0xE is set); a write
// hit while +0xE is set queries the socket (82929670); on success clears +0xE, sets +0xA and notifies the global through its vtable
// slots 4 and 4/6 (connected events).
int* CWNet_PollConnect_824619A8(int* pResult, char* pThis)
{
    int readSet[1 + 1];
    int writeSet[2];
    int exceptSet[2];
    char addr[0x10];
    int nAddrLen;
    char* pSock = *(char**)(pThis + 0x88);
    readSet[0] = 0;
    writeSet[0] = 0;
    exceptSet[0] = 0;
    writeSet[0] = 1;
    writeSet[1] = *(int*)(pSock + 8);
    exceptSet[0] = 1;
    exceptSet[1] = *(int*)(pSock + 8);
    if (sub_829296F8(0, readSet, writeSet, exceptSet, 0) != -1)
    {
        if (sub_829297C8(*(int*)(*(char**)(pThis + 0x88) + 8), exceptSet) != 0)
        {
            pThis[0xF] = 0;
            if (pThis[0xE] != 0)
            {
                pThis[0xF] = 1;
                *pResult = g_nCWNetSendFailed_82C62484;
                return pResult;
            }
        }
        if (sub_829297C8(*(int*)(*(char**)(pThis + 0x88) + 8), writeSet) != 0 && pThis[0xE] != 0)
        {
            nAddrLen = 0x10;
            if (sub_82929670(*(int*)(*(char**)(pThis + 0x88) + 8), addr, &nAddrLen) != -1)
            {
                pThis[0xE] = 0;
                pThis[0xA] = 1;
                int* pGlobal = (int*)g_pCWNetGlobal_82D98EF4;
                ((void(*)(int*, char*, int, int, int))((int*)pGlobal[0])[4])(pGlobal, pThis + 0x84, 1, 0, 1);
                pGlobal = (int*)g_pCWNetGlobal_82D98EF4;
                ((void(*)(int*, char*, int, int, int))((int*)pGlobal[0])[4])(pGlobal, *(char**)(pThis + 0x88) + 0x50070, 2, 1, 0);
                pGlobal = (int*)g_pCWNetGlobal_82D98EF4;
                ((void(*)(int*, int, int, int))((int*)pGlobal[0])[6])(pGlobal, 0, g_nCWNetDefault_8308DE8C, 2);
            }
        }
    }
    *pResult = g_nCWNetDefault_8308DE8C;
    return pResult;
}

// retail 824645E0 - PROVISIONAL name: when pObj->+0x28 == 5, finds the session-owner list entry whose comm +0x58 equals the id at pRec+1 and
// sends it a 9-byte message {5, BE comm->+0x58, BE comm->+0x50 (byte)} (type 1, id 5). A negative send result is returned; otherwise 1.
int* CWNet_SendIdentity_824645E0(int* pResult, char* pObj, char* pRec)
{
    int nValue = 1;
    char* pEntry = *(char**)(g_pSessionOwner_82DE3EA0 + 0x2BC);
    unsigned int nId = *(unsigned int*)(pRec + 1);
    while (pEntry != 0)
    {
        if (*(unsigned int*)(*(char**)(pEntry + 0xC) + 0x58) == nId)
        {
            char* pComm = *(char**)(pEntry + 0xC);
            if (pComm != 0 && *(int*)(pObj + 0x28) == 5)
            {
                unsigned char msg[0x10];
                int ret[4];
                unsigned int nA = *(unsigned char*)(pComm + 0x50);
                unsigned int nB = *(unsigned int*)(pComm + 0x58);
                msg[0] = 5;
                msg[1] = (unsigned char)(nB >> 24);
                msg[2] = (unsigned char)(nB >> 16);
                msg[3] = (unsigned char)(nB >> 8);
                msg[4] = (unsigned char)nB;
                msg[5] = (unsigned char)(nA >> 24);
                msg[6] = (unsigned char)(nA >> 16);
                msg[7] = (unsigned char)(nA >> 8);
                msg[8] = (unsigned char)nA;
                sub_82465478(ret, pComm, 1, 5, msg, 9);
                if (ret[0] < 0)
                    nValue = ret[0];
            }
            break;
        }
        pEntry = *(char**)(pEntry + 4);
    }
    *pResult = nValue;
    return pResult;
}

extern int* sub_82465C50(int* pOut, char* pObj, char* pRec); // PROVISIONAL (1484 B, todo)

// retail 824646D0 - PROVISIONAL name: dispatches a record by its first byte: 2 sends message {4, BE comm->+0x58, BE comm->+0x50} to the
// session owner's comm at +0x32C (only when pObj->+0x28 == 5), 3 forwards to CWNet_SendIdentity (record advanced by 1), anything else
// goes to 82465C50. Returns a negative send result or 1 for the send paths.
int* CWNet_DispatchRecord_824646D0(int* pResult, char* pObj, char* pRec)
{
    int nValue;
    int tmp[4];
    unsigned char nType = (unsigned char)pRec[0];
    if (nType == 2)
    {
        nValue = 1;
        if (*(int*)(pObj + 0x28) == 5)
        {
            unsigned char msg[0x10];
            int ret[4];
            char* pComm = *(char**)(g_pSessionOwner_82DE3EA0 + 0x32C);
            unsigned int nA = *(unsigned char*)(pComm + 0x50);
            unsigned int nB = *(unsigned int*)(pComm + 0x58);
            msg[0] = 4;
            msg[1] = (unsigned char)(nB >> 24);
            msg[2] = (unsigned char)(nB >> 16);
            msg[3] = (unsigned char)(nB >> 8);
            msg[4] = (unsigned char)nB;
            msg[5] = (unsigned char)(nA >> 24);
            msg[6] = (unsigned char)(nA >> 16);
            msg[7] = (unsigned char)(nA >> 8);
            msg[8] = (unsigned char)nA;
            sub_82465478(ret, pComm, 1, 4, msg, 9);
            if (ret[0] < 0)
                nValue = ret[0];
        }
    }
    else if (nType == 3)
        nValue = *CWNet_SendIdentity_824645E0(tmp, pObj, pRec + 1);
    else
        nValue = *sub_82465C50(tmp, pObj, pRec);
    *pResult = nValue;
    return pResult;
}

// retail 82465390 - PROVISIONAL name: when pObj->+0x52 is clear, finds the object with id (nId & 0xFFFF) in the global object list, checks
// that it is registered in the list at pObj->+0x68->+0xC (node +0x10 == object) and sends pMsg (message id = its first byte) through the
// comm at pObj->+0x68->+0x18. A negative send result is returned; otherwise the default.
int* CWNet_SendToObject_82465390(int* pResult, char* pObj, int nType, unsigned int nId, char* pMsg, int nSize)
{
    int nValue = g_nCWNetDefault_8308DEBC;
    *pResult = nValue;
    if (pObj[0x52] == 0)
    {
        char* pOwner = *(char**)(pObj + 0x68);
        int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC);
        while (pNode != 0)
        {
            if ((*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == (nId & 0xFFFF))
            {
                int pTarget = pNode[2];
                if (pTarget != 0)
                {
                    int* pSub = *(int**)(pOwner + 0xC);
                    while (pSub != 0)
                    {
                        if (pSub[4] == pTarget)
                        {
                            int ret[4];
                            sub_82465478(ret, *(void**)(pOwner + 0x18), nType, (unsigned char)pMsg[0], pMsg, nSize);
                            if (ret[0] < 0)
                                nValue = ret[0];
                            break;
                        }
                        pSub = (int*)pSub[1];
                    }
                }
                break;
            }
            pNode = (int*)pNode[1];
        }
        *pResult = nValue;
    }
    return pResult;
}

// retail 824655D0 - PROVISIONAL name: handles a "join object" record (id at pRec+2). If the object with that id exists in the global list
// and its vtable slot 0x13 returns false the result is 2. Otherwise the global's vtable slot 9 is called with pRec+1; a negative or
// non-default result is returned, else the id is sent as a 5-byte message {0xC, BE id} (type 1) to pComm and a negative send result or 1
// is returned.
int* CWNet_JoinObject_824655D0(int* pResult, char* pComm, char* pRec)
{
    char* pArg = pRec + 1;
    int* pGlobal = (int*)g_pCWNetObjectList_82D98EFC;
    int nId = *(int*)(pArg + 1);
    int* pNode = *(int**)((char*)pGlobal + 0xC);
    while (pNode != 0)
    {
        if ((int)(*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == nId)
        {
            int* pObj = (int*)pNode[2];
            if (pObj != 0)
            {
                if (!((unsigned char(*)(int*))((int*)*pObj)[0x13])(pObj))
                {
                    *pResult = 2;
                    return pResult;
                }
                pGlobal = (int*)g_pCWNetObjectList_82D98EFC;
            }
            break;
        }
        pNode = (int*)pNode[1];
    }
    int tmp[4];
    int nValue = *((int*(*)(int*, int*, char*))((int*)*pGlobal)[9])(tmp, pGlobal, pArg);
    if (nValue < 0 || nValue != g_nCWNetDefault_8308DEBC)
    {
        *pResult = nValue;
        return pResult;
    }
    unsigned int nIdBE = *(unsigned int*)(pArg + 1);
    unsigned char msg[8];
    msg[0] = 0xC;
    msg[1] = (unsigned char)(nIdBE >> 24);
    msg[2] = (unsigned char)(nIdBE >> 16);
    msg[3] = (unsigned char)(nIdBE >> 8);
    msg[4] = (unsigned char)nIdBE;
    int ret[4];
    sub_82465478(ret, pComm, 1, 0xC, msg, 5);
    *pResult = ret[0] < 0 ? ret[0] : 1;
    return pResult;
}

// retail 824656F8 - PROVISIONAL name: handles a "leave object" record (id at pRec+2). The matching object in the global list gets its
// vtable slot 0x11 called and its +0x10 counter raised by 5; then the id is echoed to pComm as a 5-byte message {0xE, BE id} (type 1).
int* CWNet_LeaveObject_824656F8(int* pResult, char* pComm, char* pRec)
{
    *pResult = g_nCWNetDefault_8308DEBC;
    int nId = *(int*)(pRec + 2);
    int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC);
    while (pNode != 0)
    {
        if ((int)(*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == nId)
        {
            int* pObj = (int*)pNode[2];
            if (pObj != 0)
            {
                ((void(*)(int*))((int*)*pObj)[0x11])(pObj);
                pObj[4] += 5;
            }
            break;
        }
        pNode = (int*)pNode[1];
    }
    unsigned int nIdBE = *(unsigned int*)(pRec + 2);
    unsigned char msg[8];
    msg[0] = 0xE;
    msg[1] = (unsigned char)(nIdBE >> 24);
    msg[2] = (unsigned char)(nIdBE >> 16);
    msg[3] = (unsigned char)(nIdBE >> 8);
    msg[4] = (unsigned char)nIdBE;
    int ret[4];
    sub_82465478(ret, pComm, 1, 0xE, msg, 5);
    *pResult = ret[0];
    return pResult;
}

extern void sub_82710108(char* pQueue, int* pEvent); // PROVISIONAL: queue push

// retail 824657D8 - PROVISIONAL name: handles a "data for object" record (id at pRec+2, payload at pRec+0xE, length at pRec+0xA008).
// Builds a 0x18-byte event {?, payload ptr, length-13, 0, 0, comm->+0x50} and passes it to the matching object's queue
// (object->+0x40 + 0x18): push (82710108) then vtable slot 5.
int* CWNet_ObjectData_824657D8(int* pResult, char* pComm, char* pRec)
{
    *pResult = g_nCWNetDefault_8308DEBC;
    int nLen = *(int*)(pRec + 0xA008);
    int nId = *(int*)(pRec + 2);
    char* pPayload = pRec + 0xE;
    int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC);
    while (pNode != 0)
    {
        if ((int)(*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == nId)
        {
            int pObj = pNode[2];
            if (pObj != 0)
            {
                int evt[6];
                char* pQueue = *(char**)(pObj + 0x40) + 0x18;
                evt[1] = (int)pPayload;
                evt[5] = *(unsigned char*)(pComm + 0x50);
                evt[3] = 0;
                evt[4] = 0;
                evt[2] = nLen - 13;
                sub_82710108(pQueue, evt);
                ((void(*)(char*, int*))((int*)*(int*)pQueue)[5])(pQueue, evt);
            }
            break;
        }
        pNode = (int*)pNode[1];
    }
    return pResult;
}

// retail 824658D0 - PROVISIONAL name: handles a "peer" record (id at pRec+2). Looks the id up in the session owner's comm list; when the
// comm and the owner's sending comm (+0x32C) both have state 5 (+0x28), echoes {7, BE id} (type 1) to pComm.
int* CWNet_PeerRecord_824658D0(int* pResult, char* pComm, char* pRec)
{
    char* pOwner = g_pSessionOwner_82DE3EA0;
    char* pFound = 0;
    *pResult = g_nCWNetDefault_8308DEBC;
    unsigned int nId = *(unsigned int*)(pRec + 2);
    for (char* pEntry = *(char**)(pOwner + 0x2BC); pEntry != 0; pEntry = *(char**)(pEntry + 4))
    {
        if (*(unsigned int*)(*(char**)(pEntry + 0xC) + 0x58) == nId)
        {
            pFound = *(char**)(pEntry + 0xC);
            break;
        }
    }
    char* pSend = *(char**)(pOwner + 0x32C);
    if (pFound != 0 && pSend != 0 && *(int*)(pFound + 0x28) == 5 && *(int*)(pSend + 0x28) == 5)
    {
        unsigned int nIdBE = *(unsigned int*)(pRec + 2);
        unsigned char msg[8];
        int ret[4];
        msg[0] = 7;
        msg[1] = (unsigned char)(nIdBE >> 24);
        msg[2] = (unsigned char)(nIdBE >> 16);
        msg[3] = (unsigned char)(nIdBE >> 8);
        msg[4] = (unsigned char)nIdBE;
        sub_82465478(ret, pComm, 1, 7, msg, 5);
        *pResult = ret[0];
    }
    return pResult;
}

extern int* sub_8246C5A8(int* pResult, char* pQueue, unsigned char nType, void* pData, unsigned int nSize, int nParam, unsigned char nFlag); // PROVISIONAL

// retail 824659D0 - PROVISIONAL name: walks a record made of length-prefixed chunks (total length at pRec+0xA008, first length at pRec+4,
// data from pRec+6). Each chunk is passed (type = its first byte) to 8246C5A8 on the owner's receiving comm object (+0x328 -> +0x6C) with
// the sender id pComm->+0x58; a negative result aborts and is returned.
int* CWNet_ParseChunks_824659D0(int* pResult, char* pComm, char* pRec)
{
    unsigned int nTotal = *(unsigned int*)(pRec + 0xA008) & 0xFFFF;
    unsigned int nLen = *(unsigned short*)(pRec + 4);
    char* pData = pRec + 6;
    unsigned int nOffset = 5;
    bool bDone = false;
    int nValue;
    do
    {
        int ret[4];
        unsigned int nChunk = nLen & 0xFFFF;
        nValue = *sub_8246C5A8(ret, (char*)*(int*)(*(char**)(g_pSessionOwner_82DE3EA0 + 0x328) + 0x6C), (unsigned char)pData[0], pData, nChunk,
                               *(int*)(pComm + 0x58), 0);
        if (nValue < 0)
        {
            *pResult = nValue;
            return pResult;
        }
        nOffset = (nOffset & 0xFFFF) + nChunk;
        nOffset &= 0xFFFF;
        pData += nChunk;
        if (nOffset == (nTotal & 0xFFFF))
            bDone = true;
        else
        {
            nLen = *(unsigned short*)pData;
            pData += 2;
            nOffset = (nOffset + 2) & 0xFFFF;
        }
    } while (!bDone);
    *pResult = g_nCWNetDefault_8308DEBC;
    return pResult;
}

extern char* g_pSyncManager_82DE3EA8;
extern void sub_8246BCC0(char* pSync, char* pData); // cSyncManager::ReceiveControlData

// retail 82465AA8 - PROVISIONAL name: forwards a control-data record to the global cSyncManager; result 2 when there is none.
int* CWNet_ForwardControlData_82465AA8(int* pResult, int nUnused, char* pData)
{
    int nDefault = g_nCWNetDefault_8308DEBC;
    if (g_pSyncManager_82DE3EA8 != 0)
    {
        sub_8246BCC0(g_pSyncManager_82DE3EA8, pData);
        *pResult = nDefault;
    }
    else
        *pResult = 2;
    return pResult;
}

extern char* g_pObjFactory_830A771C; // DAT_830A771C

// retail 82465B10 - PROVISIONAL name: handles an "object state" record (record at pRec+1: id at +1, name at +5, matrix at +0x25). Uses the
// object with that id from the global list, else spawns one from the record (result 2 if that fails), then hands pRec to the object's
// vtable slot 3.
int* CWNet_ObjectState_82465B10(int* pResult, int nUnused, char* pRec)
{
    float matrix[12];
    char name[0x20];
    char* pArg = pRec + 1;
    int nDefault = g_nCWNetDefault_8308DEBC;
    int nId = *(int*)(pArg + 1);
    int* pObj = 0;
    int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC);
    while (pNode != 0)
    {
        if ((int)(*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == nId)
        {
            pObj = (int*)pNode[2];
            break;
        }
        pNode = (int*)pNode[1];
    }
    if (pObj == 0)
    {
        float fZero = *(float*)0x820722DC;
        float fOne = *(float*)0x820722CC;
        matrix[0] = fOne; matrix[1] = fZero; matrix[2] = fZero;
        matrix[4] = fOne; matrix[5] = fZero; matrix[6] = fZero;
        matrix[8] = fOne; matrix[9] = fZero; matrix[10] = fZero;
        sub_82462E60(pArg + 0x25, matrix);
        memcpy(name, pArg + 5, 0x20);
        char* pSpawned = (char*)sub_8213B9D8(g_pObjFactory_830A771C, name, matrix, 0, 0, nId, 0, 2, fZero);
        if (pSpawned == 0)
        {
            *pResult = 2;
            return pResult;
        }
        pObj = *(int**)(pSpawned + 0xC4);
    }
    ((void(*)(int*, char*))((int*)pObj[0])[3])(pObj, pRec);
    *pResult = nDefault;
    return pResult;
}

// retail 82466468 - PROVISIONAL name: releases the owned member at +4 (vtable slot 1 on it with a stack out-buffer, then deleting dtor slot 0).
void CWNet_ReleaseMember_82466468(char* pThis)
{
    char tmp[0x20];
    int* pMember = *(int**)(pThis + 4);
    if (pMember != 0)
        ((void(*)(char*, int*))((int*)*pMember)[1])(tmp, pMember);
    pMember = *(int**)(pThis + 4);
    if (pMember != 0)
    {
        ((void(*)(int*, int))((int*)*pMember)[0])(pMember, 1);
        *(int*)(pThis + 4) = 0;
    }
}

// retail 82466780 - PROVISIONAL name: tears down the session owner / sync manager (after CWNet_Shutdown when state is not 2/4) and clears the +0x78 member's active flag.
int* CWNet_ClearSession_82466780(int* pResult, char* pThis)
{
    int nResult;
    bool bUnavailable = (g_nCWNetState_82DE3F90 == 2 || g_nCWNetState_82DE3F90 == 4);
    if (!bUnavailable)
    {
        char tmp[0x20];
        int* pRet = (int*)CWNet_Shutdown_82460D60(tmp, pThis);
        nResult = *pRet;
        if (nResult < 0)
        {
            *pResult = nResult;
            return pResult;
        }
    }
    g_pSessionOwner_82DE3EA0 = 0;
    if (g_pSyncManager_82DE3EA8 != 0)
    {
        ((void(*)(char*, int))((int*)*(int*)g_pSyncManager_82DE3EA8)[2])(g_pSyncManager_82DE3EA8, 1);
        g_pSyncManager_82DE3EA8 = 0;
    }
    char* pMember = *(char**)(pThis + 0x78);
    if (pMember != 0)
    {
        *(char*)(pMember + 0x258) = 1;
        *(int*)(pThis + 0x78) = 0;
    }
    nResult = g_nCWNetDefault_8308DEBC;
    *pResult = nResult;
    return pResult;
}

extern int g_nNetFailed_82C624B8;
extern int* sub_82467BF0(void* pRetOut, void* pComm, int nMsgId, int nType, int nNetID, void* pMessage, int nSize); // cNetCommManager::SendMsgTo

// retail 824669C0 - PROVISIONAL name: sends a 5-byte type-8 message carrying the receiving comm's +0x50 byte to the sending comm (+0x32C).
int* CWNet_SendType8_824669C0(int* pResult, char* pThis)
{
    int nResult;
    if (*(char**)(pThis + 0x32C) == 0)
    {
        nResult = g_nNetFailed_82C624B8;
    }
    else
    {
        char tmp[8];
        unsigned char msg[5];
        unsigned int b = *(unsigned char*)(*(char**)(pThis + 0x328) + 0x50);
        msg[0] = 8;
        msg[1] = (unsigned char)(b >> 24);
        *(unsigned short*)(msg + 2) = (unsigned short)(b >> 8);
        msg[4] = (unsigned char)b;
        int* pRet = sub_82467BF0(tmp, pThis, 8, 2, *(int*)(*(char**)(pThis + 0x32C) + 0x58), msg, 5);
        nResult = *pRet;
    }
    *pResult = nResult;
    return pResult;
}

// retail 82467DE0 - PROVISIONAL name: locked (+0x2C8) call of vtable slot 0x18 (+0x60); stores a non-null result through pOut.
void CWNet_LockedCreate_82467DE0(char* pThis, int* pOut, int nC, int nA, int nB)
{
    sub_82B672C4(pThis + 0x2C8);
    unsigned int nRes = ((unsigned int(*)(char*, int, int, int))((int*)*(int*)pThis)[0x18])(pThis, nA, nB, nC);
    if (nRes != 0 && pOut != 0)
        *pOut = nRes;
    sub_82B672D4(pThis + 0x2C8);
}

// retail 82467E50 - PROVISIONAL name: marks a comm as state 7 if it is in the list at +0x2BC, else (under the +0x2C8 lock) if it is in the list at +0x2A8.
void CWNet_MarkCommClosed_82467E50(char* pThis, char* pComm)
{
    char* pFound = 0;
    int* pNode = *(int**)(pThis + 0x2BC);
    if (pNode != 0)
    {
        do
        {
            if ((char*)pNode[3] == pComm)
                pFound = pComm;
            pNode = (int*)pNode[1];
        } while (pNode != 0);
        if (pFound != 0)
        {
            sub_82B672C4(pFound + 0x2C);
            *(int*)(pFound + 0x28) = 7;
            sub_82B672D4(pFound + 0x2C);
            return;
        }
    }
    sub_82B672C4(pThis + 0x2C8);
    pNode = *(int**)(pThis + 0x2A8);
    if (pNode != 0)
    {
        do
        {
            if ((char*)pNode[3] == pComm)
            {
                sub_82B672C4(pComm + 0x2C);
                *(int*)(pComm + 0x28) = 7;
                sub_82B672D4(pComm + 0x2C);
                break;
            }
            pNode = (int*)pNode[1];
        } while (pNode != 0);
        if (pNode == 0)
        {
            sub_82B672D4(pThis + 0x2C8);
            return;
        }
    }
    sub_82B672D4(pThis + 0x2C8);
}

extern void sub_8246DAE0(void* pVector, void* pItem);

// retail 82466640 - PROVISIONAL name: resets the session owner's state (flags, lists, locks, tick count, default pool of 0x32/100 and pre-grown vector at +0x300).
int* CWNet_InitSessionState_82466640(int* pResult, char* pThis)
{
    char tmp[0x20];
    CWNet_ResetSession_82460BA8(tmp, pThis, 0); // ORIGINAL BUG: retail passes an uninitialised third argument
    pThis[0x31D] = 0;
    pThis[0x31E] = 0;
    pThis[0x31C] = 0;
    int nDefault = g_nCWNetDefault_8308DEBC;
    *(int*)(pThis + 0x328) = 0;
    *(int*)(pThis + 0x32C) = 0;
    *(int*)(pThis + 0x330) = 0;
    *(int*)(pThis + 0x334) = 0;
    *(int*)(pThis + 0x338) = nDefault;
    pThis[0x321] = 0;
    pThis[0x322] = 0;
    pThis[0x323] = 0;
    pThis[0x324] = 0;
    *(int*)(pThis + 0x33C) = 0;
    *(int*)(pThis + 0x94) = 0;
    *(int*)(pThis + 0x98) = 0;
    *(int*)(pThis + 0xA4) = 0;
    *(int*)(pThis + 0x9C) = 0;
    *(int*)(pThis + 0xA0) = 0;
    *(int*)(pThis + 0xA8) = 0;
    pThis[0x325] = 0;
    *(char**)(pThis + 0x2A4) = pThis + 0xC0;
    *(char**)(pThis + 0xDC) = pThis + 0x2A0;
    *(char**)(pThis + 0x2B8) = pThis + 0xC0;
    *(char**)(pThis + 0xDC) = pThis + 0x2B4;
    sub_82B672E4(pThis + 0x2C8);
    sub_82B672E4(pThis + 0x2E4);
    pThis[0x320] = 0;
    *(int*)(pThis + 0xB0) = 0;
    *(int*)(pThis + 0xAC) = 0;
    *(int*)(pThis + 0xB8) = (int)GetTickCount();
    *(int*)(pThis + 0xBC) = 0;
    g_pSyncManager_82DE3EA8 = 0;
    *(int*)(pThis + 0x340) = 0x32;
    *(int*)(pThis + 0x344) = 100;
    for (unsigned int i = 0; ; i++)
    {
        unsigned int nCount = (*(int*)(pThis + 0x304) == 0) ? 0 : (unsigned int)((*(int*)(pThis + 0x308) - *(int*)(pThis + 0x304)) >> 2);
        if (nCount < i)
            break;
        sub_8246DAE0(pThis + 0x300, tmp);
    }
    *pResult = nDefault;
    return pResult;
}

// retail 82467248 - PROVISIONAL name: periodic time-sync ping. In state 0/2 sends a 5-byte type-9 message with the tick count (at most once a second, only while comm +0x328 is in state 5); otherwise records the tick at +0xB4.
int* CWNet_TimeSyncPing_82467248(int* pResult, char* pThis)
{
    int nState = *(int*)(pThis + 0x14);
    *pResult = g_nCWNetDefault_8308DEBC;
    if (nState == 2 || nState == 0)
    {
        char* pComm = *(char**)(pThis + 0x328);
        if (pComm != 0 && *(int*)(pComm + 0x28) == 5 && (unsigned int)((int)GetTickCount() - *(int*)(pThis + 0xAC)) > 1000)
        {
            char tmp[8];
            unsigned char msg[5];
            msg[0] = 9;
            unsigned int t = GetTickCount();
            msg[4] = (unsigned char)t;
            msg[1] = (unsigned char)(t >> 24);
            *(unsigned short*)(msg + 2) = (unsigned short)(t >> 8);
            int* pRet = sub_82467BF0(tmp, pThis, msg[0], 0, *(int*)(pThis + 0x334), msg, 5);
            *pResult = *pRet;
            *(int*)(pThis + 0xAC) = (int)GetTickCount();
            *(int*)(pThis + 0xB0) = (int)GetTickCount();
        }
    }
    else
    {
        *(int*)(pThis + 0xB4) = (int)GetTickCount();
    }
    return pResult;
}

extern int* sub_8246D760(void* pRetOut); // cSendMessageManager::ProcessSendMessages

// retail 824677D8 - PROVISIONAL name: per-frame update over the comm list at +0x2BC. Each comm in state 5 is pumped via vtable slot 9, pending sends are processed, and the per-second counters roll over; on any failure the comm is set to state 6 and the error returned.
int* CWNet_UpdateComms_824677D8(int* pResult, char* pThis)
{
    int* pNode = *(int**)(pThis + 0x2BC);
    int nResult;
    char tmp[0x10];
    while (pNode != 0)
    {
        int* pItem = pNode;
        int* pComm = (int*)pItem[3];
        pNode = (int*)pItem[1];
        if (pComm[10] == 5)
        {
            int* pRet = ((int*(*)(char*, int*))((int*)*pComm)[9])(tmp, pComm);
            nResult = *pRet;
            if (nResult < 0)
                goto fail;
        }
        if (pComm[0x1C] != 0)
        {
            int* pRet = sub_8246D760(tmp);
            nResult = *pRet;
            if (nResult < 0)
                goto fail;
        }
        if ((unsigned int)(pComm[3] + 1000) < GetTickCount())
        {
            pComm[4] = pComm[2];
            pComm[2] = 0;
            pComm[3] = (int)GetTickCount();
            pComm[6] = pComm[5];
            pComm[5] = 0;
            pComm[7] = (int)GetTickCount();
        }
        nResult = g_nCWNetDefault_8308DEBC;
        if (nResult < 0)
        {
        fail:
            *pResult = nResult;
            ((int*)pItem[3])[10] = 6;
            return pResult;
        }
    }
    *pResult = g_nCWNetDefault_8308DEBC;
    return pResult;
}

// retail 82468880 - PROVISIONAL name: sends a 5-byte type-2 message carrying pArg's id (+0x58) to the session owner's peer (+0x334).
int* CWNet_SendType2_82468880(int* pResult, char* pArg)
{
    unsigned int nId = *(unsigned int*)(pArg + 0x58);
    char* pOwner = g_pSessionOwner_82DE3EA0;
    char tmp[8];
    unsigned char msg[5];
    msg[0] = 2;
    msg[1] = (unsigned char)(nId >> 24);
    *(unsigned short*)(msg + 2) = (unsigned short)(nId >> 8);
    msg[4] = (unsigned char)nId;
    *pResult = g_nCWNetDefault_8308DEBC;
    int* pRet = sub_82467BF0(tmp, pOwner, 2, 1, *(int*)(pOwner + 0x334), msg, 5);
    *pResult = *pRet;
    return pResult;
}

// retail 82468E68 - PROVISIONAL name: initialises a 0x10C+ byte per-object sync entry (owner, object, state from object +0x44, ten 0x18-byte slots, then queries the object's vtable slot 8 to fill +0x18/+0x108).
int* CWNet_InitSyncEntry_82468E68(int* pResult, char* pEntry, int* pObj, int nOwner)
{
    char tmp[0x20];
    *(int*)pEntry = nOwner;
    *(int**)(pEntry + 8) = pObj;
    pEntry[4] = 0;
    pEntry[5] = 0;
    pEntry[7] = 0;
    *(short*)(pEntry + 0xC) = (short)pObj[0xC];
    pEntry[0xE] = *((char*)pObj + 0x26);
    bool bActive = (pObj[0x11] == 1 || pObj[0x11] == 2);
    *(int*)(pEntry + 0x14) = 0;
    if (bActive)
    {
        pEntry[6] = 1;
        *(int*)(pEntry + 0x10) = 1;
    }
    else
    {
        pEntry[6] = 0;
        *(int*)(pEntry + 0x10) = 3;
    }
    char* p = pEntry + 0x19;
    int n = 10;
    do
    {
        n--;
        *(int*)(p + 0xF) = 0;
        p[-1] = 0;
        *p = 1;
        *(int*)(p + 7) = 0;
        *(int*)(p + 3) = 1;
        p[1] = 0;
        *(short*)(p + 0xB) = 0;
        p[2] = 0;
        *(int*)(p + 0x13) = 0;
        p += 0x18;
    } while (n != 0);
    pEntry[0x108] = 0;
    ((void(*)(char*, int*, char*, char*))((int*)*pObj)[8])(tmp, pObj, pEntry + 0x108, pEntry + 0x18);
    pEntry[0x109] = 0;
    *(int*)(pEntry + 0x10C) = 0;
    *(int*)(pEntry + 0x110) = 0;
    *(int*)(pEntry + 0x114) = 0;
    *pResult = g_nCWNetDefault_8308DEBC;
    return pResult;
}

extern char* sub_8246E098(void* pList);

// retail 82469458 - PROVISIONAL name: if the object has a state (+0x40), gets a free sync entry from the list at +4 (else the last node at +0xC, entry at node+8) and initialises it. Returns the entry or 0.
char* CWNet_AddSyncEntry_82469458(char* pThis, char* pObj)
{
    char* pEntry = 0;
    if (*(int*)(pObj + 0x40) != 0)
    {
        char tmp[0x20];
        pEntry = sub_8246E098(pThis + 4);
        if (pEntry == 0)
        {
            for (int* pNode = *(int**)(pThis + 0xC); pNode != 0; pNode = (int*)pNode[1])
                pEntry = (char*)pNode + 8;
            if (pEntry == 0)
                return pEntry;
        }
        CWNet_InitSyncEntry_82468E68((int*)tmp, pEntry, (int*)pObj, (int)pThis);
    }
    return pEntry;
}

// retail 82468960 - PROVISIONAL name: handles a type-4/5 "state ack" record: stores the id/byte and advances a comm from state 3 to 4. Type 4 acts on pComm, type 5 looks the comm up by id in the list at +0x2BC; any other type goes to sub_82465C50.
int* CWNet_HandleStateAck_82468960(int* pResult, char* pComm, char* pRec)
{
    int nResult;
    if (*pRec == 4)
    {
        *(int*)(pComm + 0x58) = *(int*)(pRec + 2);
        if (*(int*)(pComm + 0x28) == 3)
        {
            int nVal = *(int*)(pRec + 6);
            *(int*)(pComm + 0x28) = 4;
            *(char*)(pComm + 0x50) = (char)nVal;
        }
    }
    else
    {
        if (*pRec != 5)
        {
            char tmp[0x20];
            int* pRet = sub_82465C50((int*)tmp, pComm, pRec);
            nResult = *pRet;
            *pResult = nResult;
            return pResult;
        }
        int* pNode = *(int**)(g_pSessionOwner_82DE3EA0 + 0x2BC);
        while (pNode != 0)
        {
            if (*(int*)(pNode[3] + 0x58) == *(int*)(pRec + 2))
            {
                char* pFound = (char*)pNode[3];
                if (pFound != 0 && *(int*)(pFound + 0x28) == 3)
                {
                    int nVal = *(int*)(pRec + 6);
                    *(int*)(pFound + 0x28) = 4;
                    *(char*)(pFound + 0x50) = (char)nVal;
                }
                break;
            }
            pNode = (int*)pNode[1];
        }
    }
    *pResult = 1;
    return pResult;
}

// retail 82468F80 - PROVISIONAL name: releases a sync entry: picks the next state (5, or 7 if the object's +0x44 is not 1/2), detaches the object and frees the per-slot memory blocks.
int* CWNet_ReleaseSyncEntry_82468F80(int* pResult, char* pEntry)
{
    int nNext;
    if (*(char**)(pEntry + 8) != 0 && !(*(int*)(*(char**)(pEntry + 8) + 0x44) == 1 || *(int*)(*(char**)(pEntry + 8) + 0x44) == 2))
    {
        nNext = 7;
        *(int*)(pEntry + 0x10) = 7;
    }
    else
    {
        nNext = 5;
    }
    *(int*)(pEntry + 0x14) = nNext;
    *(int*)(pEntry + 8) = 0;
    pEntry[7] = 0;
    if (pEntry[0x108] != 0)
    {
        char* pSlot = pEntry + 0x2C;
        int i = 0;
        do
        {
            char* pMem = *(char**)pSlot;
            if (pMem != 0)
            {
                char blk[0x20];
                cMemoryBlock_ctor_PROVISIONAL(blk, pMem, 1);
                cMemoryBlock_Deallocate_PROVISIONAL(blk);
                *(int*)pSlot = 0;
            }
            i++;
            pSlot += 0x18;
        } while (i < (int)(unsigned char)pEntry[0x108]);
    }
    *pResult = g_nCWNetDefault_8308DEBC;
    return pResult;
}

extern int* sub_82464E98(int* pRetOut, char* pComm); // cNetComm::CreateReceivedMessageBuffer
extern int* sub_82464F80(int* pRetOut, char* pComm); // cNetComm::CreateSendMessageManager

// retail 82468C80 - PROVISIONAL name: attaches a comm described by a connect record (+0 byte, +4 comm, +8 receive flag, +9 send flag, +0xC id). Receivers get a received-message buffer and become the receiving comm (+0x328); the others get a send message manager and a vtable slot 2 call. Senders become the sending comm (+0x32C).
int* CWNet_AttachComm_82468C80(int* pResult, char* pThis, int* pRec)
{
    char* pComm = (char*)pRec[1];
    char tmp[0x20];
    pComm[0x50] = (char)pRec[0];
    pComm[0x51] = *((char*)pRec + 9);
    pComm[0x52] = *(char*)(pRec + 2);
    *(int*)(pComm + 0x58) = pRec[3];
    if (*(char*)(pRec + 2) != 0)
    {
        *(char**)(pThis + 0x328) = pComm;
        *(int*)(pThis + 0x330) = pRec[3];
        int* pRet = sub_82464E98((int*)tmp, pComm);
        if (*pRet < 0)
        {
            *pResult = g_nNetFailed_82C624B8;
            return pResult;
        }
    }
    else
    {
        int* pRet = sub_82464F80((int*)tmp, pComm);
        if (*pRet < 0)
        {
            *pResult = g_nNetFailed_82C624B8;
            return pResult;
        }
        pRet = ((int*(*)(char*, char*))((int*)*(int*)pComm)[2])(tmp, pComm);
        if (*pRet < 0)
        {
            *pResult = g_nNetFailed_82C624B8;
            return pResult;
        }
    }
    if (*((char*)pRec + 9) != 0)
    {
        int nId = pRec[3];
        *(char**)(pThis + 0x32C) = pComm;
        *(int*)(pThis + 0x334) = nId;
    }
    if (*(char*)(pRec + 2) != 0 && *((char*)pRec + 9) != 0)
    {
        pThis[0x321] = 1;
        pThis[8] = 1;
    }
    *pResult = g_nCWNetDefault_8308DEBC;
    return pResult;
}

// retail 82461260 - PROVISIONAL name: opens the "NetworkLog" .txt log (buffer 0x7FFF) and stores it at +0x78.
void CWNet_OpenNetworkLog_82461260(char* pThis)
{
    std::wstring sFileName;
    sFileName.assign(Fun_Runtime::BuildLogfileName(Fun_Runtime::cString(L"NetworkLog"), Fun_Runtime::cString(L".txt")).c_str());
    *reinterpret_cast<Fun_Runtime::cLog**>(pThis + 0x78) = &Fun_Runtime::cLog::AddNewLog(sFileName.c_str(), 0x7fff);
}

extern void sub_82461F78(char* pThis, int* pRead, int* pWrite, int* pExcept); // retail 82461F78 (builds the three fd sets)
extern int sub_829296E0(int nSocket, void* pAddr, int* pAddrLen); // retail 829296E0 (accept)

// retail 824617A8 - PROVISIONAL name: one poll step of the listening/discovery sockets. Selects (3 s) on the sets built by 82461F78; a
// pending connection on the listen socket (+0x7C of the global) is accepted and its two sockets subscribed to the global events (a
// negative result is returned), then a pending broadcast datagram (+0x78) with id 0x3E9 and the matching key is answered through
// CWNet_BroadcastAdvert_82462BD0. A select/accept/receive failure clears the global's +9 flag and returns the failure default.
int* sub_824617A8(int* pResult, char* pThis)
{
    int aTimeout[2];
    int aRead[0x44];
    int aWrite[0x44];
    int aExcept[0x44];
    int aAddr[4];
    int aTemp[2];
    int nAddrLen;
    char aBuffer[0x400];
    unsigned int aHeader[4];
    int nValue;
    aTimeout[0] = 3;
    aTimeout[1] = 0;
    char* pGlobal = g_pCWNetSocketOwner_82DE3E98;
    if (*(int*)(pGlobal + 0x7c) != -1)
    {
        sub_82461F78(pThis, aRead, aWrite, aExcept);
        if (sub_829296F8(0, aRead, aWrite, aExcept, aTimeout) == -1)
            goto Failed;
        if (sub_829297C8(*(int*)(g_pCWNetSocketOwner_82DE3E98 + 0x7c), aRead) != 0)
        {
            nAddrLen = 0x10;
            int nSocket = sub_829296E0(*(int*)(g_pCWNetSocketOwner_82DE3E98 + 0x7c), aAddr, &nAddrLen);
            if (nSocket == -1)
                goto Failed;
            nValue = *cSockets_AcceptConnection_82461E60((unsigned int*)aTemp, g_pCWNetSocketOwner_82DE3E98, nSocket, aAddr);
            if (nValue < 0)
                goto Done;
            nValue = sub_82929788(*(int*)(*(char**)(pThis + 0x88) + 8), g_CWNetSockets_82D98EE8[0], 1);
            if (nValue < 0)
                goto Done;
            nValue = sub_82929788(*(int*)(*(char**)(pThis + 0x88) + 0xc), g_CWNetSockets_82D98EE8[1], 1);
            if (nValue < 0)
                goto Done;
        }
        if (pThis[0x10] != 0 && pThis[5] == 0
            && sub_829297C8(*(int*)(g_pCWNetSocketOwner_82DE3E98 + 0x78), aRead) != 0)
        {
            nAddrLen = 0x10;
            if (sub_82929730(*(int*)(pThis + 0x78), aBuffer, 0x400, 0, aAddr, &nAddrLen) == -1)
                goto Failed;
            memcpy(aHeader, aBuffer, 0x10);
            if (aHeader[0] == 0x3e9 && aHeader[3] == *(unsigned int*)pThis)
            {
                unsigned long long nQuad = ((unsigned long long)aHeader[1] << 32) | aHeader[2];
                CWNet_BroadcastAdvert_82462BD0(aTemp, (int)g_pCWNetSocketOwner_82DE3E98, (int)aAddr, &nQuad);
            }
        }
    }
    nValue = g_nCWNetDefault_8308DE8C;
    goto Done;
Failed:
    sub_829297A8();
    if (g_pCWNetSocketOwner_82DE3E98 != 0)
        g_pCWNetSocketOwner_82DE3E98[9] = 0;
    nValue = g_nCWNetSendFailed_82C62484;
Done:
    *pResult = nValue;
    return pResult;
}

// retail 824636A0 - PROVISIONAL name: sets the flag bytes at +0x20 and +0x1E to 1
void CWNet_SetReadyFlags_824636A0(char* pThis)
{
    *(unsigned char*)(pThis + 0x20) = 1;
    *(unsigned char*)(pThis + 0x1E) = 1;
}

// retail 824636B0 - PROVISIONAL name: result is 1 when the flag byte at +0x1E is set, else the default code 8308DEBC
void CWNet_RetFlagResult_824636B0(int* pResult, char* pThis)
{
    if (*(unsigned char*)(pThis + 0x1E) != 0)
    {
        *pResult = 1;
        return;
    }
    *pResult = g_nCWNetDefault_8308DEBC;
}

// winsock FD_SET on a 64-entry set laid out as {count, sockets[64]}
static __inline void FdSet_82461F78(unsigned int nSocket, unsigned int* pSet)
{
    unsigned int i;
    for (i = 0; i < pSet[0]; i++)
        if (pSet[i + 1] == nSocket)
            break;
    if (i == pSet[0] && pSet[0] < 64)
    {
        pSet[i + 1] = nSocket;
        pSet[0]++;
    }
}

// retail 82461F78 - PROVISIONAL name: builds the read and except sets from the manager's two listening sockets
// (+0x7C, +0x78); the write set is only cleared.
void cSockets_BuildSets_82461F78(char* pThis, unsigned int* pRead, unsigned int* pWrite, unsigned int* pExcept)
{
    char* pManager = g_pCWNetSocketOwner_82DE3E98;
    pRead[0] = 0;
    pWrite[0] = 0;
    pExcept[0] = 0;
    if (*(unsigned int*)(pManager + 0x7C) != 0xFFFFFFFF)
    {
        FdSet_82461F78(*(unsigned int*)(pManager + 0x7C), pRead);
        FdSet_82461F78(*(unsigned int*)(pManager + 0x7C), pExcept);
    }
    if (*(unsigned int*)(pManager + 0x78) != 0xFFFFFFFF)
    {
        FdSet_82461F78(*(unsigned int*)(pManager + 0x78), pRead);
        FdSet_82461F78(*(unsigned int*)(pManager + 0x78), pExcept);
    }
}
