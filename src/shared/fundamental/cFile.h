// z:\rtw\depts\prog\libraries\shared\fundamental\cFile.h (cFile.cpp is a real source file; header name inferred)
// Thin wrapper over a Win32 file HANDLE with endian-aware reads/writes. Retail 8237A170..8237AC90.
// Class name from the 2007 Release assert "cFile::DoesFileExist(m_sLogDirName.c_str())"; the other method
// names are provisional. The Release build asserts "IsOpen()" and "B!=0" in cFile.cpp.
#ifndef CFILE_H
#define CFILE_H

#include <xtl.h>

namespace Fun_Runtime
{

class cString;
class cStringc;

// Byte order of the data in the file. Reads/writes byte-swap unless it is eByteOrder_Native
// (big-endian, value 1). Names provisional.
enum eByteOrder
{
    eByteOrder_Swapped = 0, // little-endian (PC-authored) data
    eByteOrder_Native = 1
};

// 0x0c bytes; vtable retail 82088280 (one slot: the deleting destructor).
// Reverses the bytes of v in place (unrolled: [0]<->[n-1], [1]<->[n-2], ...). Inlined everywhere.
template <typename T>
static inline void SwapBytes(T& v)
{
    unsigned char* p = (unsigned char*)&v;
    for (unsigned int i = 0; i < sizeof(T) / 2; i++)
    {
        unsigned char c = p[i];
        p[i] = p[sizeof(T) - 1 - i];
        p[sizeof(T) - 1 - i] = c;
    }
}

class cFile
{
public:
    cFile() : m_Handle(INVALID_HANDLE_VALUE) {} // inlined everywhere; m_ByteOrder stays unset until Open
    virtual ~cFile();                           // retail 8237A1F0 (deleting: 8237A170)

    // retail 8237A240. Closes any open handle, then CreateFileA(narrowed path, access, FILE_SHARE_READ,
    // 0, OPEN_EXISTING, flags, 0). Returns false for an empty path.
    bool Open(const wchar_t* pPath, DWORD access, DWORD flags, eByteOrder byteOrder);

    // Inlined in retail (AIUtil's FileWriteLine/FileClose test it as a bool); the Release build asserts "IsOpen()".
    bool IsOpen() const { return m_Handle != INVALID_HANDLE_VALUE; }

    // Inlined in retail (LocString.cpp): closes the handle if open.
    void Close()
    {
        if (m_Handle != INVALID_HANDLE_VALUE)
        {
            CloseHandle(m_Handle);
            m_Handle = INVALID_HANDLE_VALUE;
        }
    }

    // Inlined in retail (LocString.cpp): SetFilePointer from the start of the file.
    void Seek(unsigned __int64 nPosition)
    {
        LONG nHigh = (LONG)(nPosition >> 32);
        SetFilePointer(m_Handle, (LONG)nPosition, &nHigh, FILE_BEGIN);
    }

    // Inlined in retail: current position (SetFilePointerEx by 0 from FILE_CURRENT). The result is left
    // uninitialised if the call fails.
    unsigned __int64 Tell()
    {
        // The zero distance is a local: retail passes it as an immediate (li r4, 0), not a load.
        LARGE_INTEGER distance;
        LARGE_INTEGER position;
        distance.QuadPart = 0;
        SetFilePointerEx(m_Handle, distance, &position, FILE_CURRENT);
        return position.QuadPart;
    }

    // Inlined in retail: file size (0 if GetFileSizeEx fails).
    unsigned __int64 GetSize()
    {
        LARGE_INTEGER size;
        size.QuadPart = 0;
        GetFileSizeEx(m_Handle, &size);
        return size.QuadPart;
    }

    // retail 8237A330. CREATE_ALWAYS, no sharing; byte order native.
    bool OpenForWrite(const wchar_t* pPath, DWORD access);

    // retail 8237A410: Tell() >= GetSize(). Called out of line by ReadChar and cLexer::ReadSourceFile, but
    // retail's LTCG inlined it into ReadLine and LocString's reader; those sites call IsEOF_Inlined.
    __declspec(noinline) bool IsEOF();
    // Modelling only, not a retail member: IsEOF's body forced inline.
    __forceinline bool IsEOF_Inlined() { return Tell() >= GetSize(); }
    bool Write(const void* pData, DWORD nSize);   // retail 8237A480
    void WriteUInt32(unsigned int value);         // retail 8237A4D8
    __declspec(noinline) unsigned int ReadUInt32();   // retail 8237A540 (never inlined)
    // retail 8237A5C0. LTCG inlined it only into LocString's index and data readers; those sites call
    // ReadUInt16_Inlined.
    __declspec(noinline) unsigned short ReadUInt16();
    // Modelling only, not a retail member: ReadUInt16's body forced inline.
    __forceinline unsigned short ReadUInt16_Inlined()
    {
        unsigned short value = 0;
        DWORD nRead = 0;
        ReadFile(m_Handle, &value, sizeof(value), &nRead, 0);
        if (m_ByteOrder != eByteOrder_Native)
            SwapBytes(value);
        return value;
    }
    unsigned int Read(void* pData, unsigned int nSize); // Burn member, inlined only (bytes read)
    unsigned char ReadUInt8();                    // Burn member, inlined only
    // retail 8237A630 (-1 at EOF; Burn: char). All 7 retail callers call it out of line.
    __declspec(noinline) char ReadChar();
    void ReadLine(cString& line);                 // retail 8237A6C8
    void Printf(const char* pFormat, ...);        // retail 8237A868
    // retail 8237A8E0 (Burn's name). Printf calls it out of line.
    __declspec(noinline) void Print(const char* pString);
    void Print(const cStringc& string);           // Burn member, inlined only

    static bool CreateDirTree(const cString& path);     // retail 8237A950
    // retail 8237AB78 (Burn: CreateDirectoryA). CreateDirTree calls it out of line.
    __declspec(noinline) static bool CreateDir(const cString& path);
    static bool DoesFileExist(const wchar_t* pPath);    // retail 8237AC08

    // retail 8237AC90 (1 caller: cFundamental::Init). The executable's directory, always L"D:" on Xenon.
    // Name provisional (Burn only keeps the accessor RetExeDir).
    static void GetExeDir(cString& dir);
    // retail 8237ACF0. FindFirstFileA on the narrowed pattern (truncated to 0xff characters). Burn's name; the
    // FindFirstFile/FindNextFile/RemoveDirectory macros rename these members to ...A, as in Burn's PDB.
    __declspec(noinline) static HANDLE FindFirstFile(const wchar_t* pPattern, WIN32_FIND_DATAA* pFindData);
    // retail 8237AD60 (callers: DelTree, 825345C8 for L"LogFiles\\RunNum.txt"). DeleteFileA on the path
    // narrowed to at most 0x3ff characters. Burn's name.
    static BOOL Delete(const wchar_t* pPath);
    // retail 8237ADD0. Deletes every file matching the pattern, recursing into directories with L"\\*.*"
    // and removing them afterwards. Burn's name.
    static void DelTree(const cString& path);
    // Inlined into DelTree (Burn's names). RemoveDirectory narrows the path to at most 0x3ff characters.
    __forceinline static BOOL RemoveDirectory(const wchar_t* pPath);
    static BOOL FindNextFile(HANDLE hFind, WIN32_FIND_DATAA* pFindData) { return ::FindNextFileA(hFind, pFindData); }
    static BOOL CloseHandle(HANDLE hHandle) { return ::CloseHandle(hHandle); }

    HANDLE m_Handle;          // +0x04 INVALID_HANDLE_VALUE when closed (name provisional)
    eByteOrder m_ByteOrder;   // +0x08
};

} // namespace Fun_Runtime

#endif // CFILE_H
