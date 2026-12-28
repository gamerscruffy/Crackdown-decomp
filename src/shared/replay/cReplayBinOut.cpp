// z:\rtw\depts\prog\libraries\shared\replay\cReplayBinOut.cpp (part: the buffered write helper; class layout PROVISIONAL, raw offsets)
#include <string.h>
#include "fundamental/Memory.h"

extern bool sub_8237A480(void* pFile, const void* pData, unsigned int nSize); // retail 8237A480 (cFile::Write)
extern void sub_82537050(void* pThis);                                        // retail 82537050 (flushes the buffer to the file)

extern char Vtbl_820C6678[]; // retail 820C6678
extern char Vtbl_82088280[]; // retail 82088280 (embedded cFile vtable)
extern void CloseHandle_82742480(void* h); // retail 82742480
extern void sub_825371F8(void* pThis);

// retail 82536FD8 (cReplayBinOut dtor body; PROVISIONAL free-function form)
void sub_82536FD8(void* pThis)
{
    int* p = (int*)pThis;
    p[0] = (int)Vtbl_820C6678;
    if (static_cast<unsigned int>(p[2]) > static_cast<unsigned int>(p[1]))
        sub_82537050(pThis);
    sub_825371F8(pThis);
    int* pFile = p + 4;
    pFile[0] = (int)Vtbl_82088280;
    if (pFile[1] != -1)
    {
        CloseHandle_82742480((void*)pFile[1]);
        pFile[1] = -1;
    }
}

class cReplayBinOut
{
public:
    void Write(const void* pData, unsigned int nSize); // retail 825370E0 (PROVISIONAL name)
    bool Flush();                                      // retail 82537050 (PROVISIONAL name)

private:
    int m_nUnknown00;
    char* m_pBufferStart;    // +0x04
    char* m_pBufferCur;      // +0x08
    int m_nBufferSize;       // +0x0C (0 = unbuffered, write straight to the file)
    char m_File[4];          // +0x10 embedded cFile (PROVISIONAL size)
    int m_hFile;             // +0x14 file handle, -1 when closed
    char m_Unknown18[4];
    int m_nBytesWritten;     // +0x1C
};

// retail 825370E0
void cReplayBinOut::Write(const void* pData, unsigned int nSize)
{
    int nTotal = (int)nSize;
    if (m_nBufferSize == 0)
    {
        if (m_hFile != -1)
            sub_8237A480(m_File, pData, nSize);
    }
    else if (nSize != 0)
    {
        do
        {
            unsigned int nRemain = (unsigned int)(m_pBufferStart - m_pBufferCur) + m_nBufferSize;
            if (nSize <= nRemain)
            {
                memcpy(m_pBufferCur, pData, nSize);
                m_pBufferCur += nSize;
                m_nBytesWritten += nTotal;
                return;
            }
            memcpy(m_pBufferCur, pData, nRemain);
            pData = (const char*)pData + nRemain;
            nSize -= nRemain;
            m_pBufferCur += nRemain;
            Flush();
            memset(m_pBufferStart, 0, m_nBufferSize);
            m_pBufferCur = m_pBufferStart;
        } while (nSize != 0);
    }
    m_nBytesWritten += nTotal;
}

// retail 825371F8 (closes the file and frees the buffer; PROVISIONAL free-function form)
void sub_825371F8(void* pThis)
{
    int* p = (int*)pThis;
    int* pFile = p + 4;
    if (pFile[1] != -1)
    {
        CloseHandle_82742480((void*)pFile[1]);
        pFile[1] = -1;
    }
    void* pBuf = (void*)p[1];
    int zero = 0;
    if (pBuf)
    {
        Fun_Runtime::cMemoryBlock block(pBuf, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        p[1] = zero;
    }
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    p[8] = 2;
}
