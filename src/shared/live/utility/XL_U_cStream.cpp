// z:\rtw\depts\prog\libraries\shared\live\Utility/XL_U_cStream.cpp (path from retail string at 820AC460)
#include "fundamental/Memory.h"
#include "live/utility/XL_U_cStream.h"
#include <string.h>

namespace Live
{

// Growable byte buffer (class name and layout PROVISIONAL): data pointer at +0, used size at +4.
struct cStreamBuffer
{
    unsigned char* m_pData;
    unsigned m_nSize;

    void Append(const void* pSrc, unsigned nLen); // retail 8243B6D0
};

// retail 8243B6D0: allocate old+new bytes, copy both, free the old block
void cStreamBuffer::Append(const void* pSrc, unsigned nLen)
{
    unsigned char* pNew = new (eMem_XboxLive, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\Utility/XL_U_cStream.cpp", 0x31)
        unsigned char[m_nSize + nLen];
    if (m_nSize != 0)
        memcpy(pNew, m_pData, m_nSize);
    memcpy(pNew + m_nSize, pSrc, nLen);
    if (m_nSize > 0 && m_pData != 0)
    {
        Fun_Runtime::cMemoryBlock block(m_pData, (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
        m_pData = 0;
    }
    m_pData = pNew;
    m_nSize = m_nSize + nLen;
}

extern int sub_829296E0(int nSocket, int a, int b);
extern void sub_829297A8();
extern void* sub_8243B988(void* pThis, int nSocket, int nFlag);
extern int sub_829295E0(int nFamily, int nType, int nProtocol);    // socket
extern int sub_829296A0(int nSocket, const void* pName, int nLen); // bind
extern int sub_82929618(int nSocket, long nCommand, unsigned long* pArg); // ioctlsocket
extern int sub_829296D0(int nSocket, int nBacklog);                // listen

// retail 8243B868: non-blocking TCP listening socket on nPort
void cStreamListener::Listen(int nPort)
{
    m_nSocket = sub_829295E0(2, 1, 6);
    struct
    {
        short m_nFamily;
        unsigned short m_nPort;
        unsigned long m_nAddress;
        char m_Zero[8]; // ORIGINAL BUG: left uninitialised
    } address;
    address.m_nPort = (unsigned short)nPort;
    address.m_nFamily = 2;
    address.m_nAddress = 0;
    sub_829296A0(m_nSocket, &address, sizeof(address));
    unsigned long nNonBlocking = 1;
    sub_82929618(m_nSocket, 0x8004667E, &nNonBlocking);
    sub_829296D0(m_nSocket, 0x7FFFFFFF);
}

// retail 8243B900 (the 829296E0 call looks like accept(socket, 0, 0); -1 means failure)
void* cStreamListener::Accept()
{
    int nClient = sub_829296E0(m_nSocket, 0, 0);
    if (nClient == -1)
    {
        sub_829297A8();
        return 0;
    }
    void* pMem = new (eMem_XboxLive, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\Utility/XL_U_cStream.cpp", 0xD6) char[0x70];
    if (pMem == 0)
        return 0;
    return sub_8243B988(pMem, nClient, 1);
}

// retail 8243C2A8 - PROVISIONAL name: this-adjusting thunk of the 0x70-byte connection object built by Accept (its cStreamBuffer sits at +0x58)
void cStreamConnection_Thunk_8243C2A8(char* pThis, const void* pSrc, unsigned nLen)
{
    reinterpret_cast<cStreamBuffer*>(pThis + 0x58)->Append(pSrc, nLen);
}

} // namespace Live
