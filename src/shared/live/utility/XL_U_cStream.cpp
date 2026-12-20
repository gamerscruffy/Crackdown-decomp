// z:\rtw\depts\prog\libraries\shared\live\Utility/XL_U_cStream.cpp (path from retail string at 820AC460)
#include "fundamental/Memory.h"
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

// PROVISIONAL name and layout: a listening socket wrapper (handle at +0x8) that hands out connection objects.
struct cStreamListener
{
    unsigned char m_Unknown00[8];
    int m_nSocket; // +0x08

    void* Accept(); // retail 8243B900
};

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

} // namespace Live
