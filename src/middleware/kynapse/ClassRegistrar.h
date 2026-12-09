// Kynogon (Kynapse) AI middleware: named class registrars, one list per base kind. PROVISIONAL names (class,
// members and kind tags). Evidence: the names each list receives at static init (CPathFinder, CHideAgent,
// CAstarData, CTeam, ...); each tag names the kind of those entries.
#ifndef KYNAPSE_CLASSREGISTRAR_H
#define KYNAPSE_CLASSREGISTRAR_H

#include <string.h>

unsigned int AllocNamedMask();
extern unsigned int g_nDefaultNamedMask; // retail 82BA2B50

template<class T> class CClassRegistrar
{
public:
    struct cList
    {
        cList()
        {
            if (s_bFirst)
                m_nCount = 0;
            s_bFirst = false;
        }
        ~cList() { m_nCount = 0; }

        CClassRegistrar* m_apItems[256];
        int m_nCount;
        static bool s_bFirst;
    };

    CClassRegistrar(const char* pName, void* pData, int nArg, unsigned char nAllocMask, bool bDefault);
    virtual ~CClassRegistrar() {}

    static cList& GetList();
    static bool Register(CClassRegistrar* pItem);
    static CClassRegistrar* Find(const char* pName);

    int m_nId;
    void* m_pData;
    char m_szName[256];
    int m_nArg;
    unsigned int m_nMask;
};

template<class T> bool CClassRegistrar<T>::cList::s_bFirst = true;

template<class T> typename CClassRegistrar<T>::cList& CClassRegistrar<T>::GetList()
{
    static cList s_List;
    return s_List;
}

template<class T> bool CClassRegistrar<T>::Register(CClassRegistrar* pItem)
{
    cList& list = GetList();
    const char* pName = pItem->m_szName;
    int nCount = list.m_nCount;
    for (int i = 0; i < list.m_nCount; ++i)
        if (strcmp(list.m_apItems[i]->m_szName, pName) == 0)
        {
            list.m_apItems[i] = pItem;
            return true;
        }
    if (nCount == 256)
        return false;
    list.m_apItems[nCount] = pItem;
    ++list.m_nCount;
    return true;
}

template<class T> CClassRegistrar<T>* CClassRegistrar<T>::Find(const char* pName)
{
    if (pName)
    {
        cList& list = GetList();
        for (int i = 0; i < list.m_nCount; ++i)
            if (strcmp(list.m_apItems[i]->m_szName, pName) == 0)
                return list.m_apItems[i];
    }
    return 0;
}

template<class T> CClassRegistrar<T>::CClassRegistrar(const char* pName, void* pData, int nArg, unsigned char nAllocMask,
                                          bool bDefault)
{
    strcpy(m_szName, pName);
    if (!Register(this))
        m_nId = -1;
    else
        m_nId = GetList().m_nCount - 1;
    m_pData = pData;
    m_nArg = nArg;
    if (nAllocMask == 1)
        m_nMask = AllocNamedMask();
    else
        m_nMask = 0;
    if (bDefault)
        g_nDefaultNamedMask |= m_nMask;
}

#endif
