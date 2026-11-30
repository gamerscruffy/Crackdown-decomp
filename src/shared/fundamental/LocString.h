// z:\rtw\depts\prog\libraries\shared\fundamental\LocString.h (name inferred from LocString.cpp)
// Localised string table (.str) blob, as cLocalisedString uses it. Only the members retail reads outside
// LocString.cpp are known; Burn's NLocString::BLOBDATA/BLOBHEADER/STRINGENTRY are a later, different
// format (8-byte entries, entry count at +0x0c). LocString.cpp itself (retail 82382960..82382EC8,
// loader 82382D00) is not decompiled yet.
#ifndef LOCSTRING_H
#define LOCSTRING_H

struct sLocStringHeader
{
    unsigned long m_dwSignature;     // +0x00 (assumed)
    unsigned int m_uNumberOfEntries; // +0x04 bsearch element count
    // rest unknown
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

// retail 82382D00. Loads "<path>.str"; returns 0 on failure (not decompiled yet).
sLocStringBlob* LoadLocStringBlob(const char* pPath);

// retail 82382EC8. bsearch comparator: the key is the string ID itself cast to a pointer, not a pointer
// to it: return (unsigned short)(unsigned int)pKey - ((const sLocStringEntry*)pEntry)->m_wID.
int __cdecl CompareLocStringEntry(const void* pKey, const void* pEntry);

#endif // LOCSTRING_H
