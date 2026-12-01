// z:\rtw\depts\prog\libraries\shared\fundamental\cFile.cpp
// Retail 8237A170..8237B124. FindFirstFile, Delete, DelTree, RemoveDirectory, FindNextFile, CloseHandle are Burn's names, the rest
// provisional apart from cFile::DoesFileExist (2007 Release assert text); the asserts the Release build has here
// ("IsOpen()", "B!=0") are compiled out of Final.
#include "cFile.h"
#include "cString.h"
#include <vector>
#include <stdio.h>
#include <new>

namespace Fun_Runtime
{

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

// Copies a wide path into a char buffer by truncating each character (no code page conversion), stopping
// at nSize - 1 characters. Inlined into OpenForWrite, DoesFileExist and FindFirstFile.
static inline void NarrowPath(char* pDst, const wchar_t* pSrc, unsigned int nSize)
{
    unsigned int i = 0;
    for (; pSrc[i] != 0 && i < nSize - 1; i++)
        pDst[i] = (char)pSrc[i];
    pDst[i] = 0;
}

// Burn members with no retail copy: LTCG inlined them into ReadChar.
inline unsigned int cFile::Read(void* pData, unsigned int nSize)
{
    DWORD nRead = 0;
    ReadFile(m_Handle, pData, nSize, &nRead, 0);
    return nRead;
}

inline unsigned char cFile::ReadUInt8()
{
    unsigned char value = 0;
    Read(&value, sizeof(value));
    return value;
}

// retail 8237A1F0 (vtable 82088280; deleting destructor 8237A170 is compiler-generated).
cFile::~cFile()
{
    Close();
}

// retail 8237A240. The path round-trips wide -> cString -> cStringc for CreateFileA. GetLastError's
// result is discarded (presumably logged in Release).
bool cFile::Open(const wchar_t* pPath, DWORD access, DWORD flags, eByteOrder byteOrder)
{
    Close();
    if (pPath[0] == 0)
        return false;

    m_ByteOrder = byteOrder;
    {
        cStringc narrowPath = cString(pPath);
        m_Handle = CreateFileA(narrowPath.c_str(), access, FILE_SHARE_READ, 0, OPEN_EXISTING, flags, 0);
    }
    GetLastError();
    return m_Handle != INVALID_HANDLE_VALUE;
}

// retail 8237A330. Creates (truncates) a file for writing; data is written in native byte order.
// Paths longer than 0x3ff characters are silently truncated.
bool cFile::OpenForWrite(const wchar_t* pPath, DWORD access)
{
    Close();
    if (pPath[0] == 0)
        return false;

    m_ByteOrder = eByteOrder_Native;
    char narrowPath[0x400];
    NarrowPath(narrowPath, pPath, sizeof(narrowPath));
    m_Handle = CreateFileA(narrowPath, access, 0, 0, CREATE_ALWAYS, 0, 0);
    return m_Handle != INVALID_HANDLE_VALUE;
}

// retail 8237A410
bool cFile::IsEOF()
{
    return Tell() >= GetSize();
}

// retail 8237A480. True only if all nSize bytes were written.
bool cFile::Write(const void* pData, DWORD nSize)
{
    DWORD nWritten;
    return WriteFile(m_Handle, pData, nSize, &nWritten, 0) && nSize == nWritten;
}

// retail 8237A4D8
void cFile::WriteUInt32(unsigned int value)
{
    if (m_ByteOrder != eByteOrder_Native)
        SwapBytes(value);
    DWORD nWritten;
    WriteFile(m_Handle, &value, sizeof(value), &nWritten, 0);
}

// retail 8237A540
unsigned int cFile::ReadUInt32()
{
    unsigned int value = 0;
    DWORD nRead = 0;
    ReadFile(m_Handle, &value, sizeof(value), &nRead, 0);
    if (m_ByteOrder != eByteOrder_Native)
        SwapBytes(value);
    return value;
}

// retail 8237A5C0
unsigned short cFile::ReadUInt16()
{
    unsigned short value = 0;
    DWORD nRead = 0;
    ReadFile(m_Handle, &value, sizeof(value), &nRead, 0);
    if (m_ByteOrder != eByteOrder_Native)
        SwapBytes(value);
    return value;
}

// retail 8237A630. Text-mode byte read: a CR is replaced by the byte after it.
// ORIGINAL BUG: EOF is tested after the read, so reading the file's last byte returns -1 and that byte
// is lost.
char cFile::ReadChar()
{
    unsigned char c = ReadUInt8();
    if (IsEOF())
        return -1;
    if (c == '\r')
        c = ReadUInt8();
    return c;
}

// retail 8237A6C8. Reads the next non-empty line (CR/LF runs are skipped) into line; at EOF line keeps
// what was read so far. After a line break the first byte of the next line is un-read by seeking back.
// ORIGINAL BUG: the byte goes through char, so bytes >= 0x80 are sign-extended to U+FF80..U+FFFF.
void cFile::ReadLine(cString& line)
{
    bool bDone = false;
    line.clear(); // retail 821E8BA0 (erase(begin(), end()))
    do
    {
        if (IsEOF_Inlined())
            return;
        wchar_t c = (char)ReadChar();
        if (c == L'\n' || c == L'\r')
        {
            while (c == L'\n' || c == L'\r')
            {
                if (IsEOF_Inlined())
                    return;
                c = (char)ReadChar();
            }
            Seek(Tell() - 1);
            if (line.size() > 0)
                bDone = true;
        }
        else
        {
            line.PushBackInLoop(c); // retail 8213C750 (insert(end(), c))
        }
    } while (!bDone);
}

// retail 8237A868. Formats into a 0x400-char buffer (truncating) and writes it without the terminator.
void cFile::Printf(const char* pFormat, ...)
{
    char buffer[0x400];
    va_list args;
    va_start(args, pFormat);
    _vsnprintf_s(buffer, 0x400, _TRUNCATE, pFormat, args);
    buffer[0x3FF] = 0;
    Print(buffer);
}

// Burn member with no retail copy (inlined into Print(const char*)).
inline void cFile::Print(const cStringc& string)
{
    Write(string.c_str(), string.size());
}

// retail 8237A8E0. Burn's name.
void cFile::Print(const char* pString)
{
    Print(cStringc(pString));
}

// retail 8237A950. Creates path and any missing parents: walks up with cString::GetParentDir until a
// CreateDirectoryA succeeds, then creates the children back down. Fails if a directory cannot be created
// once one has been, or when the walk reaches an empty path or stops changing.
// The vector's allocator category is eMem_System (0x23), the same one cLocalisedString uses.
bool cFile::CreateDirTree(const cString& path)
{
    cString parent;
    cString current;
    current = path;
    current.AppendDirSlash();

    std::vector<cString, cAllocator<cString, eMem_System> > pending;
    bool bCreated = false;
    pending.push_back(current);

    while (pending.size() != 0)
    {
        current = pending.back();
        if (!CreateDir(current))
        {
            // parent = current.GetParentDir(); with the temporary's destructor inlined (see TidyInLoop).
            __declspec(align(8)) unsigned char tempStorage[sizeof(cString)];
            parent = *new (tempStorage) cString(current.GetParentDir());
            ((cString*)tempStorage)->TidyInLoop();
            if (bCreated || parent == current || parent.size() == 0)
                return false;
            pending.push_back(parent);
        }
        else
        {
            bCreated = true;
            pending.pop_back();
        }
    }
    return true;
}

// retail 8237AB78
bool cFile::CreateDir(const cString& path)
{
    cStringc narrowPath(path);
    const char* pPath = narrowPath.c_str();
    if (pPath == 0)
        return false;
    BOOL bCreated = CreateDirectoryA(pPath, 0);
    if (bCreated == FALSE)
        return false;
    return true;
}

// retail 8237AC08 (14 callers). Paths longer than 0xff characters are silently truncated.
bool cFile::DoesFileExist(const wchar_t* pPath)
{
    char narrowPath[0x100];
    NarrowPath(narrowPath, pPath, sizeof(narrowPath));
    return GetFileAttributesA(narrowPath) != 0xFFFFFFFF; // the XDK has no INVALID_FILE_ATTRIBUTES
}

// retail 8237AC90 (1 caller: cFundamental::Init)
void cFile::GetExeDir(cString& dir)
{
    dir = L"D:";
}

// retail 8237ACF0 (8 callers, e.g. CleanUpLogFiles, DelTree, the Lua script loader)
HANDLE cFile::FindFirstFile(const wchar_t* pPattern, WIN32_FIND_DATAA* pFindData)
{
    char narrowPattern[0x100];
    NarrowPath(narrowPattern, pPattern, sizeof(narrowPattern));
    return ::FindFirstFileA(narrowPattern, pFindData); // retail 82744150
}

// retail 8237AD60
BOOL cFile::Delete(const wchar_t* pPath)
{
    char narrowPath[0x400];
    NarrowPath(narrowPath, pPath, sizeof(narrowPath));
    return ::DeleteFileA(narrowPath); // retail 827441E0
}

// Inlined into DelTree.
BOOL cFile::RemoveDirectory(const wchar_t* pPath)
{
    char narrowPath[0x400];
    NarrowPath(narrowPath, pPath, sizeof(narrowPath));
    return ::RemoveDirectoryA(narrowPath); // retail 82744298
}

// retail 8237ADD0 (callers: CleanUpLogFiles, itself, 82460F98 for the network logs). The temporaries are
// built as str + str (operator+ 8217AE08) with the wildcard as its own string, constructed first. The loop's
// name string is destroyed after FindNextFileA (827434A8), so the test sits inside the loop body.
// Modelling: retail's LTCG inlined the construction and destruction of every string in the loop body (on the
// path that loops again; leaving the loop destroys name out of line). Each one lives in raw storage and is
// ended by hand with cString::TidyInLoop; the plain source is:
//     for (;;) {
//         cString name(findData.cFileName);
//         if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
//             cString wildcard(L"\\*.*");
//             DelTree(dir + name + wildcard);
//             RemoveDirectory((dir + name).c_str());
//         } else
//             Delete((dir + name).c_str());
//         if (!FindNextFile(hFind, &findData)) break;
//     }
#define LOOP_STRING(name) __declspec(align(8)) unsigned char name##Storage[sizeof(cString)]; \
    cString& name = *(cString*)name##Storage
void cFile::DelTree(const cString& path)
{
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFile(path.c_str(), &findData);
    cString dir = path.GetPath();
    if (hFind != INVALID_HANDLE_VALUE)
    {
        for (;;)
        {
            LOOP_STRING(name);
            new (nameStorage) cString(findData.cFileName);
            if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                LOOP_STRING(wildcard);
                wildcard.InitInLoop();
                wildcard.assign(L"\\*.*");
                {
                    LOOP_STRING(dirName);
                    LOOP_STRING(pattern);
                    LOOP_STRING(arg);
                    cString::MyBase& patternRef = *new (patternStorage) cString::MyBase(
                        *new (dirNameStorage) cString::MyBase(dir + name) + wildcard);
                    arg.InitInLoop();
                    arg.assign(patternRef);
                    DelTree(arg);
                    arg.TidyInLoop();
                    pattern.TidyInLoop();
                    dirName.TidyInLoop();
                }
                {
                    LOOP_STRING(dirName);
                    new (dirNameStorage) cString::MyBase(dir + name);
                    RemoveDirectory(dirName.c_str());
                    dirName.TidyInLoop();
                }
                wildcard.TidyInLoop();
            }
            else
            {
                LOOP_STRING(dirName);
                new (dirNameStorage) cString::MyBase(dir + name);
                Delete(dirName.c_str());
                dirName.TidyInLoop();
            }
            if (!FindNextFile(hFind, &findData))
            {
                name.~cString();
                break;
            }
            name.TidyInLoop();
        }
    }
    // ORIGINAL BUG: also reached when FindFirstFile failed, so INVALID_HANDLE_VALUE gets closed. cFile::CloseHandle
    // is retail's CloseHandle wrapper (82742480).
    CloseHandle(hFind);
}

} // namespace Fun_Runtime
