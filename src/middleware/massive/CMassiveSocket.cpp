// Massive ad client SDK (third-party); PROVISIONAL raw-offset model of the TCP socket wrapper (SOCKET at +0x14).
// PROVISIONAL class name: no name string found; owner inferred from the CRequestProcessor send/recv/poll callers.
extern int sub_829296F8(int nfds, void* pRead, void* pWrite, void* pExcept, void* pTimeout); // select
extern int sub_82929718(int sock, void* pBuf, int nLen, int nFlags);                         // recv
extern int sub_829297A8();                                                                   // WSAGetLastError

struct MassiveFdSet { unsigned count; unsigned array[1]; };
struct MassiveTimeval { int sec; int usec; };

// retail 82AA35E0 - PROVISIONAL name: poll the socket for readability with a zero timeout
bool AI_CMassiveSocket_HasData_82AA35E0(char* pThis)
{
    MassiveFdSet readSet;
    MassiveTimeval timeout;
    readSet.count = 1;
    readSet.array[0] = *(unsigned*)(pThis + 0x14);
    timeout.sec = 0;
    timeout.usec = 0;
    int nResult = sub_829296F8(0, &readSet, 0, 0, &timeout);
    return nResult != -1 && nResult != 0;
}

// retail 82AA3688 - PROVISIONAL name: recv() on the wrapped socket
int AI_CMassiveSocket_Recv_82AA3688(char* pThis, void* pBuf, int nLen)
{
    return sub_82929718(*(int*)(pThis + 0x14), pBuf, nLen, 0);
}

// retail 82AA36B8 - PROVISIONAL name: classify the last socket error; returns 1 if fatal, 0 if retryable
int AI_CMassiveSocket_IsFatalError_82AA36B8(char* pThis)
{
    int nErr = sub_829297A8();
    if (nErr == 0x2733) // WSAEWOULDBLOCK
        return 0;
    if (nErr == 0x2736) // WSAENOTSOCK: invalidate the handle
        *(int*)(pThis + 0x14) = -1;
    else if (nErr != 0x2745 && nErr != 0x2746 && nErr == 0x2748)
        return 0;
    return 1;
}

extern int sub_829295E0(int af, int type, int proto);                                   // socket
extern int sub_82929618(int sock, unsigned cmd, void* pArg);                            // ioctlsocket
extern int sub_82929630(int sock, int level, int opt, const void* pVal, int nLen);      // setsockopt
extern int sub_82929650(int sock, int level, int opt, void* pVal, int* pLen);           // getsockopt
extern int sub_829296B8(int sock, const void* pAddr, int nLen);                         // connect

struct MassiveSockAddrIn { short family; unsigned short port; unsigned addr; char zero[8]; };

// retail 82AA3770 - PROVISIONAL name: create a non-blocking TCP socket and start connecting; 1 on success/in progress
int AI_CMassiveSocket_Connect_82AA3770(char* pThis, unsigned nAddr, unsigned short nPort, int nSendBuf, int nRecvBuf)
{
    MassiveSockAddrIn sa;
    sa.family = 2; // AF_INET
    sa.port = nPort;
    sa.addr = nAddr;
    *(unsigned*)(pThis + 0x18) = nAddr;
    *(unsigned short*)(pThis + 0x1C) = nPort;
    if (*(int*)(pThis + 0x14) == -1)
    {
        int nSock = sub_829295E0(2, 1, 6);
        *(int*)(pThis + 0x14) = nSock;
        if (nSock != -1)
        {
            unsigned nNonBlocking = 1;
            sub_82929618(nSock, 0x8004667E, &nNonBlocking); // FIONBIO
            sub_82929630(*(int*)(pThis + 0x14), 0xFFFF, 0x1001, &nSendBuf, 4); // SO_SNDBUF
            sub_82929630(*(int*)(pThis + 0x14), 0xFFFF, 0x1002, &nRecvBuf, 4); // SO_RCVBUF
            int nLen = 4;
            int nSendOut = 0, nRecvOut = 0;
            sub_82929650(*(int*)(pThis + 0x14), 0xFFFF, 0x1001, &nSendOut, &nLen);
            sub_82929650(*(int*)(pThis + 0x14), 0xFFFF, 0x1002, &nRecvOut, &nLen);
            int nRet = sub_829296B8(*(int*)(pThis + 0x14), &sa, 0x10);
            if (nRet != -1 || AI_CMassiveSocket_IsFatalError_82AA36B8(pThis) == 0)
                return 1;
        }
    }
    return 0;
}

extern int sub_829295F8(int sock); // closesocket

// retail 82AA38B0 - PROVISIONAL name: close the socket; 1 if closed cleanly (or error was retryable)
int AI_CMassiveSocket_Close_82AA38B0(char* pThis)
{
    if (*(int*)(pThis + 0x14) == -1)
    {
        *(int*)(pThis + 0x14) = -1;
    }
    else
    {
        int nRet = sub_829295F8(*(int*)(pThis + 0x14));
        *(int*)(pThis + 0x14) = -1;
        if (nRet != -1 || AI_CMassiveSocket_IsFatalError_82AA36B8(pThis) == 0)
            return 1;
    }
    return 0;
}
