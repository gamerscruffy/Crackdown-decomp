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
