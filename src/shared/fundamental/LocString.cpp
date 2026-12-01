// z:\rtw\depts\prog\libraries\shared\fundamental\LocString.cpp
// Retail 82382960..82382EE0: .str string table loader used by cLocalisedString::Load, and the bsearch
// comparator used by its lookup. Function names are provisional (none survive in any build).
// The __LINE__ values the allocations pass are kept as literals (80, 100, 124, 149, 176, 205): the
// header read at line 124 sits between the other helpers and is inlined into the loader.
#include "LocString.h"
#include "cLocalisedString.h"
#include "cFile.h"
#include "cString.h"
#include "Memory.h"

using namespace Fun_Runtime;

// retail 82382960
sLocStringFileHeader* ReadLocStringFileHeader(cFile& File)
{
    sLocStringFileHeader* pHeader = new (eMem_System, __FILE__, 80) sLocStringFileHeader;

    pHeader->m_dwMagic = File.ReadUInt32();
    if (pHeader->m_dwMagic != kLocStringMagic)
        return 0; // ORIGINAL BUG: leaks pHeader (and the caller dereferences the 0 it gets back)

    pHeader->m_dwUnknown04 = File.ReadUInt32();
    pHeader->m_wUnknown08 = File.ReadUInt16();
    pHeader->m_wUnknown0A = File.ReadUInt16();
    pHeader->m_dwUnknown0C = File.ReadUInt32();
    pHeader->m_nNumSections = File.ReadUInt32();
    pHeader->m_aSectionOffsets = new (eMem_System, __FILE__, 100) unsigned int[pHeader->m_nNumSections];
    for (unsigned int i = 0; i < pHeader->m_nNumSections; i++)
        pHeader->m_aSectionOffsets[i] = File.ReadUInt32();

    return pHeader;
}

// Inlined into LoadLocStringBlob (no out-of-line copy in retail).
static __forceinline sLocStringHeader* ReadLocStringHeader(cFile& File)
{
    sLocStringHeader* pHeader = new (eMem_System, __FILE__, 124) sLocStringHeader;
    pHeader->m_nTableSize = File.ReadUInt32();
    pHeader->m_uNumberOfEntries = File.ReadUInt32();
    return pHeader;
}

// retail 82382A78. ReadUInt16 is inlined here, ReadUInt32 is called. The two Tell() results are unused
// in Final (presumably kept for a Release-only check).
sLocStringEntry* ReadLocStringIndex(cFile& File, const sLocStringHeader* pHeader)
{
    File.Tell();

    sLocStringEntry* aEntries = new (eMem_System, __FILE__, 149) sLocStringEntry[pHeader->m_uNumberOfEntries];
    for (unsigned int i = 0; i < pHeader->m_uNumberOfEntries; i++)
    {
        aEntries[i].m_wID = File.ReadUInt16_Inlined();
        aEntries[i].m_dwOffset = File.ReadUInt32();
    }

    // Terminating entry, skipped.
    File.ReadUInt16_Inlined();
    File.ReadUInt32();

    File.Tell();
    return aEntries;
}

// retail 82382BC0. Reads the string data one wchar_t at a time. A CR is replaced by the character after
// it (so CR LF becomes LF), but the count is not adjusted: each CR makes the loop read one character past
// the data, which comes back as 0xFFFF once the end of the file is reached.
// ORIGINAL BUG: EOF is tested after the read, so the file's last character is replaced by 0xFFFF.
// Inlined into ReadLocStringData: the wide counterpart of cFile::ReadChar (-1 at EOF, CR replaced by the
// character after it).
static __forceinline wchar_t ReadLocStringChar(cFile& File)
{
    wchar_t c = File.ReadUInt16_Inlined();
    if (File.IsEOF_Inlined())
        return (wchar_t)-1;
    if (c == L'\r')
        c = File.ReadUInt16();
    return c;
}

wchar_t* ReadLocStringData(cFile& File, const sLocStringHeader* pHeader)
{
    unsigned int nChars = (pHeader->m_nTableSize - pHeader->m_uNumberOfEntries * sizeof(sLocStringEntry) - 14) / 2;

    wchar_t* pData = new (eMem_System, __FILE__, 176) wchar_t[nChars];
    for (unsigned int i = 0; i < nChars; i++)
        pData[i] = ReadLocStringChar(File);
    return pData;
}

// retail 82382D00. pPath is narrow; it is widened here and narrowed again by cFile::Open.
sLocStringBlob* LoadLocStringBlob(const char* pPath)
{
    cFile File;
    cString path(pPath);

    if (File.Open(path.c_str(), GENERIC_READ, 0, eByteOrder_Swapped))
    {
        sLocStringFileHeader* pFileHeader = ReadLocStringFileHeader(File);
        // ORIGINAL BUG: no null check; a file with the wrong magic crashes here.
        File.Seek(pFileHeader->m_aSectionOffsets[0]);

        sLocStringBlob* pBlob = (sLocStringBlob*)FunMalloc(sizeof(sLocStringBlob), 0, eMem_System, false,
                                                           eMemCtorType_None, __FILE__, 205);
        pBlob->m_pHeader = 0;
        pBlob->m_aStringIndex = 0;
        pBlob->m_pStringData = 0;

        pBlob->m_pHeader = ReadLocStringHeader(File);
        pBlob->m_aStringIndex = ReadLocStringIndex(File, pBlob->m_pHeader);
        pBlob->m_pStringData = ReadLocStringData(File, pBlob->m_pHeader);

        if (pFileHeader->m_aSectionOffsets != 0)
        {
            delete[] pFileHeader->m_aSectionOffsets;
            pFileHeader->m_aSectionOffsets = 0;
        }
        delete pFileHeader; // null check folded away (already dereferenced)

        File.Close();
        return pBlob;
    }
    return 0;
}

// retail 82382EC8 (leaf, no .pdata). The key is the ID itself (see cLocalisedString::LookupString).
int __cdecl CompareLocStringEntry(const void* pKey, const void* pEntry)
{
    return (unsigned short)(unsigned int)pKey - ((const sLocStringEntry*)pEntry)->m_wID;
}
