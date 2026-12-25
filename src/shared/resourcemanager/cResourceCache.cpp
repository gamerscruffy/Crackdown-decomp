// z:\rtw\depts\prog\libraries\shared\resourcemanager\cResourceCache.cpp (part)
#include "fundamental/Memory.h"
#include <map>
#include <wchar.h>
#include <string.h>

#define RC_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\resourcemanager\\cResourceCache.cpp"

extern int sub_8253A0D8(const wchar_t* pName); // retail 8253A0D8: memory type for this cache

wchar_t* Fun_snwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...); // retail 82382228

// PROVISIONAL layout.
struct sCacheBuffer
{
    void* m_pData;
    int m_nId;
    sCacheBuffer() : m_pData(0) {}
};

// PROVISIONAL: points at its own inline storage until something is added.
struct sCacheInlineList
{
    char* m_pData;
    char m_Unknown4[0x10 - 4];
    char m_aInline[0x2B0];
    sCacheInlineList() : m_pData(m_aInline) {}
};

class cResourceCache
{
public:
    cResourceCache() : m_pBuffers(0), m_nCount(0), m_nBufferSize(0) { m_aName[0] = 0; }
    void AllocateBuffers_8253A808(unsigned int nCount); // PROVISIONAL name
    struct sEntry { wchar_t m_aName[0x20]; int m_nValue; }; // 0x44 bytes
    sEntry* FindEntry_8253AA80(const wchar_t* pName);      // PROVISIONAL name

    sCacheBuffer* m_pBuffers;
    unsigned int m_nCount;
    unsigned int m_nBufferSize;
    wchar_t m_aName[0x20];
    char m_Unknown4C[0x50 - 0x4C];
    sCacheInlineList m_List;                          // +0x50
};
typedef char cResourceCache_SizeCheck[sizeof(cResourceCache) == 0x310 ? 1 : -1];

// ORIGINAL BUG: the "less" test is wcscmp() != 0, which is not a strict ordering.
struct sCacheNameLess
{
    bool operator()(const wchar_t* a, const wchar_t* b) const { return wcscmp(a, b) != 0; }
};

// PROVISIONAL name and layout.
class cResourceCacheManager
{
public:
    cResourceCache* Find_8253B1A0(const wchar_t* pName);
    void Register_8253AAF8(cResourceCache* pCache, const wchar_t* pGroup, int n);
    void CreateCache_8253A948(const wchar_t* pName, unsigned int nBufferSize);

    char m_Unknown0[0x24];
    std::map<const wchar_t*, cResourceCache*, sCacheNameLess> m_Caches; // +0x24
};

// retail 8253A808
void cResourceCache::AllocateBuffers_8253A808(unsigned int nCount)
{
    if (m_pBuffers == 0)
    {
        m_pBuffers = new((eMemType)0x39, RC_FILE, 0x19c) sCacheBuffer[nCount];
        bool bRen = m_aName[0] == L'R' && m_aName[1] == L'e' && m_aName[2] == L'n';
        int nType = sub_8253A0D8(m_aName);
        unsigned int nAlignment = bRen ? 0x1000 : 0x10;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            m_pBuffers[i].m_pData = Fun_Runtime::FunMalloc(m_nBufferSize, nAlignment, (eMemType)nType, false,
                                              (Fun_Runtime::eMemCtorType)0, RC_FILE, 0x1a4);
            m_pBuffers[i].m_nId = -1;
        }
        m_nCount = nCount;
    }
}

// retail 8253AA80: linear search of the 0x44-byte entries (m_List.m_pData is the end pointer)
cResourceCache::sEntry* cResourceCache::FindEntry_8253AA80(const wchar_t* pName)
{
    sEntry key;
    wcsncpy(key.m_aName, pName, 0x1f);
    key.m_aName[0x1f] = 0;
    sEntry* pEnd = (sEntry*)m_List.m_pData;
    sEntry* p = (sEntry*)m_List.m_aInline;
    while (p != pEnd)
    {
        if (wcscmp(p->m_aName, key.m_aName) == 0)
            break;
        ++p;
    }
    if (p == (sEntry*)m_List.m_pData)
        return 0;
    return p;
}

// retail 8253AAF8: sets the value of a named entry, adding it if absent
void cResourceCacheManager::Register_8253AAF8(cResourceCache* pCache, const wchar_t* pGroup, int n)
{
    cResourceCache::sEntry* pEntry = pCache->FindEntry_8253AA80(pGroup);
    if (pEntry != 0)
    {
        pEntry->m_nValue = n;
        return;
    }
    cResourceCache::sEntry key;
    wcsncpy(key.m_aName, pGroup, 0x1f);
    key.m_aName[0x1f] = 0;
    key.m_nValue = n;
    if (pCache->m_List.m_pData != 0)
        memcpy(pCache->m_List.m_pData, &key, sizeof(key));
    pCache->m_List.m_pData += sizeof(key);
}

// retail 8253A948
void cResourceCacheManager::CreateCache_8253A948(const wchar_t* pName, unsigned int nBufferSize)
{
    cResourceCache* pCache = Find_8253B1A0(pName);
    if (pCache == 0)
        pCache = new((eMemType)0x39, RC_FILE, 0x1b5) cResourceCache;
    Fun_snwprintf(pCache->m_aName, 0x20, pName);
    pCache->m_nBufferSize = nBufferSize;
    pCache->m_nCount = 0;
    Register_8253AAF8(pCache, L"Default", 0);
    m_Caches[pCache->m_aName] = pCache;
}

extern cResourceCacheManager g_ResourceCacheManager_830B6F58; // retail 830B6F58 (PROVISIONAL name)
extern void sub_8253A948_Create(cResourceCacheManager* pMgr, const wchar_t* pName, int n4, int n0, int nAlign, int nType); // retail 8253A948 (6-arg view)

extern int* sub_8253B4A0(cResourceCacheManager* pMgr, const wchar_t* pName);   // retail 8253B4A0 (looks the name up in the manager's map)
extern int* sub_8237D730(const char* pClassName);                              // retail 8237D730 (Fun_Runtime::cClass::RetClass(const char*) view)
extern const wchar_t* sub_82ABCFB8(const wchar_t* pStr, const wchar_t* pSub);  // retail 82ABCFB8 (wcsstr)

// retail 8253A0D8 (declared above as the cache's memory type): maps a cache name to a memory type by its prefix ("Ren" caches with a LOD1..3
// suffix, "AI_" caches by their 4th letter) and by the class id the name resolves to.
// ORIGINAL BUG: the "Ren" LOD checks only run when the looked-up id equals cStaticEnvironment's.
int sub_8253A0D8(const wchar_t* pName)
{
    int* pId = sub_8253B4A0(&g_ResourceCacheManager_830B6F58, pName);
    if (pName[0] == L'R' && pName[1] == L'e' && pName[2] == L'n')
    {
        if (*pId == *sub_8237D730("cStaticEnvironment"))
        {
            if (sub_82ABCFB8(pName, L"LOD1") != 0 || sub_82ABCFB8(pName, L"LOD2") != 0)
                return 0x15;
            if (sub_82ABCFB8(pName, L"LOD3") != 0)
                return 0x16;
        }
        if (*pId == *sub_8237D730("cCharacter"))
            return 0x1e;
        if (*pId == *sub_8237D730("cCwTransCharacter"))
            return 0x1d;
        if (*pId == *sub_8237D730("cVehicle"))
            return 0x1b;
        if (*pId == *sub_8237D730("cTransforming"))
            return 0x19;
        return (*pId == *sub_8237D730("cProp")) ? 0x20 : 0x38;
    }
    if (pName[0] == L'A' && pName[1] == L'I' && pName[2] == L'_')
    {
        if (pName[3] == L'C')
            return 0x27;
        if (pName[3] == L'M')
            return 0x29;
        if (pName[3] == L'V')
            return 0x28;
        return 0x26;
    }
    if (*pId == *sub_8237D730("cStaticEnvironment"))
        return 0x18;
    if (*pId == *sub_8237D730("cVehicle"))
        return 0x1c;
    if (*pId == *sub_8237D730("cTransforming"))
        return 0x1a;
    return (*pId == *sub_8237D730("cProp")) ? 0x21 : 3;
}

// retail 8253AB78: finds (or creates) the named cache on the global manager, then registers a group entry on it.
// The first argument (r3) is ignored. Caches named "Ren..." get 0x1000 alignment, others 0x10.
void sub_8253AB78(void* pUnused, const wchar_t* pName, const wchar_t* pGroup, int n)
{
    cResourceCacheManager* pMgr = &g_ResourceCacheManager_830B6F58;
    cResourceCache* pCache = pMgr->Find_8253B1A0(pName);
    if (pCache == 0)
    {
        wchar_t aName[0x20];
        wcsncpy(aName, pName, 0x1f);
        aName[0x1f] = 0;
        bool bRen = aName[0] == L'R' && aName[1] == L'e' && aName[2] == L'n';
        int nType = sub_8253A0D8(aName);
        sub_8253A948_Create(pMgr, pName, 4, 0, bRen ? 0x1000 : 0x10, nType);
        pCache = pMgr->Find_8253B1A0(pName);
    }
    pMgr->Register_8253AAF8(pCache, pGroup, n);
}

extern char g_sz82C3E470[]; // retail 82C3E470 (first word = the "no class" id)

// retail 8253B4A0: resolves the class a cache name refers to. The wide name is narrowed (127 chars max); names shorter than 4 chars give the
// default entry, else the class is looked up from name+4 and, when that is the default and the name is longer than 9 chars, again from name+9.
// The first argument (r3) is ignored.
int* sub_8253B4A0(cResourceCacheManager* pMgr, const wchar_t* pName)
{
    char aName[0x80];
    int n = 0;
    while (pName[n] != 0 && n < 0x7F)
    {
        aName[n] = (char)pName[n];
        ++n;
    }
    aName[n] = 0;
    if (strlen(aName) < 4)
        return (int*)g_sz82C3E470;
    int* pClass = sub_8237D730(aName + 4);
    if (strlen(aName) > 9 && *pClass == *(int*)g_sz82C3E470)
        pClass = sub_8237D730(aName + 9);
    return pClass;
}
