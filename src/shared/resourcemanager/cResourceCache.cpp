// z:\rtw\depts\prog\libraries\shared\resourcemanager\cResourceCache.cpp (part)
#include "fundamental/Memory.h"
#include <map>
#include <wchar.h>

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
