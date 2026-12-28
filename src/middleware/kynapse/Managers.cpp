// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Managers.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A0E890 (not decompiled yet).
class CPathWayManager
{
public:
    CPathWayManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathWayManager* Create();

    unsigned char m_Unknown00[0x10];
};

// retail 82A0E980
CPathWayManager* CPathWayManager::Create()
{
    return new CPathWayManager();
}

// Constructor 82A20960 (not decompiled yet).
class CGraphManager
{
public:
    CGraphManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphManager* Create();

    unsigned char m_Unknown00[0x24];
};

// retail 82A20F78
CGraphManager* CGraphManager::Create()
{
    return new CGraphManager();
}

// Constructor 82A2FDD0 (not decompiled yet).
class CPathObjectManager
{
public:
    CPathObjectManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathObjectManager* Create();

    unsigned char m_Unknown00[0x24];
};

// retail 82A302A8
CPathObjectManager* CPathObjectManager::Create()
{
    return new CPathObjectManager();
}

// retail 82A0E5E0 (PROVISIONAL name): returns the class key (retail 82D1EFB8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPathWayManager_GetClassKey_82A0E5E0()
{
    return (const void*)0x82D1EFB8;
}

// retail 82A103C8 (PROVISIONAL name): returns the class key (retail 82D1F5EC) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CScriptManager_GetClassKey_82A103C8()
{
    return (const void*)0x82D1F5EC;
}

// retail 82A176E8 (PROVISIONAL name): returns the class key (retail 82D20B58) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CEntityInfoManager_GetClassKey_82A176E8()
{
    return (const void*)0x82D20B58;
}

// retail 82A20510 (PROVISIONAL name): returns the class key (retail 82D23DA0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGraphManager_GetClassKey_82A20510()
{
    return (const void*)0x82D23DA0;
}

// retail 82A2FE48 (PROVISIONAL name): returns the class key (retail 82D27178) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPathObjectManager_GetClassKey_82A2FE48()
{
    return (const void*)0x82D27178;
}

// retail 82A39220 (PROVISIONAL name): returns the class key (retail 82D29844) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPathFinder_GetClassKey_82A39220()
{
    return (const void*)0x82D29844;
}

// retail 82A48DE0 (PROVISIONAL name): returns the class key (retail 82D2ADE0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CSoundManager_GetClassKey_82A48DE0()
{
    return (const void*)0x82D2ADE0;
}

extern const char* sub_82690BC0(const void* pNode);                    // retail 82690BC0 (XML node name)
extern "C" int _stricmp(const char* a, const char* b);                  // retail 82ABD120
extern void* sub_82A18768(const void* pNode, const char* pName);       // retail 82A18768 (XML node's named attribute)
extern unsigned char sub_82A0E700(void* pThis, void* pData, void* pRaw); // retail 82A0E700
extern unsigned char sub_82A104B0(void* pThis, void* pData, void* pRaw); // retail 82A104B0
extern int cTraversalParams_Slot15_82184928(char* pThis, void* pNode);  // retail 82184928 (identical-body fold: base loader)

// retail 82A0E8E8 (vtable 82053A6C slot 2) - PROVISIONAL name: CPathWayManager XML loader: a "PathWay" element with raw data is
// read by 82A0E700, any other element by the base loader.
int CPathWayManager_Slot2_82A0E8E8(char* pThis, char* pNode)
{
    if (pNode == 0)
        return 0;
    if (_stricmp(sub_82690BC0(pNode), "PathWay") != 0)
        return cTraversalParams_Slot15_82184928(pThis, pNode);
    void* pData = *(void**)(pNode + 0xC);
    if (pData != 0)
    {
        void* pRaw = sub_82A18768(pNode, "RawData");
        if (pRaw != 0)
            return sub_82A0E700(pThis, pData, pRaw) != 0;
    }
    return 0;
}

// retail 82A106F0 (vtable 82053B54 slot 2) - PROVISIONAL name: CScriptManager XML loader, the same shape for "Script" elements.
int CScriptManager_Slot2_82A106F0(char* pThis, char* pNode)
{
    if (pNode == 0)
        return 0;
    if (_stricmp(sub_82690BC0(pNode), "Script") != 0)
        return cTraversalParams_Slot15_82184928(pThis, pNode);
    void* pData = *(void**)(pNode + 0xC);
    if (pData != 0)
    {
        void* pRaw = sub_82A18768(pNode, "RawData");
        if (pRaw != 0)
            return sub_82A104B0(pThis, pData, pRaw) != 0;
    }
    return 0;
}

extern const void* sub_82A18900(const void* pNode, unsigned int nIndex);     // retail 82A18900 (XML node child)
extern void sub_82A20E20(void* pArray, int nCount);                          // retail 82A20E20 (reserves the graph array)
extern bool kyAgent_ReadChildren_82A271F0(void* pThis, const char* pNode);   // retail 82A271F0 (Agents.cpp)
extern unsigned char sub_82A21EB0(unsigned int nSize);                       // retail 82A21EB0

// retail 82A20FB0 (vtable 820542A4 slot 2) - PROVISIONAL name: CGraphManager XML loader: reserves one entry per "Traversal" child, reads
// the children, then (unless +0x10 was set) prepares the largest buffer any flagged graph asks for.
int CGraphManager_Slot2_82A20FB0(char* pThis, char* pNode)
{
    if (pNode == 0)
        return 0;
    int nGraphs = 0;
    pThis[0x10] = 0;
    for (unsigned int i = 0; i < *(const unsigned int*)(pNode + 0x20); i++)
    {
        const void* pChild = sub_82A18900(pNode, i);
        if (pChild != 0 && _stricmp(sub_82690BC0(pChild), "Traversal") == 0)
            nGraphs++;
    }
    sub_82A20E20(pThis + 0x14, nGraphs);
    if (!kyAgent_ReadChildren_82A271F0(pThis, pNode))
        return 0;
    if (pThis[0x10] == 0)
    {
        unsigned int nMax = 0;
        unsigned int nCount = *(unsigned int*)(pThis + 8);
        if (nCount > 0)
        {
            char** ppGraph = *(char***)(pThis + 4);
            do
            {
                const unsigned int* pInfo = *(const unsigned int**)(*ppGraph++ + 0x84);
                if ((pInfo[1] & 1) == 1 && pInfo[5] > nMax)
                    nMax = pInfo[5];
            } while (--nCount != 0);
            if (nMax != 0 && !sub_82A21EB0(nMax))
                return 0;
        }
    }
    return 1;
}

extern const char* sub_8290FF18(const void* pNode);                          // retail 8290FF18 (XML node value, folded getter)
extern "C" int atoi(const char* p);                                          // retail 82AB5EA8
extern void sub_82A174B0(void* pArray, unsigned int nCount);                 // retail 82A174B0 (array reserve)
extern void sub_821796C8(void* pArray, void* const* ppItem);                 // retail 821796C8 (array push)
extern void sub_82A173C0(void* pArray, void* const* ppItem);                 // retail 82A173C0 (array push)
extern void* sub_82A17828(void* pNew, void* pManager, void* pData, int nCount); // retail 82A17828 (profile ctor)
extern void* sub_82A17C10(const char* pName);                                // retail 82A17C10 (filter class lookup)
extern char* sub_82A17AB8();                                                 // retail 82A17AB8 (filter class registry)

// retail 82A17DE0 - PROVISIONAL name: CEntityInfoManager: creates one filter per "Filter" child, of the class its "Class"
// attribute names, and keeps those that accept the node (array at +0x60).
bool CEntityInfoManager_ReadFilters_82A17DE0(char* pThis, char* pNode)
{
    if (pNode)
    {
        void* pArray = pThis + 0x60;
        sub_82A174B0(pArray, *(unsigned int*)(pNode + 0x20));
        for (unsigned int i = 0; i < *(const unsigned int*)(pNode + 0x20); i++)
        {
            const char* pChild = (const char*)sub_82A18900(pNode, i);
            if (_stricmp(sub_82690BC0(pChild), "Filter") != 0)
                continue;
            const char* pValue = *(const char* const*)(pChild + 0xC);
            if (pValue == 0 || *pValue == 0)
                continue;
            void* pAttr = sub_82A18768(pChild, "Class");
            if (pAttr == 0)
                continue;
            const char* pName = sub_8290FF18(pAttr);
            if (pName == 0)
                continue;
            char* pEntry = (char*)sub_82A17C10(pName);
            if (pEntry == 0)
            {
                // ORIGINAL BUG: walks the registry without doing anything (stripped diagnostics).
                for (int k = 0; k < *(int*)(sub_82A17AB8() + 0x400); k++)
                {
                }
                continue;
            }
            typedef void* (*tCreate)(const char*);
            void* pFilter = (*(tCreate*)(pEntry + 8))(pValue);
            typedef unsigned char (*tRead)(void*, const void*);
            if (!((tRead)(*(void***)pFilter)[1])(pFilter, pChild))
            {
                typedef void (*tDelete)(void*, int);
                ((tDelete)(*(void***)pFilter)[0])(pFilter, 1);
                continue;
            }
            sub_82A173C0(pArray, &pFilter);
        }
    }
    return true;
}

// retail 82A17F38 - PROVISIONAL name: CEntityInfoManager: one 0x24-byte profile per "Profile" child (array at +0x50).
bool CEntityInfoManager_ReadProfiles_82A17F38(char* pThis, char* pNode)
{
    void* pArray = pThis + 0x50;
    sub_82A174B0(pArray, *(unsigned int*)(pNode + 0x20));
    for (unsigned int i = 0; i < *(const unsigned int*)(pNode + 0x20); i++)
    {
        const char* pChild = (const char*)sub_82A18900(pNode, i);
        if (_stricmp(sub_82690BC0(pChild), "Profile") != 0)
            continue;
        void* pData = *(void* const*)(pChild + 0xC);
        if (pData == 0)
            continue;
        void* pProfile = 0;
        void* pAttr = sub_82A18768(pChild, "MaxCount");
        if (pAttr != 0)
        {
            int nCount = atoi(sub_8290FF18(pAttr));
            void* pNew = sub_82185520(0x24);
            if (pNew != 0)
                pProfile = sub_82A17828(pNew, pThis, pData, nCount);
        }
        sub_821796C8(pArray, &pProfile);
    }
    return true;
}

extern const char* sub_8290FF18(const void* pNode);                    // retail 8290FF18 (XML node value)
extern "C" int atoi(const char* s);                                     // retail 82AB5EA8

// retail 82A2F440 (vtable 82054774 slot 2) - PROVISIONAL name: CPathObjectManager XML loader.
int CPathObjectManager_Slot2_82A2F440(char* pThis, void* pNode)
{
    if (pNode == 0)
        return 0;
    const char* pNameMax = sub_82690BC0(pNode);
    if (_stricmp(pNameMax, "MaxNbPathObjects") == 0)
    {
        const char* pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x10) = atoi(pValue);
        return 1;
    }
    const char* pNameCal = sub_82690BC0(pNode);
    if (_stricmp(pNameCal, "CallbackSize") == 0)
    {
        const char* pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x1C) = atoi(pValue);
        return 1;
    }
    return cTraversalParams_Slot15_82184928(pThis, pNode);
}

// retail 82A48DF0 (vtable 8205571C slot 3) - PROVISIONAL name: CSoundManager XML loader.
int CSoundManager_Slot3_82A48DF0(char* pThis, void* pNode)
{
    if (pNode == 0)
        return 0;
    const char* pName;
    const char* pValue;
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "MaxWorldSounds") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x8) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsCombat") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0xC) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsWorld") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x10) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsPlayer") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x14) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsDanger") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x18) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsCarcass") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x1C) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsMeat") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x20) = atoi(pValue);
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "NbReservedSoundsGarbage") == 0)
    {
        pValue = sub_8290FF18(pNode);
        if (pValue == 0)
            return 0;
        *(int*)(pThis + 0x24) = atoi(pValue);
        return 1;
    }
    return cTraversalParams_Slot15_82184928(pThis, pNode);
}

// retail 82A49028 (vtable 8205571C slot 7) - PROVISIONAL name: CSoundManager: whether the queues have room.
extern "C" bool CSoundManager_Slot7_82A49028(const int* p)
{
    if (p[2] <= 0)
        return false;
    return p[9] + p[8] + p[7] + p[6] + p[5] + p[4] + p[3] <= p[2];
}

extern "C" float g_fKynapseNow; // retail 82D1FF14
extern "C" void sub_82A49438(void* pThis, int nIndex, int nPrevious); // todo callee (retail 82A49438)

struct KySound82A494C0
{
    char m_Unknown00[0x1C];
    float m_fExpiry;
    int m_nNext;
};

// retail 82A494C0 (vtable 8205571C slot 5) - PROVISIONAL name: CSoundManager: drops expired sounds.
extern "C" void CSoundManager_Slot5_82A494C0(char* p)
{
    if (*(float*)(p + 0x4C) == g_fKynapseNow)
        return;
    int i = *(int*)(p + 0x48);
    int nPrevious = -1;
    if (i != -1)
    {
        do
        {
            KySound82A494C0* pSound = (*(KySound82A494C0**)(p + 4)) + i;
            if (pSound->m_fExpiry <= g_fKynapseNow && pSound->m_fExpiry != -1.0f)
            {
                int nNext = pSound->m_nNext;
                sub_82A49438(p, i, nPrevious);
                i = nNext;
            }
            else
            {
                nPrevious = i;
                i = pSound->m_nNext;
            }
        } while (i != -1);
    }
    *(float*)(p + 0x4C) = g_fKynapseNow;
}

extern bool kyAgent_ReadChildren_82A271F0(void* pThis, const char* pNode); // retail 82A271F0 (Agents.cpp)

// retail 82A0E5F0 (vtable 82053A6C slot 1) - PROVISIONAL name: CPathWayManager: reads its parameters.
extern "C" bool CPathWayManager_Slot1_82A0E5F0(void* pThis, const char* pNode)
{
    if (!pNode)
        return false;
    return kyAgent_ReadChildren_82A271F0(pThis, pNode) != 0;
}

// retail 82A166C8 (vtable 82053D94 slot 3) - PROVISIONAL name: CEntityInfoManager: resets itself and its infos.
extern "C" void CEntityInfoManager_Slot3_82A166C8(char* p)
{
    *(int*)(p + 0x80) = 0;
    *(int*)(p + 0x90) = 0;
    *(int*)(p + 0xA8) = -1;
    *(float*)(p + 0xC0) = g_fKynapseNow;
    *(float*)(p + 0xB8) = g_fKynapseNow;
    *(unsigned char*)(p + 0xC8) = 1;
    *(float*)(p + 0xC4) = 0.0f;
    *(float*)(p + 0xBC) = 0.0f;
    *(float*)(p + 0x10) = 0.0f;
    for (unsigned int i = 0; i < *(unsigned int*)(p + 0x7C); ++i)
    {
        void* pInfo = (*(void***)(p + 0x74))[i];
        (*(void (**)(void*))(*(char**)pInfo + 0x10))(pInfo);
    }
    *(float*)(p + 0xB4) = 0.0f;
}

extern "C" int* g_pKySoundManager;            // retail 82D2ADDC
extern "C" bool sub_82A49088(void* pThis); // todo callee (retail 82A49088)

struct KySoundSlot8205571C
{
    float m_fA;
    float m_fB;
    float m_fC;
    int m_nD;
    char m_Unknown14[0x24 - 0x14];
    KySoundSlot8205571C() : m_fA(0.0f), m_fB(0.0f), m_fC(0.0f), m_nD(0) {}
    virtual void Unused() {}
    void* operator new[](size_t nSize) throw() { return sub_82185520(nSize); }
};

// retail 82A49200 (vtable 82055720 slot 1) - PROVISIONAL name: CSoundManager initialisation.
extern "C" bool CSoundManager_Slot1_82A49200(int* p, const char* pNode)
{
    p[3] = 1;
    p[4] = 1;
    p[5] = 1;
    p[6] = 1;
    p[7] = 1;
    p[8] = 1;
    p[9] = 1;
    p[2] = 0x40;
    *(float*)&p[0x13] = g_fKynapseNow;
    if (pNode && kyAgent_ReadChildren_82A271F0(p, pNode) && ((bool (*)(void*))(*(void***)p)[6])(p))
    {
        p[1] = (int)new KySoundSlot8205571C[(unsigned)p[2]];
        if (sub_82A49088(p))
        {
            g_pKySoundManager = p;
            return true;
        }
    }
    return false;
}

extern "C" void* sub_82A2FAD8(void* pMemory, int nArg); // todo callee (retail 82A2FAD8)
extern "C" void* g_pKynapseTimer;
extern "C" int sub_82A15580(void* pManager, void* pKey); // retail 82A15580

struct KyPathObjectSlot82054774
{
    void* m_pObject;
    void* operator new[](size_t nSize) throw() { return sub_82185520(nSize); }
};

// retail 82A2FF58 (vtable 82054774 slot 1) - PROVISIONAL name: CPathObjectManager initialisation.
extern "C" int CPathObjectManager_Slot1_82A2FF58(char* p, const char* pNode)
{
    *(unsigned int*)(p + 0x10) = 0x14;
    *(int*)(p + 0x1C) = *(int*)((char*)g_pKynapseTimer + 0x10);
    *(int*)(p + 0xC) = sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    if (!kyAgent_ReadChildren_82A271F0(p, pNode))
        return 0;
    *(KyPathObjectSlot82054774**)(p + 4) = new KyPathObjectSlot82054774[*(unsigned int*)(p + 0x10)];
    for (unsigned int i = 0; i < *(unsigned int*)(p + 0x10); ++i)
        (*(void***)(p + 4))[i] = 0;
    void* pMemory = sub_82185520(0x1C);
    *(void**)(p + 0x20) = pMemory ? sub_82A2FAD8(pMemory, *(int*)(p + 0x1C)) : 0;
    return 1;
}

extern char* Glob_82D1FF2C;                  // retail 82D1FF2C (Kynapse kernel instance)
extern const float Glob_82D224A8[3];         // retail 82D224A8 (zero vector)
extern "C" void sub_82A14F98(void* pKernel, void (*pfn)(), void* pArg, int nA, int nB); // retail 82A14F98 (register callback)
extern "C" void sub_82A16658();              // retail 82A16658

// retail 82A17568 (PROVISIONAL name): CEntityInfoManager constructor (vtable 82053D94).
void* CEntityInfoManager_Ctor_82A17568(char* p)
{
    *(unsigned*)p = 0x82053D94;
    float f = 0.0f;
    float fStep = Glob_82D1FF2C ? *(float*)(Glob_82D1FF2C + 0xC) : f;
    *(float*)(p + 0x10) = f;
    *(float*)(p + 4) = fStep * 10.0f;
    p[0x14] = 1;
    *(float*)(p + 8) = 0.3f;
    *(int*)(p + 0xC) = 0;
    for (int i = 0x18; i <= 0x2C; i += 4)
        *(int*)(p + i) = 0;
    *(int*)(p + 0x30) = -1;
    *(int*)(p + 0x34) = -1;
    *(float*)(p + 0x40) = Glob_82D224A8[0];
    *(float*)(p + 0x44) = Glob_82D224A8[1];
    *(float*)(p + 0x48) = Glob_82D224A8[2];
    *(float*)(p + 0x4C) = f;
    *(unsigned*)(p + 0x50) = 0x8207CAF0;
    *(int*)(p + 0x54) = 0;
    *(int*)(p + 0x58) = 0;
    *(int*)(p + 0x5C) = 0;
    *(unsigned*)(p + 0x60) = 0x820553D4;
    *(int*)(p + 0x64) = 0;
    *(int*)(p + 0x68) = 0;
    *(int*)(p + 0x6C) = 0;
    *(unsigned*)(p + 0x70) = 0x820553D4;
    *(int*)(p + 0x74) = 0;
    *(int*)(p + 0x78) = 0;
    *(int*)(p + 0x7C) = 0;
    *(float*)(p + 0x94) = 0.5f;
    *(int*)(p + 0xA0) = 0x10;
    *(float*)(p + 0x98) = 5.0f;
    p[0x88] = 0;
    *(float*)(p + 0xB0) = 0.9f;
    *(int*)(p + 0x9C) = 0;
    *(int*)(p + 0xAC) = 4;
    sub_82A14F98(Glob_82D1FF2C, sub_82A16658, p, -1, -1);
    return p;
}

extern void* sub_82185520(unsigned int nSize);                  // Kynapse's allocator (retail 82185520)
extern "C" void* sub_82A06770(void* pMem, void* pParam);        // retail 82A06770 (0x1C list constructor)

// retail 82A17828 (PROVISIONAL name): entity profile (vtable 82053DAC) constructor: copies the name and builds its list.
void* CEntityProfile_Ctor_82A17828(char* p, int nUnknown, const char* pName, void* pParam)
{
    *(int*)(p + 4) = nUnknown;
    *(unsigned*)p = 0x82053DAC;
    *(int*)(p + 0x10) = 0;
    *(unsigned*)(p + 0xC) = 0x820553D4;
    *(int*)(p + 0x14) = 0;
    *(int*)(p + 0x18) = 0;
    *(void**)(p + 0x20) = pParam;
    const char* q = pName;
    while (*q++) {}
    char* pCopy = (char*)sub_82185520((unsigned)(q - pName));
    *(char**)(p + 0x1C) = pCopy;
    char c;
    do
    {
        c = *pName++;
        *pCopy++ = c;
    } while (c);
    void* pList = sub_82185520(0x1C);
    if (pList)
        pList = sub_82A06770(pList, pParam);
    *(void**)(p + 8) = pList;
    return p;
}
