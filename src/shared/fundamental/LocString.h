// z:\rtw\depts\prog\libraries\shared\fundamental\LocString.h (name inferred from LocString.cpp)
// Localised string table (.str) loader, retail 82382960..82382EE0 (LocString.cpp). Burn's
// NLocString::BLOBDATA/BLOBHEADER/STRINGENTRY are a later, different format (8-byte entries, entry count
// at +0x0c), so all names here are provisional.
//
// .str file layout (little-endian on disk; cFile byte-swaps every field):
//   sLocStringFileHeader: u32 magic 'LSB2', u32, u16, u16, u32, u32 section count, u32 offset[count]
//   at offset[0]: u32 table size, u32 entry count (sLocStringHeader)
//                 entry count x { u16 ID, u32 offset }, one terminating { u16, u32 } (skipped)
//                 UTF-16 string data up to (table size - 6 * count - 14) / 2 characters
#ifndef LOCSTRING_H
#define LOCSTRING_H

namespace Fun_Runtime { class cFile; }

// File header, read by LocString.cpp and thrown away after the table is loaded. 0x18 bytes.
struct sLocStringFileHeader
{
    unsigned int m_dwMagic;           // +0x00 'LSB2' (0x3242534C once swapped)
    unsigned int m_dwUnknown04;       // +0x04 read, never used
    unsigned short m_wUnknown08;      // +0x08 read, never used
    unsigned short m_wUnknown0A;      // +0x0a read, never used
    unsigned int m_dwUnknown0C;       // +0x0c read, never used
    unsigned int m_nNumSections;      // +0x10
    unsigned int* m_aSectionOffsets;  // +0x14 new[] m_nNumSections; only [0] (the string table) is used
};

enum { kLocStringMagic = 0x3242534C };

struct sLocStringHeader
{
    unsigned int m_nTableSize;        // +0x00 bytes from this header to the end of the string data
    unsigned int m_uNumberOfEntries;  // +0x04 bsearch element count
};

#pragma pack(push, 2)
// 6 bytes, sorted by ID (bsearch width 6).
struct sLocStringEntry
{
    unsigned short m_wID;    // +0x00
    unsigned long m_dwOffset; // +0x02 offset into the string data, in wchar_t units
};
#pragma pack(pop)

// Allocated with FunMalloc (freed with eMemCtorType_None); its arrays with new / new[].
struct sLocStringBlob
{
    sLocStringHeader* m_pHeader;    // +0x00 freed with delete
    sLocStringEntry* m_aStringIndex; // +0x04 freed with delete[]
    wchar_t* m_pStringData;          // +0x08 freed with delete[]
};

sLocStringFileHeader* ReadLocStringFileHeader(Fun_Runtime::cFile& File);                     // retail 82382960
sLocStringEntry* ReadLocStringIndex(Fun_Runtime::cFile& File, const sLocStringHeader* pHeader); // retail 82382A78
wchar_t* ReadLocStringData(Fun_Runtime::cFile& File, const sLocStringHeader* pHeader);         // retail 82382BC0

// retail 82382D00. Loads a .str file; returns 0 if it cannot be opened.
sLocStringBlob* LoadLocStringBlob(const char* pPath);

// retail 82382EC8 (leaf, no .pdata). bsearch comparator: the key is the string ID itself cast to a
// pointer, not a pointer to it.
int __cdecl CompareLocStringEntry(const void* pKey, const void* pEntry);

#endif // LOCSTRING_H
