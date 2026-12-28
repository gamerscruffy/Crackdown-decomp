// z:\rtw\depts\prog\libraries\shared\replay\cReplayBinIn.cpp (part: the buffered read helpers; class layout PROVISIONAL, raw offsets)
#include <string.h>
#include <xtl.h>
#include "fundamental/Memory.h"
#include "fundamental/cFile.h"

class cReplayBinIn
{
public:
    void Peek(void* pDest, unsigned int nSize); // retail 82536AB0 (PROVISIONAL name): copies without consuming
    void Read(void* pDest, unsigned int nSize); // retail 82536B40 (PROVISIONAL name): copies and consumes, counting bytes read

private:
    char* m_pUnknown00[2];       // +0x00..0x07 not modeled
    char* m_pBufferEnd;          // +0x08
    char* m_pBufferCur;          // +0x0C
    char m_Unknown10[0x20 - 0x10];
    int m_nBytesRead;            // +0x20
public:
    char m_Unknown24[4];         // +0x24
    int m_nUnknown28;            // +0x28 (set from a 0xFF 0xFE marker record; PROVISIONAL)
};

extern void cReplayBinIn_Refill(void* pThis);       // retail 82536C18 (asserts m_InputFile.IsOpen())
extern char cReplayBinIn_IsAtEnd(void* pThis);      // retail 82536D60 (PROVISIONAL name): true when no more data can be loaded

// retail 82536AB0
void cReplayBinIn::Peek(void* pDest, unsigned int nSize)
{
    if ((unsigned int)(m_pBufferEnd - m_pBufferCur) < nSize)
    {
        do
        {
            if (cReplayBinIn_IsAtEnd(this))
            {
                memset(pDest, 0, nSize);
                return;
            }
            cReplayBinIn_Refill(this);
        } while ((unsigned int)(m_pBufferEnd - m_pBufferCur) < nSize);
    }
    memcpy(pDest, m_pBufferCur, nSize);
}

// retail 82536B40
void cReplayBinIn::Read(void* pDest, unsigned int nSize)
{
    int nTotal = (int)nSize;
    while (nSize != 0)
    {
        if (cReplayBinIn_IsAtEnd(this))
        {
            memset(pDest, 0, nSize);
            return;
        }
        if (nSize < (unsigned int)(m_pBufferEnd - m_pBufferCur))
        {
            memcpy(pDest, m_pBufferCur, nSize);
            m_pBufferCur += nSize;
            m_nBytesRead += nTotal;
            return;
        }
        memcpy(pDest, m_pBufferCur, m_pBufferEnd - m_pBufferCur);
        unsigned int nAvail = (unsigned int)(m_pBufferEnd - m_pBufferCur);
        pDest = (char*)pDest + nAvail;
        m_pBufferCur = m_pBufferEnd;
        nSize -= nAvail;
        cReplayBinIn_Refill(this);
    }
    m_nBytesRead += nTotal;
}

// PROVISIONAL class: wraps a cReplayBinIn (pointer at +4); owner of retail 82536DE8 / 82536EF0 (neighbours of cReplayBinIn.cpp).
class cReplayBinInReader
{
public:
    void SkipMarker();                                       // retail 82536DE8 (PROVISIONAL name)
    bool MatchesMarker();                                    // retail 82536E78 (PROVISIONAL name)
    void ReadForClient(void* pDest, unsigned int nSize);     // retail 82536EF0 (PROVISIONAL name; "Client '%d' attempted to read data intended for client '%d'")
private:
    int m_nUnknown00;
    cReplayBinIn* m_pInput;                                  // +0x04
};

void cReplayBinInReader::SkipMarker()
{
    unsigned char aBuf[8];
    m_pInput->Peek(aBuf, 1);
    if (aBuf[0] == 0xFF)
    {
        m_pInput->Peek(aBuf, 2);
        if (aBuf[1] == 0xFE)
        {
            m_pInput->Read(aBuf, 2);
            m_pInput->Read(aBuf, 4);
            m_pInput->m_nUnknown28 = *(int*)aBuf;
        }
    }
}

// retail 82536E78 - PROVISIONAL name: false at end of data, else skips a marker record and compares the stream's marker value with ours.
bool cReplayBinInReader::MatchesMarker()
{
    if (cReplayBinIn_IsAtEnd(m_pInput) == 0)
    {
        SkipMarker();
        return m_pInput->m_nUnknown28 == m_nUnknown00;
    }
    return false;
}

void cReplayBinInReader::ReadForClient(void* pDest, unsigned int nSize)
{
    unsigned char aBuf[8];
    SkipMarker();
    m_pInput->Peek(aBuf, 1);
    if (aBuf[0] == 0xFF)
    {
        m_pInput->Peek(aBuf, 2);
        if (aBuf[1] == 0xFF)
            m_pInput->Read(aBuf, 1);
    }
    m_pInput->Read(pDest, nSize);
}

// retail 82536C18: wraps to the start when the buffer is drained, else compacts or doubles it, then reads more.
void cReplayBinIn_Refill(void* pThis)
{
    char* p = (char*)pThis;
    char*& pBuffer = *(char**)(p + 0x4);
    char*& pEnd = *(char**)(p + 0x8);
    char*& pCur = *(char**)(p + 0xC);
    unsigned int& nSize = *(unsigned int*)(p + 0x10);
    if (pEnd == pCur)
    {
        pCur = pBuffer;
        pEnd = pBuffer;
    }
    if (pCur > pBuffer)
    {
        memcpy(pBuffer, pCur, pEnd - pCur);
        pEnd = pBuffer - pCur + pEnd;
        pCur = pBuffer;
    }
    else if (pEnd == pBuffer + nSize)
    {
        unsigned int nNewSize = nSize * 2;
        char* pNew = (char*)operator new(nNewSize, (eMemType)0x23, "z:\\rtw\\depts\\prog\\libraries\\shared\\replay\\cReplayBinIn.cpp", 0xc4);
        unsigned int nUsed = (unsigned int)(pEnd - pCur);
        memcpy(pNew, pCur, nUsed);
        if (pBuffer)
        {
            Fun_Runtime::cMemoryBlock block(pBuffer, (Fun_Runtime::eMemCtorType)1);
            block.Deallocate();
            pBuffer = 0;
        }
        pBuffer = pNew;
        pCur = pNew;
        pEnd = pNew + nUsed;
        nSize = nNewSize;
    }
    DWORD nRead = 0;
    ReadFile(*(HANDLE*)(p + 0x18), pEnd, (DWORD)(pBuffer - pEnd + nSize), &nRead, 0);
    if (((Fun_Runtime::cFile*)(p + 0x14))->IsEOF())
        *(bool*)(p + 0x24) = true;
    pEnd += nRead;
}

// retail 82536D60 - PROVISIONAL name: when the buffer is empty, refills until data arrives; returns 1 if the input is exhausted.
char cReplayBinIn_IsAtEnd(void* pThis)
{
    char* p = (char*)pThis;
    char*& pEnd = *(char**)(p + 0x8);
    char*& pCur = *(char**)(p + 0xC);
    if (pCur == pEnd)
    {
        do
        {
            cReplayBinIn_Refill(pThis);
            if (*(char*)(p + 0x24) != 0 && pCur == pEnd)
                return 1;
        } while (pCur == pEnd);
    }
    return 0;
}

extern char Vtbl_820C6674[]; // retail 820C6674 (cReplayBinIn vtable)
extern char Vtbl_82088280[]; // retail 82088280 (embedded cFile vtable)

// retail 82536A10 (cReplayBinIn dtor body; PROVISIONAL free-function form, called from DeletingDtor_825369A8)
void sub_82536A10(void* pThis)
{
    int* p = (int*)pThis;
    p[0] = (int)Vtbl_820C6674;
    if (static_cast<unsigned int>(p[1]) != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)p[1], (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        p[1] = 0;
    }
    p[3] = 0;
    p[2] = 0;
    p[4] = 0;
    p[10] = 2;
    // embedded cFile at +0x14: Close(), then its dtor (which closes again)
    int* pFile = p + 5;
    if (pFile[1] != -1)
    {
        CloseHandle((HANDLE)pFile[1]);
        pFile[1] = -1;
    }
    pFile[0] = (int)Vtbl_82088280;
    if (pFile[1] != -1)
    {
        CloseHandle((HANDLE)pFile[1]);
        pFile[1] = -1;
    }
}
