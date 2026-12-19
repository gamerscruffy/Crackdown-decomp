// z:\rtw\depts\prog\libraries\shared\replay\cReplayBinIn.cpp (part: the buffered read helpers; class layout PROVISIONAL, raw offsets)
#include <string.h>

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
