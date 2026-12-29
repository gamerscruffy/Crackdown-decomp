// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Entity information providers.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Base of the CNearest*EntityInfo classes; PROVISIONAL name; constructor 82A476F8 (not decompiled yet), size 0x78 as far as known.
class CNearestEntityInfoBase
{
public:
    CNearestEntityInfoBase(void* pA, void* pB, void* pC);
    virtual void Unknown00();

    unsigned char m_Unknown04[0x78 - 4];
};

class CNearestReachableVertexEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestReachableVertexEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestReachableVertexEntityInfo* Create(void* pA, void* pB, void* pC);

};

// retail 82A47008
CNearestReachableVertexEntityInfo* CNearestReachableVertexEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestReachableVertexEntityInfo(pA, pB, pC);
}

// retail 82A46FF8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2A53C) the Kynapse property lookups use
const void* CNearestReachableVertexEntityInfo::GetClassKey()
{
    return (const void*)0x82D2A53C;
}

class CNearestSeenEntityEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestSeenEntityEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown88 = 15;
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown80 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestSeenEntityEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    unsigned char m_Unknown84[4];
    int m_nUnknown88;
};

// retail 82A479B8
CNearestSeenEntityEntityInfo* CNearestSeenEntityEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestSeenEntityEntityInfo(pA, pB, pC);
}

// retail 82A479A8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2A650) the Kynapse property lookups use
const void* CNearestSeenEntityEntityInfo::GetClassKey()
{
    return (const void*)0x82D2A650;
}

class CNearestVisibleEntityEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestVisibleEntityEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown88 = 15;
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown80 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestVisibleEntityEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    unsigned char m_Unknown84[4];
    int m_nUnknown88;
};

// retail 82A48008
CNearestVisibleEntityEntityInfo* CNearestVisibleEntityEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestVisibleEntityEntityInfo(pA, pB, pC);
}

// retail 82A47FF8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2A878) the Kynapse property lookups use
const void* CNearestVisibleEntityEntityInfo::GetClassKey()
{
    return (const void*)0x82D2A878;
}

class CNearestEnemyEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestEnemyEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown88 = 15;
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown80 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestEnemyEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    unsigned char m_Unknown84[4];
    int m_nUnknown88;
};

// retail 82A48970
CNearestEnemyEntityInfo* CNearestEnemyEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestEnemyEntityInfo(pA, pB, pC);
}

// retail 82A48960 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2ABB4) the Kynapse property lookups use
const void* CNearestEnemyEntityInfo::GetClassKey()
{
    return (const void*)0x82D2ABB4;
}

class CNearestEntityEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestEntityEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown84 = 15;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestEntityEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    int m_nUnknown84;
};

// retail 82A48700
CNearestEntityEntityInfo* CNearestEntityEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestEntityEntityInfo(pA, pB, pC);
}

// retail 82A486F0 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2AAA0) the Kynapse property lookups use
const void* CNearestEntityEntityInfo::GetClassKey()
{
    return (const void*)0x82D2AAA0;
}

// Constructor 82A482D8 (not decompiled yet).
class CNearestVisibleEnemyEntityInfo
{
public:
    CNearestVisibleEnemyEntityInfo(void* pA, void* pB, void* pC);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestVisibleEnemyEntityInfo* Create(void* pA, void* pB, void* pC);

    unsigned char m_Unknown00[0x90];
};

// retail 82A483A8
CNearestVisibleEnemyEntityInfo* CNearestVisibleEnemyEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestVisibleEnemyEntityInfo(pA, pB, pC);
}

// Base of CSightEntityInfo; PROVISIONAL name; constructor 82185AD0 (not decompiled yet), size 0xD8 as far as known.
class CSightEntityInfoBase
{
public:
    CSightEntityInfoBase(void* pA, void* pB, void* pC);
    virtual void Unknown00();

    unsigned char m_Unknown04[0xD8 - 4];
};

class CSightEntityInfo : public CSightEntityInfoBase
{
public:
    CSightEntityInfo(void* pA, void* pB, void* pC) : CSightEntityInfoBase(pA, pB, pC)
    {
        m_nUnknownD8 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CSightEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknownD8;
};

// retail 82A48CD0
CSightEntityInfo* CSightEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CSightEntityInfo(pA, pB, pC);
}

// retail 82A468F8 (PROVISIONAL name): returns the class key (retail 82D2A428) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CDistanceEntityInfo_GetClassKey_82A468F8()
{
    return (const void*)0x82D2A428;
}

// retail 82A47D98 (PROVISIONAL name): returns the class key (retail 82D2A764) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CNearestSeenEnemyEntityInfo_GetClassKey_82A47D98()
{
    return (const void*)0x82D2A764;
}

// retail 82A48330 (PROVISIONAL name): returns the class key (retail 82D2A98C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CNearestVisibleEnemyEntityInfo_GetClassKey_82A48330()
{
    return (const void*)0x82D2A98C;
}

// retail 82A48C68 (PROVISIONAL name): returns the class key (retail 82D2ACC8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CSightEntityInfo_GetClassKey_82A48C68()
{
    return (const void*)0x82D2ACC8;
}

// ---- slot "resolve properties" functions of the CNearest*EntityInfo classes (PROVISIONAL names; free-function form, class layout not modelled
// here): run the base step, then look up the property objects of the entity at this+8 by class key into this+0x78 (and this+0x7C); the
// result is the base step's result, zeroed when a lookup fails ----
extern "C" int sub_82A16C48(int nObj, unsigned nKey); // todo callee (retail 82A16C48), as declared in Agents.cpp
extern int sub_82A1CD08(int);                         // retail 82A1CD08, as declared in LeafAccessors.cpp

// retail 82A47068 (vtable 8205547C): keys 82D2A428 and 82D2ACC8
int CNearestSeenEntityEntityInfo_Resolve_82A47068(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2ACC8);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    return nResult;
}

// retail 82A47DF0 (vtable 82055568 slot 1): keys 82D2A428 and 82D2A200
int CNearestVisibleEntityEntityInfo_Resolve_82A47DF0(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A200);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    return nResult;
}

// retail 82A483F0 (vtable 82055620 slot 1): key 82D2A428 only
int CNearestEntityEntityInfo_Resolve_82A483F0(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    int nProp = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x78) = nProp;
    if (nProp == 0)
        nResult = 0;
    return nResult;
}

// retail 82A48770 (vtable 82055678 slot 1): keys 82D2A428 and 82D2A314
int CNearestEnemyEntityInfo_Resolve_82A48770(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A314);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    return nResult;
}

extern void sub_82A1D938(void* pList, unsigned int nIndex, const int* pValue);

// retail 82A45690: vtable 8205547C slot 4 (PROVISIONAL name): pushes the value at +4->+0xA4 to every entry.
void kyEntityInfo_Slot4_82A45690(char* pThis)
{
    char* pList = *(char**)(pThis + 0x64);
    if (!pList)
        return;
    int nValue = *(const int*)(*(const char* const*)(pThis + 4) + 0xA4);
    for (unsigned int i = 0; i < *(unsigned int*)(*(char**)(pThis + 0x64) + 0xC); i++)
        sub_82A1D938(*(void**)(pThis + 0x64), i, &nValue);
}

// retail 82A46C58: vtable 8205547C slot 9 (PROVISIONAL name): same for one entry, found by its address.
void kyEntityInfo_Slot9_82A46C58(char* pThis, const char* pEvent)
{
    if (*(unsigned char*)(pThis + 0x44))
        return;
    const char* pOwner = *(const char* const*)(pEvent + 0x60);
    if (pOwner != *(const char* const*)(pThis + 8))
        return;
    const char* pBase = *(const char* const*)(*(const char* const*)(pOwner + 8) + 4);
    unsigned int nIndex = (unsigned int)(*(const char* const*)(pEvent + 0x68) - pBase) / 0x14;
    int nValue = *(const int*)(*(const char* const*)(pThis + 4) + 0xA4);
    sub_82A1D938(*(void**)(pThis + 0x64), nIndex, &nValue);
}

extern void sub_82A1C890(void* pThis, void* pOwner, unsigned int nIndex);

// retail 82A47750: vtable 8205547C slot 12 (PROVISIONAL name): computes one entry and records it.
bool kyEntityInfo_Slot12_82A47750(char* pThis, unsigned int nIndex, const unsigned char* pFlag)
{
    const char* pTable = *(const char* const*)(*(const char* const*)(pThis + 8) + 8);
    const char* pEntry = nIndex < *(const unsigned int*)(pTable + 0x18)
                             ? *(const char* const*)(pTable + 4) + nIndex * 0x14
                             : 0;
    if (!pEntry)
        return false;
    ++*(int*)(pThis + 0x4C);
    void* pHandle = *(void* const*)(pEntry + 4);
    sub_82A1C890(pThis, pThis, nIndex);
    int nValue;
    typedef bool (*tCompute)(void*, void*, int*, const unsigned char*);
    bool bOk = ((tCompute)(*(void***)pThis)[0x34 / 4])(pThis, pHandle, &nValue, pFlag);
    if (bOk && *pFlag)
    {
        (*(int**)(pThis + 0x58))[nIndex] = nValue;
        int nStamp = *(const int*)(*(const char* const*)(pThis + 4) + 0xA8);
        sub_82A1D938(*(void**)(pThis + 0x64), nIndex, &nStamp);
    }
    return bOk;
}

extern void* sub_82A1D8C0(void* pList, unsigned int nIndex);
extern float sub_82A165E0(void* pOwner, void* pHandle);

// retail 82A46EB8: vtable 8205547C slot 6 (PROVISIONAL name): re-queues stale entries, at most *pBudget per call.
bool kyEntityInfo_Slot6_82A46EB8(char* pThis, int* pBudget)
{
    if (!*(unsigned char*)(pThis + 0x44))
    {
        const char* pData = *(const char* const*)(pThis + 4);
        float fNow = (*(const float* const*)(pData + 0x9C))[*(const int*)(pData + 0xA8)];
        int nStamp = *(const int*)(pData + 0xA4);
        while (*(const char**)(pThis + 0x74))
        {
            if (*pBudget == 0)
                return false;
            --*pBudget;
            const char* pBase = *(const char* const*)(*(const char* const*)(*(const char* const*)(pThis + 8) + 8) + 4);
            unsigned int nIndex = (unsigned int)(*(const char**)(pThis + 0x74) - pBase) / 0x14;
            void* pHandle = sub_82A1D8C0(*(void**)(pThis + 0x64), nIndex);
            float fTime = sub_82A165E0(*(void**)(pThis + 4), pHandle);
            if (fTime != -3.402823466e+38F)
            {
                float fAge = fNow - fTime;
                if (fAge >= *(float*)(pThis + 0x40) || !(fAge < *(const float*)(*(const char* const*)(pThis + 4) + 0x98)))
                    sub_82A1D938(*(void**)(pThis + 0x64), nIndex, &nStamp);
            }
            *(const char**)(pThis + 0x74) = *(const char* const*)(*(const char**)(pThis + 0x74) + 0xC);
        }
        *(const char**)(pThis + 0x74) =
            *(const char* const*)(*(const char* const*)(*(const char* const*)(pThis + 8) + 8) + 8);
    }
    return true;
}

extern void sub_82A47840(void* pList, void* pItem, int nFlags);
extern void sub_82A1D830(void* pList, void* pItem);

// retail 82A47940: vtable 8205547C slot 7 (PROVISIONAL name).
void* kyEntityInfo_Slot7_82A47940(char* pThis, void* pItem)
{
    if (*(unsigned char*)(pThis + 0x44))
        return 0;
    sub_82A47840(pThis + 0x54, pItem, 0);
    sub_82A1D830(*(void**)(pThis + 0x64), pItem);
    return pItem;
}

extern void sub_82A46B70(void* pThis);
extern void (*g_pfnKyFree82BA2BFC)(void* p);

// retail 82A48340: vtable 8205547C slot 0: deleting destructor.
void* kyEntityInfo_Slot0_82A48340(char* pThis, unsigned int nFlags)
{
    extern void* const g_vt8207CAEC[];
    *(void* const**)(pThis + 0x70) = g_vt8207CAEC;
    *(void* const**)(pThis + 0x68) = g_vt8207CAEC;
    sub_82A46B70(pThis);
    if (nFlags & 1)
        g_pfnKyFree82BA2BFC(pThis);
    return pThis;
}

extern const char* sub_82690BC0(const void* pNode);
extern const char* sub_8290FF18(const void* pNode);
extern bool sub_82A1C9F0(void* pThis, const void* pNode);

// retail 82A48450: vtable 8205547C slot 2 (PROVISIONAL name): reads one setting node.
bool kyEntityInfo_Slot2_82A48450(char* pThis, const void* pNode)
{
    if (pNode && sub_82690BC0(pNode) && sub_82690BC0(pNode)[0] == '_')
        return true;
    if (_stricmp(sub_82690BC0(pNode), "MaxLoopCount") == 0)
    {
        int nValue = atoi(sub_8290FF18(pNode));
        if (nValue > 0)
            *(int*)(pThis + 0x84) = nValue;
        return true;
    }
    return sub_82A1C9F0(pThis, pNode);
}

extern void* sub_82A1C488(void* pIterator);
extern void sub_82A1C558(void* pIterator);
extern int sub_82A07990(void* pMetric, void* pFrom, void* pTo, float* pDistance, int a, int b);
extern int sub_821797B8(void* pTest, void* pFrom, void* pTo, unsigned char* pVisible, int a, int b);

// retail 82A47E78: vtable 8205547C slot 13 (PROVISIONAL name): nearest visible entity, measuring first.
int kyEntityInfo_Slot13_82A47E78(char* pThis, void* pFrom, void** ppOut, bool* pDone)
{
    char* pIt = pThis + 0x10;
    if (*(int*)(pIt + 0xC) != -1)
    {
        *(float*)(pThis + 0x84) = 3.402823466e+38F;
        *(void**)(pThis + 0x80) = 0;
    }
    for (unsigned short i = 0; *(int*)(pIt + 0xC) != -1; i++)
    {
        if (i >= *(unsigned int*)(pThis + 0x88))
            break;
        if (sub_82A1C488(pIt) != pFrom)
        {
            void* pTo = sub_82A1C488(pIt);
            if (pTo)
            {
                float fDistance = 3.402823466e+38F;
                if (!sub_82A07990(*(void**)(pThis + 0x78), pFrom, pTo, &fDistance, 1, 0))
                {
                    *pDone = true;
                    return 0;
                }
                if (fDistance < *(float*)(pThis + 0x84))
                {
                    unsigned char bVisible = 0;
                    if (!sub_821797B8(*(void**)(pThis + 0x7C), pFrom, pTo, &bVisible, 1, 0))
                    {
                        *pDone = true;
                        return 0;
                    }
                    if (bVisible)
                    {
                        *(void**)(pThis + 0x80) = pTo;
                        *(float*)(pThis + 0x84) = fDistance;
                    }
                }
            }
        }
        sub_82A1C558(pIt);
    }
    if (*(int*)(pIt + 0xC) != -1)
    {
        *pDone = false;
        return 1;
    }
    *ppOut = *(void**)(pThis + 0x80);
    *pDone = true;
    return 1;
}

// retail 82A48500: sibling vtable slot 13 (PROVISIONAL name): nearest entity by distance only.
int kyEntityInfo_Nearest_82A48500(char* pThis, void* pFrom, void** ppOut, bool* pDone)
{
    char* pIt = pThis + 0x10;
    if (*(unsigned char*)(pIt + 0x18))
    {
        *(float*)(pThis + 0x80) = 3.402823466e+38F;
        *(void**)(pThis + 0x7C) = 0;
    }
    for (unsigned short i = 0; *(int*)(pIt + 0xC) != -1; i++)
    {
        if (i >= *(unsigned int*)(pThis + 0x84))
            break;
        if (sub_82A1C488(pIt) != pFrom)
        {
            void* pTo = sub_82A1C488(pIt);
            if (pTo)
            {
                float fDistance = 3.402823466e+38F;
                if (!sub_82A07990(*(void**)(pThis + 0x78), pFrom, pTo, &fDistance, 1, 0))
                {
                    *pDone = true;
                    return 0;
                }
                if (fDistance < *(float*)(pThis + 0x80))
                {
                    *(float*)(pThis + 0x80) = fDistance;
                    *(void**)(pThis + 0x7C) = pTo;
                }
            }
        }
        sub_82A1C558(pIt);
    }
    if (*(int*)(pIt + 0xC) != -1)
    {
        *pDone = false;
        return 0;
    }
    *ppOut = *(void**)(pThis + 0x7C);
    *pDone = true;
    return 1;
}

// retail 82A487F8: sibling vtable slot 13 (PROVISIONAL name): nearest entity, testing visibility first.
int kyEntityInfo_NearestVisible_82A487F8(char* pThis, void* pFrom, void** ppOut, bool* pDone)
{
    char* pIt = pThis + 0x10;
    if (*(unsigned char*)(pIt + 0x18))
    {
        *(void**)(pThis + 0x80) = 0;
        *(float*)(pThis + 0x84) = 3.402823466e+38F;
    }
    for (unsigned short i = 0; *(int*)(pIt + 0xC) != -1; i++)
    {
        if (i >= *(unsigned int*)(pThis + 0x88))
            break;
        if (sub_82A1C488(pIt) != pFrom)
        {
            void* pTo = sub_82A1C488(pIt);
            if (pTo)
            {
                unsigned char bVisible;
                float fDistance;
                if (!sub_821797B8(*(void**)(pThis + 0x7C), pFrom, pTo, &bVisible, 1, 0))
                {
                    *pDone = true;
                    return 0;
                }
                if (bVisible)
                {
                    if (!sub_82A07990(*(void**)(pThis + 0x78), pFrom, pTo, &fDistance, 1, 0))
                    {
                        *pDone = true;
                        return 0;
                    }
                    if (fDistance < *(float*)(pThis + 0x84))
                    {
                        *(float*)(pThis + 0x84) = fDistance;
                        *(void**)(pThis + 0x80) = pTo;
                    }
                }
            }
        }
        sub_82A1C558(pIt);
    }
    if (*(int*)(pIt + 0xC) != -1)
    {
        *pDone = false;
        return 0;
    }
    *ppOut = *(void**)(pThis + 0x80);
    *pDone = true;
    return 1;
}

// retail 82A47A30: vtable 82055510 slot 1 (PROVISIONAL name): resolves the three property objects.
int kyEntityInfo_Slot1_82A47A30(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A314);
    *(int*)(pThis + 0x80) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2ACC8);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x80) == 0)
        nResult = 0;
    return nResult;
}

// retail 82A48080: vtable 820555C4 slot 1 (PROVISIONAL name)
int kyEntityInfo_Slot1_82A48080(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A314);
    *(int*)(pThis + 0x80) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A200);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x80) == 0)
        nResult = 0;
    return nResult;
}

// retail 82A470F0: vtable 82055568 slot 2 (PROVISIONAL name): reads one setting node.
bool kyEntityInfo_Slot2_82A470F0(char* pThis, const void* pNode)
{
    if (pNode && sub_82690BC0(pNode) && sub_82690BC0(pNode)[0] == '_')
        return true;
    if (_stricmp(sub_82690BC0(pNode), "MaxLoopCount") == 0)
    {
        int nValue = atoi(sub_8290FF18(pNode));
        if (nValue > 0)
            *(int*)(pThis + 0x88) = nValue;
        return true;
    }
    return sub_82A1C9F0(pThis, pNode);
}

// retail 82A47AE0: vtable 82055510 slot 2 (PROVISIONAL name): reads one setting node.
bool kyEntityInfo_Slot2_82A47AE0(char* pThis, const void* pNode)
{
    if (pNode && sub_82690BC0(pNode) && sub_82690BC0(pNode)[0] == '_')
        return true;
    if (_stricmp(sub_82690BC0(pNode), "MaxLoopCount") == 0)
    {
        int nValue = atoi(sub_8290FF18(pNode));
        if (nValue > 0)
            *(int*)(pThis + 0x8C) = nValue;
        return true;
    }
    return sub_82A1C9F0(pThis, pNode);
}

// Body shared by retail 82A47B90 and 82A48130: nearest entity that passes the test at +0x7C, is closer than the
// best so far and passes the test at +0x80. Returns -1 on a failed query, 0 when unfinished, 1 when done.
static __forceinline int kyNearestSeen(char* pThis, void* pFrom)
{
    char* pIt = pThis + 0x10;
    if (*(unsigned char*)(pIt + 0x18))
    {
        *(float*)(pThis + 0x88) = 3.402823466e+38F;
        *(void**)(pThis + 0x84) = 0;
    }
    for (unsigned short i = 0; *(int*)(pIt + 0xC) != -1; i++)
    {
        if (i >= *(unsigned int*)(pThis + 0x8C))
            break;
        if (sub_82A1C488(pIt) != pFrom)
        {
            void* pTo = sub_82A1C488(pIt);
            if (pTo)
            {
                unsigned char bFirst = 0;
                if (!sub_821797B8(*(void**)(pThis + 0x7C), pFrom, pTo, &bFirst, 1, 0))
                    return -1;
                if (bFirst)
                {
                    float fDistance = 3.402823466e+38F;
                    if (!sub_82A07990(*(void**)(pThis + 0x78), pFrom, pTo, &fDistance, 1, 0))
                        return -1;
                    if (fDistance < *(float*)(pThis + 0x88))
                    {
                        unsigned char bSecond = 0;
                        if (!sub_821797B8(*(void**)(pThis + 0x80), pFrom, pTo, &bSecond, 1, 0))
                            return -1;
                        if (bSecond)
                        {
                            *(void**)(pThis + 0x84) = pTo;
                            *(float*)(pThis + 0x88) = fDistance;
                        }
                    }
                }
            }
        }
        sub_82A1C558(pIt);
    }
    return *(int*)(pIt + 0xC) == -1;
}

// retail 82A47B90: vtable 82055510 slot 13 (PROVISIONAL name)
int kyEntityInfo_Slot13_82A47B90(char* pThis, void* pFrom, void** ppOut, bool* pDone)
{
    int nState = kyNearestSeen(pThis, pFrom);
    if (nState < 0)
    {
        *pDone = true;
        return 0;
    }
    if (!nState)
    {
        *pDone = false;
        return 0;
    }
    *ppOut = *(void**)(pThis + 0x84);
    *pDone = true;
    return 1;
}

// retail 82A48130: vtable 820555C4 slot 13 (PROVISIONAL name): as above, but an unfinished pass returns true.
int kyEntityInfo_Slot13_82A48130(char* pThis, void* pFrom, void** ppOut, bool* pDone)
{
    int nState = kyNearestSeen(pThis, pFrom);
    if (nState < 0)
    {
        *pDone = true;
        return 0;
    }
    if (!nState)
    {
        *pDone = false;
        return 1;
    }
    *ppOut = *(void**)(pThis + 0x84);
    *pDone = true;
    return 1;
}

struct sKyEntityNode
{
    void*          m_pUnknown00;
    void*          m_pEntity;
    void*          m_pUnknown08;
    sKyEntityNode* m_pNext;
};

extern int sub_82A473B0(void* pThis, void* pEntity, void** ppOut, int n, int m);
extern int sub_82A471A0(void* pThis, void* pTarget);

// retail 82A48640: vtable 82055510 slot 11 (PROVISIONAL name): re-runs the entries whose result was pTarget.
int kyEntityInfo_Slot11_82A48640(char* pThis, void* pTarget)
{
    void* pResult = 0;
    char* pList = *(char**)(*(char**)(pThis + 8) + 8);
    for (sKyEntityNode* p = *(sKyEntityNode**)(pList + 8); p; p = p->m_pNext)
    {
        void* pEntity = p->m_pEntity;
        if (pEntity && sub_82A473B0(pThis, pEntity, &pResult, 2, 0) && pResult == pTarget)
        {
            typedef void (*tInvalidate)(void*, void*);
            ((tInvalidate)(*(void***)pThis)[0x24 / 4])(pThis, pEntity);
        }
    }
    return sub_82A471A0(pThis, pTarget);
}

// retail 82A46CC0: vtable 82055510 slot 5 (PROVISIONAL name): refreshes stale entries, at most *pBudget of them.
bool kyEntityInfo_Slot5_82A46CC0(char* pThis, unsigned int* pBudget)
{
    if (*(unsigned char*)(pThis + 0x44))
        return true;
    for (sKyEntityNode* p = *(sKyEntityNode**)(*(char**)(pThis + 0x50) + 8); p; p = p->m_pNext)
    {
        typedef bool (*tSkip)(void*, void*);
        void* pListener = p->m_pEntity;
        if (((tSkip)(*(void***)pListener)[0x18 / 4])(pListener, pThis))
            return true;
    }
    float fNow = sub_82A165E0(*(void**)(pThis + 4), *(void**)(*(char**)(pThis + 4) + 0xA8));
    sKyEntityNode*& pCursor = *(sKyEntityNode**)(pThis + 0x6C);
    if (!pCursor)
        pCursor = *(sKyEntityNode**)(*(char**)(*(char**)(pThis + 8) + 8) + 8);
    unsigned int nOldest = *(unsigned int*)(*(char**)(pThis + 4) + 0xA4);
    while (pCursor)
    {
        if (*pBudget == 0)
            return false;
        --*pBudget;
        bool bFiltered = false;
        void* pEntity = pCursor->m_pEntity;
        for (sKyEntityNode* p = *(sKyEntityNode**)(*(char**)(pThis + 0x50) + 8); p; p = p->m_pNext)
        {
            typedef bool (*tFilter)(void*, void*, void*);
            void* pListener = p->m_pEntity;
            if (((tFilter)(*(void***)pListener)[0x14 / 4])(pListener, pThis, pEntity))
            {
                bFiltered = true;
                break;
            }
        }
        if (!bFiltered)
        {
            char* pBase = *(char**)(*(char**)(*(char**)(pThis + 8) + 8) + 4);
            unsigned int nIndex = (unsigned int)((char*)pCursor - pBase) / 0x14;
            void* pStamp = sub_82A1D8C0(*(void**)(pThis + 0x64), nIndex);
            if ((unsigned int)pStamp >= nOldest
                || fNow - sub_82A165E0(*(void**)(pThis + 4), pStamp) >= *(float*)(pThis + 0x3C))
            {
                unsigned char bOk = 1;
                typedef void (*tCompute)(void*, unsigned int, unsigned char*);
                ((tCompute)(*(void***)pThis)[0x30 / 4])(pThis, nIndex, &bOk);
                if (!bOk)
                    return false;
            }
        }
        pCursor = pCursor->m_pNext;
    }
    pCursor = 0;
    return true;
}

extern "C" bool sub_82A45980(void* pThis, void* pArg, int* pFirst, int* pSecond); // todo callee (retail 82A45980)
extern "C" int sub_82A458D0(void* pThis, int nFirst, int nSecond, void* pArg, void* pOut); // todo callee (retail 82A458D0)

// retail 82A46160 (vtable 8205534C slot 12) - PROVISIONAL name: CDistanceEntityInfo: computes one pair.
extern "C" int CDistanceEntityInfo_Slot12_82A46160(char* pThis, void* pArg, void* pOut)
{
    int nSecond = 0;
    int nFirst = 0;
    ++*(int*)(pThis + 0x4C);
    if (!sub_82A45980(pThis, pArg, &nSecond, &nFirst))
        return 0;
    return sub_82A458D0(pThis, nSecond, nFirst, pArg, pOut);
}

// retail 82A45648 (vtable 8205534C slot 27) - PROVISIONAL name: CDistanceEntityInfo: straight-line distance.
extern "C" int CDistanceEntityInfo_Slot27_82A45648(void* pThis, const float* pFrom, const float* pTo,
                                                  float* pDistance, bool* pValid)
{
    float x = pTo[12] - pFrom[12];
    float y = pTo[13] - pFrom[13];
    float z = pTo[14] - pFrom[14];
    *pDistance = sqrtf(x * x + y * y + z * z);
    *pValid = true;
    return 1;
}

// retail 82A45880 (vtable 8205534C slot 8) - PROVISIONAL name: CDistanceEntityInfo: size of the pair table.
extern "C" int CDistanceEntityInfo_Slot8_82A45880(const char* pThis)
{
    int nStride = *(const int*)(*(const char**)(*(const char**)(pThis + 8) + 8) + 0x14);
    int nTotal = 0;
    for (unsigned int i = 0; i < *(const unsigned int*)(pThis + 0x78); ++i)
        nTotal += *(const int*)(*(const char**)((*(const char***)(pThis + 0x70))[i] + 8) + 0x14);
    return nTotal * nStride;
}

// retail 82A489E8 (vtable 820556CC slot 1) - PROVISIONAL name: CSightEntityInfo: binds its property.
extern "C" int CSightEntityInfo_Slot1_82A489E8(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    int nProp = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A200);
    *(int*)(pThis + 0xD8) = nProp;
    if (nProp == 0)
        nResult = 0;
    return nResult;
}

extern "C" void sub_82A46540(void* pArray, int nCount, int nValue); // todo callee (retail 82A46540)
extern "C" void sub_82A1D830(void* pObj, int nCount);               // todo callee (retail 82A1D830)

// retail 82A46848 (vtable 8205534C slot 7) - PROVISIONAL name: CDistanceEntityInfo: sizes the pair table.
extern "C" int CDistanceEntityInfo_Slot7_82A46848(char* p, int nCount)
{
    if (*(unsigned char*)(p + 0x44))
        return 0;
    *(int*)(p + 0x68) = 0;
    for (unsigned int i = 0; i < *(unsigned int*)(p + 0x78); ++i)
        *(int*)(p + 0x68) += *(int*)((*(char***)(p + 0x70))[i] + 0x20);
    int nTotal = *(int*)(p + 0x68) * nCount;
    sub_82A46540(p + 0x54, nTotal, 0);
    sub_82A1D830(*(void**)(p + 0x64), nTotal);
    return nTotal;
}

struct KyRequest82A471A0
{
    int m_n00;
    void* m_pEntity;
    int m_n08;
    KyRequest82A471A0* m_pNext;
};

// retail 82A471A0 (vtable slot 25) - PROVISIONAL name: CNearestReachableVertexEntityInfo: forgets an entity.
extern "C" void CNearestReachableVertexEntityInfo_Slot25_82A471A0(char* p, void* pEntity)
{
    KyRequest82A471A0*& pFirst = *(KyRequest82A471A0**)(p + 0x6C);
    while (pFirst && pFirst->m_pEntity == pEntity)
        pFirst = pFirst->m_pNext;
    KyRequest82A471A0*& pSecond = *(KyRequest82A471A0**)(p + 0x74);
    while (pSecond && pSecond->m_pEntity == pEntity)
        pSecond = pSecond->m_pNext;
    if (*(int*)(p + 0x1C) != -1)
    {
        KyRequest82A471A0* pCurrent = *(KyRequest82A471A0**)(p + 0x24);
        if (pCurrent && pCurrent->m_pEntity == pEntity)
            sub_82A1C558(p + 0x10);
    }
}

extern "C" char sub_82A1C9F0(void* pThis, void* pNode);       // todo callee: entity-info base XML load (retail 82A1C9F0)
extern "C" void sub_821796C8(void* pVector, void* pItem);     // todo callee: pointer vector push_back (retail 821796C8)
extern "C" void sub_82A45828(void* pCursor, void** ppFirst, void** ppSecond); // todo callee (retail 82A45828)
extern "C" void sub_82A45B98(void* pCursor);                  // todo callee: cursor step (retail 82A45B98)
extern "C" void sub_82A45A68(void* pCursor, int nArg);        // todo callee (retail 82A45A68)
extern "C" void sub_82A45DD8(void* pCursor);                  // todo callee: cursor rewind (retail 82A45DD8)
extern "C" void* sub_82A06B00(void* pThis, void* pFirst, void* pSecond); // todo callee (retail 82A06B00)
extern "C" int sub_82A1D8C0(void* pTable, void* pKey);        // todo callee: pair index (retail 82A1D8C0)
extern "C" float sub_82A165E0(void* pManager, int nIndex);    // todo callee: stamp of a pair (retail 82A165E0)
extern "C" float g_fKynapseNow;                               // retail 82D1FF14
extern int sub_82ABD120(const char* a, const char* b);      // retail 82ABD120 (string compare, 0 when equal)

// retail 82A46640 (vtable 82055384 slot 2) - PROVISIONAL name: CDistanceEntityInfo: XML loader ("ComputeWith").
extern "C" int CDistanceEntityInfo_Slot2_82A46640(char* p, void* pNode)
{
    if (sub_82A1C9F0(p, pNode) == 1)
        return 1;
    const char* pName = sub_82690BC0(pNode);
    if (sub_82ABD120("ComputeWith", pName) == 0)
    {
        const char* pValue = sub_8290FF18(pNode);
        if (pValue)
        {
            char* pList = *(char**)(p + 4) + 0x50;
            for (unsigned i = 0; i < *(unsigned*)(pList + 0xC); ++i)
            {
                if (sub_82ABD120(*(const char**)((*(char***)(pList + 4))[i] + 0x1C), pValue) == 0)
                {
                    char* pFound = (*(char***)(pList + 4))[i];
                    if (pFound)
                    {
                        sub_821796C8(p + 0x6C, &pFound);
                        *(int*)(p + 0x68) += *(int*)(pFound + 0x20);
                        return 1;
                    }
                    break;
                }
            }
        }
    }
    return 0;
}

// retail 82A46730 (vtable 82055384 slot 6) - PROVISIONAL name: CDistanceEntityInfo: ages out stale pairs.
extern "C" int CDistanceEntityInfo_Slot6_82A46730(char* p, int* pBudget)
{
    if (!*(unsigned char*)(p + 0x44))
    {
        float fNow = g_fKynapseNow;
        int nNoValue = *(int*)(*(char**)(p + 4) + 0xA4);
        while (!*(unsigned char*)(p + 0xC0))
        {
            if (!*pBudget)
                return 0;
            --*pBudget;
            void* pFirst = 0;
            void* pSecond = 0;
            sub_82A45828(p + 0xA4, &pFirst, &pSecond);
            void* pKey = sub_82A06B00(p, pFirst, pSecond);
            int nIndex = sub_82A1D8C0(*(void**)(p + 0x64), pKey);
            float fStamp = sub_82A165E0(*(void**)(p + 4), nIndex);
            if (fStamp != 3.4e38f)
            {
                float fAge = fNow - fStamp;
                if (fAge >= *(float*)(p + 0x40) || fAge >= *(float*)(*(char**)(p + 4) + 0x98))
                    sub_82A1D938(*(void**)(p + 0x64), *(unsigned*)(p + 0xC4), &nNoValue);
            }
            sub_82A45B98(p + 0xA4);
        }
        sub_82A45DD8(p + 0xA4);
    }
    return 1;
}

static void CDistanceEntityInfo_ForgetInCursor(char* p, int nDone, int nFirst, int nSecond, int nCursor, void* pEntity)
{
    do
    {
        if (!*(unsigned char*)(p + nDone))
        {
            char* pItem = *(char**)(p + nFirst);
            if (pItem && *(void**)(pItem + 4) == pEntity)
                sub_82A45A68(p + nCursor, 0);
            pItem = *(char**)(p + nSecond);
            if (pItem && *(void**)(pItem + 4) == pEntity)
                sub_82A45B98(p + nCursor);
        }
    } while (!*(unsigned char*)(p + nDone)
             && (*(void**)(*(char**)(p + nFirst) + 4) == pEntity || *(void**)(*(char**)(p + nSecond) + 4) == pEntity));
}

// retail 82A461D0 (vtable 82055384 slot 11) - PROVISIONAL name: CDistanceEntityInfo: forgets an entity.
extern "C" void CDistanceEntityInfo_Slot11_82A461D0(char* p, void* pEntity)
{
    CDistanceEntityInfo_ForgetInCursor(p, 0x98, 0x80, 0x94, 0x7C, pEntity);
    CDistanceEntityInfo_ForgetInCursor(p, 0xC0, 0xA8, 0xBC, 0xA4, pEntity);
    if (*(int*)(p + 0x1C) != -1)
    {
        char* pItem = *(char**)(p + 0x24);
        if (pItem && *(void**)(pItem + 4) == pEntity)
            sub_82A1C558(p + 0x10);
    }
}

// retail 82A46378 (vtable 82055384 slot 9) - PROVISIONAL name: CDistanceEntityInfo: resets the pairs of an entity.
extern "C" void CDistanceEntityInfo_Slot9_82A46378(char* p, char* pEntity)
{
    if (*(unsigned char*)(p + 0x44))
        return;
    float fNoValue;
    int nStride = *(int*)(p + 0x68);
    if (*(char**)(pEntity + 0x60) == *(char**)(p + 8))
    {
        fNoValue = 0.0f;
        int nOffset = 0;
        unsigned nElement = (*(unsigned*)(pEntity + 0x68) - *(unsigned*)(*(char**)(*(char**)(pEntity + 0x60) + 8) + 4)) / 0x14;
        for (unsigned i = 0; i < *(unsigned*)(p + 0x78); ++i)
        {
            char* pSet = (*(char***)(p + 0x70))[i];
            char* pList = *(char**)(pSet + 8);
            for (char* pItem = *(char**)(pList + 8); pItem; pItem = *(char**)(pItem + 0xC))
            {
                int nIndex = (unsigned)(pItem - *(char**)(pList + 4)) / 0x14 + nOffset + nElement * nStride;
                sub_82A1D938(*(void**)(p + 0x64), (unsigned)nIndex, (const int*)&fNoValue);
            }
            nOffset += *(int*)(pSet + 0x20);
        }
    }
    int nOffset = 0;
    for (unsigned i = 0; i < *(unsigned*)(p + 0x78); ++i)
    {
        char* pSet = (*(char***)(p + 0x70))[i];
        if (pSet)
        {
            if (pSet == *(char**)(pEntity + 0x60))
            {
                unsigned nElement = (*(unsigned*)(pEntity + 0x68)
                                     - *(unsigned*)(*(char**)(*(char**)(pEntity + 0x60) + 8) + 4)) / 0x14;
                char* pList = *(char**)(*(char**)(p + 8) + 8);
                for (char* pItem = *(char**)(pList + 8); pItem; pItem = *(char**)(pItem + 0xC))
                {
                    int nIndex = (unsigned)(pItem - *(char**)(pList + 4)) / 0x14 * *(int*)(p + 0x68) + nElement + nOffset;
                    sub_82A1D938(*(void**)(p + 0x64), (unsigned)nIndex, (const int*)&fNoValue);
                }
                return;
            }
            nOffset += *(int*)(pSet + 0x20);
        }
    }
}

// retail 82A45F08 (vtable 82055384 slot 5) - PROVISIONAL name: CDistanceEntityInfo: budgeted update of the pairs.
extern "C" int CDistanceEntityInfo_Slot5_82A45F08(char* p, int* pBudget)
{
    if (*(unsigned char*)(p + 0x44))
        return 1;
    for (char* pNode = *(char**)(*(char**)(p + 0x50) + 8); pNode; pNode = *(char**)(pNode + 0xC))
    {
        void* pFilter = *(void**)(pNode + 4);
        if ((*(char (**)(void*, void*))(*(char**)pFilter + 0x18))(pFilter, p))
            return 1;
    }
    float fNow = sub_82A165E0(*(void**)(p + 4), *(int*)(*(char**)(p + 4) + 0xA8));
    if (*(unsigned char*)(p + 0x98))
        sub_82A45DD8(p + 0x7C);
    int nStale = *(int*)(*(char**)(p + 4) + 0xA4);
    while (!*(unsigned char*)(p + 0x98))
    {
        if (!*pBudget)
            return 0;
        --*pBudget;
        void* pFirst;
        void* pSecond;
        sub_82A45828(p + 0x7C, &pFirst, &pSecond);
        bool bRejected = false;
        for (char* pNode = *(char**)(*(char**)(p + 0x50) + 8); pNode; pNode = *(char**)(pNode + 0xC))
        {
            void* pFilter = *(void**)(pNode + 4);
            if ((*(char (**)(void*, void*, int, int))(*(char**)pFilter + 0x10))(pFilter, p, 0, 0))
            {
                bRejected = true;
                break;
            }
        }
        if (!bRejected)
        {
            void* pKey = *(void**)(p + 0x9C);
            int nIndex = sub_82A1D8C0(*(void**)(p + 0x64), pKey);
            if (nIndex == nStale || fNow - sub_82A165E0(*(void**)(p + 4), nIndex) >= *(float*)(p + 0x3C))
            {
                float fOut;
                sub_82A458D0(p, 0, 0, pKey, &fOut);
            }
        }
        sub_82A45B98(p + 0x7C);
    }
    return 1;
}

extern int sub_82182FD8(void* pCtx, void* pEntity, void* pTarget); // todo callee (retail 82182FD8)
extern "C" void sub_82179CD8(void* pList);                         // todo callee (retail 82179CD8)
extern "C" void sub_82179F40(void* pList);                         // todo callee (retail 82179F40)

// retail 82185020 (vtable 820556CC slot 6) - PROVISIONAL name: CSightEntityInfo: processes queued pairs within a budget.
extern "C" int CSightEntityInfo_Slot6_82185020(char* p, int* pBudget)
{
    if (!p[0x44])
    {
        float fNow = g_fKynapseNow;
        int nArg = *(int*)(*(char**)(p + 4) + 0xA4);
        while (!p[0xC8])
        {
            if (!*pBudget)
                return 0;
            --*pBudget;
            void* pEntity = 0;
            void* pTarget = 0;
            if (*(void**)(p + 0xB0) && *(void**)(p + 0xC4))
            {
                pEntity = *(void**)(*(char**)(p + 0xB0) + 4);
                pTarget = *(void**)(*(char**)(p + 0xC4) + 4);
            }
            int nPair = sub_82182FD8(p, pEntity, pTarget);
            nPair = sub_82A1D8C0(*(void**)(p + 0x6C), (void*)nPair);
            float fStamp = sub_82A165E0(*(void**)(p + 4), nPair);
            if (fStamp != 3.4e38f
                && (fNow - fStamp >= *(float*)(p + 0x40) || fNow - fStamp >= *(float*)(*(char**)(p + 4) + 0x98)))
                sub_82A1D938(*(void**)(p + 0x6C), *(unsigned int*)(p + 0xCC), &nArg);
            sub_82179CD8(p + 0xAC);
        }
        sub_82179F40(p + 0xAC);
    }
    return 1;
}

// retail 82A47508 (vtable 820554B4 slot 13) - PROVISIONAL name: CNearestSeenEntityEntityInfo: finds the nearest visible entity.
extern "C" int CNearestSeenEntityEntityInfo_Slot13_82A47508(char* p, void* pSelf, void** ppOut, char* pDone)
{
    char* pIt = p + 0x10;
    if (pIt[0x18])
    {
        *(float*)(p + 0x84) = 3.4e38f;
        *(void**)(p + 0x80) = 0;
    }
    for (unsigned short i = 0; *(int*)(pIt + 0xC) != -1 && i < *(unsigned int*)(p + 0x88); ++i)
    {
        if (sub_82A1C488(pIt) != pSelf)
        {
            void* pOther = sub_82A1C488(pIt);
            if (pOther)
            {
                float fDistance = 3.4e38f;
                if (!sub_82A07990(*(void**)(p + 0x78), pSelf, pOther, &fDistance, 1, 0))
                {
                    *pDone = 1;
                    return 0;
                }
                if (fDistance < *(float*)(p + 0x84))
                {
                    unsigned char bVisible = 0;
                    if (!sub_821797B8(*(void**)(p + 0x7C), pSelf, pOther, &bVisible, 1, 0))
                    {
                        *pDone = 1;
                        return 0;
                    }
                    if (bVisible)
                    {
                        *(void**)(p + 0x80) = pOther;
                        *(float*)(p + 0x84) = fDistance;
                    }
                }
            }
        }
        sub_82A1C558(pIt);
    }
    if (*(int*)(pIt + 0xC) != -1)
    {
        *pDone = 0;
        return 1;
    }
    *ppOut = *(void**)(p + 0x80);
    *pDone = 1;
    return 1;
}

// retail 82184BF8 (vtable 820556CC slot 9) - PROVISIONAL name: CSightEntityInfo: queues the pairs touching a changed vertex.
extern "C" void CSightEntityInfo_Slot9_82184BF8(char* p, char* pChange)
{
    if (p[0x44])
        return;
    char* pGraph = *(char**)(pChange + 0x60);
    if (pGraph == *(char**)(p + 8))
    {
        unsigned int nFirst = 0;
        int nColumn = (int)((unsigned int)(*(char**)(pChange + 0x68) - *(char**)(*(char**)(pGraph + 8) + 4)) / 0x14)
                    * *(int*)(p + 0x70);
        int nArg = *(int*)(*(char**)(p + 4) + 0xA4);
        for (unsigned int i = 0; i < *(unsigned int*)(p + 0x80); ++i)
        {
            char* pItem = (*(char***)(p + 0x78))[i];
            char* pList = *(char**)(pItem + 8);
            for (char* pNode = *(char**)(pList + 8); pNode; pNode = *(char**)(pNode + 0xC))
                sub_82A1D938(*(void**)(p + 0x6C),
                             (unsigned int)(pNode - *(char**)(pList + 4)) / 0x14 + nFirst + nColumn, &nArg);
            nFirst += *(int*)(pItem + 0x20);
        }
    }
    int nArg2 = *(int*)(*(char**)(p + 4) + 0xA4);
    int nBase = 0;
    for (unsigned int j = 0; j < *(unsigned int*)(p + 0x80); ++j)
    {
        char* pItem = (*(char***)(p + 0x78))[j];
        if (!pItem)
            continue;
        if (pItem == *(char**)(pChange + 0x60))
        {
            int nRow = (unsigned int)(*(char**)(pChange + 0x68) - *(char**)(*(char**)(pItem + 8) + 4)) / 0x14 + nBase;
            for (char* pNode = *(char**)(*(char**)(*(char**)(p + 8) + 8) + 8); pNode; pNode = *(char**)(pNode + 0xC))
                sub_82A1D938(*(void**)(p + 0x6C),
                             (int)((unsigned int)(pNode - *(char**)(*(char**)(*(char**)(p + 8) + 8) + 4)) / 0x14)
                                 * *(int*)(p + 0x70) + nRow,
                             &nArg2);
            return;
        }
        nBase += *(int*)(pItem + 0x20);
    }
}

extern "C" void sub_82179B98(void* pList, int nArg); // todo callee (retail 82179B98)

// retail 82184A40 (vtable 820556CC slot 11) - PROVISIONAL name: CSightEntityInfo: drops an entity from the pair queues.
extern "C" void CSightEntityInfo_Slot11_82184A40(char* p, void* pEntity)
{
    // ORIGINAL BUG: the loop conditions read both queue heads without null checks
    do
    {
        if (!p[0xA0])
        {
            if (*(char**)(p + 0x88) && *(void**)(*(char**)(p + 0x88) + 4) == pEntity)
                sub_82179B98(p + 0x84, 0);
            if (*(char**)(p + 0x9C) && *(void**)(*(char**)(p + 0x9C) + 4) == pEntity)
                sub_82179CD8(p + 0x84);
        }
    } while (!p[0xA0] && (*(void**)(*(char**)(p + 0x88) + 4) == pEntity || *(void**)(*(char**)(p + 0x9C) + 4) == pEntity));
    do
    {
        if (!p[0xC8])
        {
            if (*(char**)(p + 0xB0) && *(void**)(*(char**)(p + 0xB0) + 4) == pEntity)
                sub_82179B98(p + 0xAC, 0);
            if (*(char**)(p + 0xC4) && *(void**)(*(char**)(p + 0xC4) + 4) == pEntity)
                sub_82179CD8(p + 0xAC);
        }
    } while (!p[0xC8] && (*(void**)(*(char**)(p + 0xB0) + 4) == pEntity || *(void**)(*(char**)(p + 0xC4) + 4) == pEntity));
    if (*(int*)(p + 0x1C) != -1 && *(char**)(p + 0x24) && *(void**)(*(char**)(p + 0x24) + 4) == pEntity)
        sub_82A1C558(p + 0x10);
}

extern "C" void sub_82A1E478(void* pState, void* pExtra); // todo callee (retail 82A1E478)
extern void* sub_82A1B228(void* pObj, const void* pKey);
extern "C" char unk_82D22B08[];

struct KyVertexResult8205323C
{
    const void* m_pVtbl;
    void*       m_pResult;
    int         m_nIndex;
};

struct KyVertexQuery8207CAEC
{
    const void* m_pVtbl;
    float       m_fUnknown04[3];
    int         m_nUnknown10[16];
    char        m_Unknown50[8];
    char        m_bUnknown58;
};

extern "C" const char unk_8205323C[];
extern "C" const char unk_8207CAEC[];

// PROVISIONAL name: CNearestReachableVertexEntityInfo vtable slot 13
int CNearestReachableVertexEntityInfo_Slot13_82A469C0(char* pThis, char* pSelf, void** ppOut, char* pDone)
{
    void* pObj = 0;
    if (*(void**)(pSelf + 0x18))
        pObj = sub_82A1B228(*(void**)(pSelf + 0x18), unk_82D22B08);
    if (pObj)
    {
        KyVertexResult8205323C result;
        result.m_pVtbl = unk_8205323C;
        result.m_pResult = 0;
        result.m_nIndex = -1;
        KyVertexQuery8207CAEC query;
        query.m_pVtbl = unk_8207CAEC;
        for (int i = 0; i < 3; ++i)
            query.m_fUnknown04[i] = 0.0f;
        for (int j = 0; j < 16; ++j)
            query.m_nUnknown10[j] = 0;
        query.m_bUnknown58 = 0;
        sub_82A1E478(&query, &result);
        typedef char (*FindFn)(void*, void*, void*);
        if ((*(FindFn**)pObj)[0x20 / 4](pObj, pSelf + 0x30, &query) == 1)
            *ppOut = result.m_pResult;
        else
            *ppOut = 0;
    }
    else
        *ppOut = 0;
    *pDone = 1;
    return 1;
}

extern void* sub_82A19468(void* pEntity, const void* pKey);
extern "C" char sub_82A1EE48(const float* pTo, const float* pFrom, const float* pDirection, float fA, float fB); // todo callee (retail 82A1EE48)
extern "C" char unk_82D1E82C[];
extern "C" char unk_82D1DE78[];
extern "C" char unk_82D1EB68[];

struct KyEyeCallback82053210
{
    unsigned m_nVtbl;
    void*    m_pEntity;
};

struct KySightState8207CAEC
{
    unsigned m_nVtbl;
    float    m_afPosition[3];
    int      m_nUnknown10[16];
    char     m_Unknown50[8];
    char     m_bUnknown58;
};

// PROVISIONAL name: CSightEntityInfo vtable slot 13 (per 820556CC): is the target visible from the eyes.
int CSightEntityInfo_Slot13_82A48A48(char* pThis, char* pSelf, char* pTarget, unsigned char* pVisible, char* pDone)
{
    char* pView = (char*)sub_82A19468(pSelf, unk_82D1E82C);
    char* pEyes = (char*)sub_82A19468(pSelf, unk_82D1DE78);
    char* pLook = (char*)sub_82A19468(pSelf, unk_82D1EB68);
    char* pTargetEyes = (char*)sub_82A19468(pTarget, unk_82D1DE78);

    KySightState8207CAEC from;
    from.m_nVtbl = 0x8207CAEC;
    from.m_afPosition[0] = *(float*)(pSelf + 0x30);
    from.m_afPosition[1] = *(float*)(pSelf + 0x34);
    from.m_afPosition[2] = *(float*)(pSelf + 0x38);
    for (int i = 0; i < 16; ++i)
        from.m_nUnknown10[i] = 0;
    from.m_bUnknown58 = 0;
    if (pEyes)
    {
        float x = *(float*)(pEyes + 4), y = *(float*)(pEyes + 8), z = *(float*)(pEyes + 0xC);
        from.m_bUnknown58 = 0;
        from.m_afPosition[0] = x;
        from.m_afPosition[1] = y;
        from.m_afPosition[2] = z;
    }
    KySightState8207CAEC to;
    to.m_nVtbl = 0x8207CAEC;
    to.m_afPosition[0] = *(float*)(pTarget + 0x30);
    to.m_afPosition[1] = *(float*)(pTarget + 0x34);
    to.m_afPosition[2] = *(float*)(pTarget + 0x38);
    for (int j = 0; j < 16; ++j)
        to.m_nUnknown10[j] = 0;
    to.m_bUnknown58 = 0;
    if (pTargetEyes)
    {
        float x = *(float*)(pTargetEyes + 4), y = *(float*)(pTargetEyes + 8), z = *(float*)(pTargetEyes + 0xC);
        to.m_bUnknown58 = 0;
        to.m_afPosition[0] = x;
        to.m_afPosition[1] = y;
        to.m_afPosition[2] = z;
    }
    KyEyeCallback82053210 selfCallback;
    selfCallback.m_pEntity = pSelf;
    selfCallback.m_nVtbl = 0x82053210;
    sub_82A1E478(&from, &selfCallback);
    KyEyeCallback82053210 targetCallback;
    targetCallback.m_nVtbl = 0x82053210;
    targetCallback.m_pEntity = pTarget;
    sub_82A1E478(&to, &targetCallback);

    float afDirection[3];
    afDirection[0] = *(float*)(pSelf + 0x48);
    afDirection[1] = *(float*)(pSelf + 0x4C);
    afDirection[2] = *(float*)(pSelf + 0x50);
    if (pView)
    {
        float fAngleA = *(float*)(pView + 4);
        float fAngleB = *(float*)(pView + 8);
        if (pLook)
        {
            afDirection[0] = *(float*)(pLook + 4);
            afDirection[1] = *(float*)(pLook + 8);
            afDirection[2] = *(float*)(pLook + 0xC);
        }
        if (!sub_82A1EE48(to.m_afPosition, from.m_afPosition, afDirection, fAngleB, fAngleA))
        {
            *pVisible = 0;
            *pDone = 1;
            return 1;
        }
    }
    unsigned char bVisible = 1;
    if (sub_821797B8(*(void**)(pThis + 0xD8), pSelf, pTarget, &bVisible, 1, 0) == 0)
        return 0;
    *pVisible = bVisible;
    *pDone = 1;
    return 1;
}

extern "C" void sub_82A1C628(void* pThis, void* pA, void* pB);  // retail 82A1C628 (base constructor)
extern "C" void* sub_82A1D7B0(void* pMem, int nParam);          // retail 82A1D7B0 (0x10 object constructor)

// retail 82A47688 (PROVISIONAL name): base constructor under CNearestEntityInfoBase (called by 82A476F8 and 82A45758).
extern "C" void* kyEntityInfo_ConstructBase_82A47688(char* p, void* pA, char* pB)
{
    sub_82A1C628(p, pA, pB);
    *(unsigned*)p = 0x820553D8;
    *(int*)(p + 0x58) = 0;
    *(unsigned*)(p + 0x54) = 0x820553D4;
    *(int*)(p + 0x5C) = 0;
    *(int*)(p + 0x60) = 0;
    int nParam = *(int*)(pB + 0xAC);
    void* pMem = sub_82185520(0x10);
    *(void**)(p + 0x64) = pMem ? sub_82A1D7B0(pMem, nParam) : 0;
    return p;
}

// retail 82A46C38 (CDistanceEntityInfo slot 10) - PROVISIONAL name: tail call into the virtual at +0x24
extern "C" void CDistanceEntityInfo_Slot10_82A46C38(void* pThis)
{
    (*(void (**)(void*))(*(char**)pThis + 0x24))(pThis);
}

// retail 82A46C48 (CNearestReachableVertexEntityInfo slot 22) - PROVISIONAL name
extern "C" int CNearestReachableVertexEntityInfo_Slot22_82A46C48(char* pThis)
{
    return *(int*)(*(char**)(*(char**)(pThis + 8) + 8) + 0x14);
}
