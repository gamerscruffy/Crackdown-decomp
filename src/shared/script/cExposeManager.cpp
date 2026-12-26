// z:\rtw\depts\prog\libraries\shared\script\Exposure\cExposeManager.cpp (part: Lua argument readers, manager singleton)
// Function names are PROVISIONAL (made up from behaviour). Callees that are not decompiled yet keep retail names.
#include "fundamental/Memory.h"
#include "script/cExposeManager.h"
#include "script/cExposeObject.h"
#include "script/cScriptHost.h"
#include <string>
extern "C"
{
#include "../../middleware/lua/lua.h"
#include "../../middleware/lua/lauxlib.h"
}

// Layout recovered from retail 825608A8 (size 0xC60): two polymorphic bases, each a 256-slot pointer registry
// (slots deleted on destruction, retail 825616D0), then a third inline registry. Names PROVISIONAL.
class cExposeRegistryA
{
public:
    virtual ~cExposeRegistryA();
    int m_nPad04, m_nPad08, m_nPad0C;
    int m_nField10;                           // +0x10 zeroed
    int m_aPad14[3];
    void** m_pEnd;                            // +0x20 (points at the slots below)
    int m_aPad24[3];
    void* m_aSlots[256];                      // +0x30
};

class cExposeRegistryB
{
public:
    virtual ~cExposeRegistryB();              // retail 82561668 (deleting dtor) -> 825616D0
    int m_aPad04[3];
    void** m_pEnd;                            // +0x430 + 0x10
    int m_aPad14[3];
    void* m_aSlots[256];                      // +0x450
};

// PROVISIONAL: retail 825606A0 node (registry entry with two names; +0x4 and +0x8 are C strings).
struct sExposeNode
{
    int m_nPad00;
    const char* m_pName;     // +0x04
    const char* m_pPathName; // +0x08
};

class cExposeManager : public cExposeRegistryA, public cExposeRegistryB
{
public:
    void Unknown825606A0(lua_State* L, sExposeNode* pNode, int nDepth); // retail 825606A0 PROVISIONAL name
    cExposeManager();
    virtual ~cExposeManager();                // retail 82560628 (deleting dtor)
    static cExposeManager* Instance();        // retail 825608A8

    void** m_pRegistry3End;                   // +0x850
    int m_aPad854[3];
    void* m_aRegistry3[256];                  // +0x860
};

static cExposeManager* s_pExposeManager;      // retail 82DE4040

cExposeManager::cExposeManager()
{
    m_nField10 = 0;
    cExposeRegistryA::m_pEnd = cExposeRegistryA::m_aSlots;
    cExposeRegistryB::m_pEnd = cExposeRegistryB::m_aSlots;
    m_pRegistry3End = m_aRegistry3;
}

extern void sub_82561AF8(sExposeNode* pNode, int nValue); // retail 82561AF8 (Copy)

// raw view of this Lua build's lua_State (8-byte stack slots; top +0x8, stack_last +0xC) for the inlined stack macros
struct sLuaRaw { char m_aPad[8]; int* m_pTop; int* m_pLast; };

// retail 825606A0. PROVISIONAL name: looks both names of pNode up in the Lua registry (-0x2711); when the second is still
// nil it recurses into the registered node whose name matches pNode->m_pPathName, then copies the node.
void cExposeManager::Unknown825606A0(lua_State* L, sExposeNode* pNode, int nDepth)
{
    sLuaRaw* pL = (sLuaRaw*)L;
    if (pNode->m_pName == 0)
    {
        *pL->m_pTop = 0;
        pL->m_pTop += 2;
    }
    else
        lua_pushlstring(L, pNode->m_pName, strlen(pNode->m_pName));
    lua_gettable(L, -0x2711);
    int* pTop = pL->m_pTop - 2;
    int nTag = pTop ? *pTop : -1;
    pL->m_pTop = pTop;
    if (nTag != 0)
        return;
    if (pNode->m_pPathName == 0)
    {
        *pTop = 0;
        pL->m_pTop += 2;
    }
    else
        lua_pushlstring(L, pNode->m_pPathName, strlen(pNode->m_pPathName));
    lua_gettable(L, -0x2711);
    pTop = pL->m_pTop - 2;
    bool bNotNil = (pTop ? *pTop : -1) != 0;
    if (pL->m_pTop < pL->m_pLast)
    {
        do
        {
            *pL->m_pTop = 0;
            pL->m_pTop += 2;
        } while (pL->m_pTop < pL->m_pLast);
    }
    pL->m_pTop = pL->m_pLast;
    if (!bNotNil)
    {
        sExposeNode* pFound = 0;
        for (void** p = cExposeRegistryA::m_aSlots; p != cExposeRegistryA::m_pEnd; ++p)
        {
            if (strcmp(((sExposeNode*)*p)->m_pName, pNode->m_pPathName) == 0)
            {
                pFound = (sExposeNode*)*p;
                break;
            }
        }
        Unknown825606A0(L, pFound, nDepth + 1);
    }
    sub_82561AF8(pNode, m_nField10);
}

cExposeManager* cExposeManager::Instance()
{
    if (!s_pExposeManager)
        s_pExposeManager = new((eMemType)eMem_Script, __FILE__, 0x76) cExposeManager;
    return s_pExposeManager;
}

// retail 82561608: appends pObj to the second registry (end pointer +0x440) and returns the first argument.
__declspec(noinline) void* ExposeRegisterSecond(void* pRet, void* pObj)
{
    cExposeManager* pMgr = cExposeManager::Instance();
    if (pMgr->cExposeRegistryB::m_pEnd)
        *pMgr->cExposeRegistryB::m_pEnd = pObj;
    pMgr->cExposeRegistryB::m_pEnd = pMgr->cExposeRegistryB::m_pEnd + 1;
    return pRet;
}

// retail 825616D0 / 82561668 / 82560628 (not byte-matched yet): the registry owns and deletes its slots.
cExposeRegistryA::~cExposeRegistryA() {}
cExposeRegistryB::~cExposeRegistryB()
{
    for (void** p = m_aSlots; p != m_pEnd; ++p)
        delete (char*)*p;
    m_pEnd = m_aSlots;
}
cExposeManager::~cExposeManager() {}

// retail 82564DB0. PROVISIONAL class: a registrable expose object; the base ctor appends `this` to the manager's
// third registry (+0x850).
cExposeObject::cExposeObject()
{
    cExposeManager* pMgr = cExposeManager::Instance();
    if (pMgr->m_pRegistry3End)
        *pMgr->m_pRegistry3End = this;
    pMgr->m_pRegistry3End = pMgr->m_pRegistry3End + 1;
}

// retail 82564970. PROVISIONAL: heap object binding an int and a 64-bit payload (vtable 820C9268).
class cExposeBoundCall
{
public:
    cExposeBoundCall(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; }
    virtual void Invoke();
    int m_nTarget;
    unsigned int m_aPayload[2];
};

cExposeBoundCall* ExposeNewBoundCall(int nTarget, __int64 nPayload)
{
    return new((eMemType)eMem_Script, __FILE__, 0x4A) cExposeBoundCall(nTarget, nPayload);
}

// retail 82564D70: calls virtual slot 3 of pCallable with the FIRST argument as the `this` pointer (retail quirk: r3 is
// not reloaded) and hands that argument back.
void* ExposeInvokeSlot3(void* pRet, void** pCallable)
{
    typedef void (*tSlot)(void*);
    ((tSlot*)*pCallable)[3](pRet);
    return pRet;
}

static __forceinline void PushStringInline(lua_State* L, const char* pString)
{
    if (pString == 0)
    {
        lua_pushnil(L);
        return;
    }
    lua_pushlstring(L, pString, strlen(pString));
}

// retail 821855A0. PROVISIONAL name: the narrow-string sibling of ExposePushWString (pushes, returns the default count).
int ExposePushString(lua_State* L, const char* pString)
{
    PushStringInline(L, pString);
    return g_LuaDefaults.nReturnCount;
}

// retail 825609E0. PROVISIONAL name: pushes the wide string pString, narrowed to at most 255 characters.
int ExposePushWString(lua_State* L, const wchar_t* pString)
{
    char aBuffer[256];
    unsigned int i;
    for (i = 0; pString[i] != 0 && i < 255; ++i)
        aBuffer[i] = static_cast<char>(pString[i]);
    aBuffer[i] = 0;
    lua_pushstring(L, aBuffer);
    return g_LuaDefaults.nReturnCount;
}

// retail 82560A80. PROVISIONAL name: as ExposePushWString, for a std::wstring.
int ExposePushWString(lua_State* L, const std::wstring& String)
{
    const wchar_t* pString = String.c_str();
    char aBuffer[256];
    unsigned int i;
    for (i = 0; pString[i] != 0 && i < 255; ++i)
        aBuffer[i] = static_cast<char>(pString[i]);
    aBuffer[i] = 0;
    lua_pushstring(L, aBuffer);
    return g_LuaDefaults.nReturnCount;
}

