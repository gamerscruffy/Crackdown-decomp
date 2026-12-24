// cAIFileIO: AI file reader/writer helper. Retail path:
// \Rtw\Depts\Prog\Libraries\Shared\Ai\cAIFileIO.cpp
// Only the fields used so far are modelled; endian-swaps values when the two flags at +8/+0xC differ.

#include "fundamental/Memory.h"

extern void sub_82187058(void* pThis); // PROVISIONAL cAIFileIO-related destroy body
extern int sub_82742D18(void* hFile, void* pBuf, unsigned nBytes, unsigned* pRead, void* pOverlapped); // ReadFile
extern void sub_82187ED0(void* pBuffered, void* pBuf, int nOffset, unsigned nBytes); // buffered read (declared only)
extern int sub_82743F30(void* hFile, const void* pBuf, unsigned nBytes, unsigned* pWritten, void* pOverlapped); // WriteFile

class cAIFileIO
{
public:
    unsigned Read(void* pBuf, unsigned nBytes); // retail 82187158 PROVISIONAL name
    void WriteU32(unsigned value); // retail 821871E0
    void WriteFloat(float value);  // retail 82187248

    int m_Unknown0;
    void* m_hFile;      // +4 PROVISIONAL name
    int m_nEndianA;     // +8 PROVISIONAL name
    int m_nEndianB;     // +0xC PROVISIONAL name
    char m_Buffered[0x8C - 0x10 + 0x10]; // +0x10: buffered-reader state (unmodeled)
    int m_nBytesRead;   // +0x9C PROVISIONAL name
    bool m_bBuffered;   // +0xA0 PROVISIONAL name
};

unsigned cAIFileIO::Read(void* pBuf, unsigned nBytes)
{
    if (m_bBuffered)
    {
        sub_82187ED0(m_Buffered, pBuf, -1, nBytes);
        m_nBytesRead += nBytes;
        return nBytes;
    }
    unsigned nRead = 0;
    sub_82742D18(m_hFile, pBuf, nBytes, &nRead, 0);
    return nRead;
}

void cAIFileIO::WriteU32(unsigned value)
{
    unsigned written;
    if (m_nEndianA != m_nEndianB)
    {
        unsigned char* p = (unsigned char*)&value;
        unsigned char t = p[0];
        p[0] = p[3];
        p[3] = t;
        t = p[1];
        p[1] = p[2];
        p[2] = t;
    }
    sub_82743F30(m_hFile, &value, 4, &written, 0);
}

void cAIFileIO::WriteFloat(float value)
{
    unsigned written;
    if (m_nEndianA != m_nEndianB)
    {
        unsigned char* p = (unsigned char*)&value;
        unsigned char t = p[0];
        p[0] = p[3];
        p[3] = t;
        t = p[1];
        p[1] = p[2];
        p[2] = t;
    }
    sub_82743F30(m_hFile, &value, 4, &written, 0);
}

extern "C" int CloseHandle(void* hObject);
namespace std { class ios_base { public: void clear(int nState, bool bReraise); }; }
extern char Vtbl_8207CC3C[], Vtbl_82088280[];

// retail 821870C8 PROVISIONAL name: destructor body of the file stream. The stream part (virtual-base ios_base at +0x10 + vbase offset)
// is cleared, the buffer part at +0x10 is destroyed, then the file handle at +4 is closed.
void cAIFileIO_DtorBody_821870C8(char* pThis)
{
    *reinterpret_cast<void**>(pThis) = Vtbl_8207CC3C;
    char* pStream = pThis + 0x10;
    int nVbase = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pStream) + 4);
    std::ios_base* pIos = reinterpret_cast<std::ios_base*>(pStream + nVbase);
    int nFlags = *reinterpret_cast<int*>(reinterpret_cast<char*>(pIos) + 0x28);
    pIos->clear(nFlags == 0, false);
    sub_82187058(pStream);
    *reinterpret_cast<void**>(pThis) = Vtbl_82088280;
    if (*reinterpret_cast<void**>(pThis + 4) != reinterpret_cast<void*>(-1))
    {
        CloseHandle(*reinterpret_cast<void**>(pThis + 4));
        *reinterpret_cast<int*>(pThis + 4) = -1;
    }
}

// retail 82187D88: scalar deleting destructor thunk, adjusts this by -0x54 (PROVISIONAL name).
void* cAIFileIO_DeletingDtorThunk(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x54;
    sub_82187058(pBase);
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}
