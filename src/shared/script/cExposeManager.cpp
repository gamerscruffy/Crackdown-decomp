// z:\rtw\depts\prog\libraries\shared\script\Exposure\cExposeManager.cpp (part: Lua argument readers, manager singleton)
// Function names are PROVISIONAL (made up from behaviour). Callees that are not decompiled yet keep retail names.
#include "fundamental/Memory.h"
#include "script/cExposeManager.h"
#include "script/cScriptHost.h"
extern "C"
{
#include "../../middleware/lua/lua.h"
#include "../../middleware/lua/lauxlib.h"
}

extern const float g_fLuaNumberDefault;  // retail 82C636F0 (value returned when a Lua field is nil)
extern void* g_pLuaUserDataDefault;      // retail 82C636E4 (PROVISIONAL)
extern void* g_pLuaUserDataDefault2;     // retail 82C636E0 (PROVISIONAL)
extern int g_nLuaIntDefault;             // retail 82BAAE84 (PROVISIONAL)

float sub_825613F0(lua_State* L, const char* pKey, size_t nLen, int idx); // retail 825613F0 (not matched yet)

// retail 82561000: reads {x,y,z} from the table at idx into pOut.
float* ExposeGetVector3(float* pOut, int /*a*/, int /*b*/, lua_State* L, int idx)
{
    float x = sub_825613F0(L, "x", 1, idx);
    float y = sub_825613F0(L, "y", 1, idx);
    float z = sub_825613F0(L, "z", 1, idx);
    pOut[0] = x;
    pOut[1] = y;
    pOut[2] = z;
    return pOut;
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

class cExposeManager : public cExposeRegistryA, public cExposeRegistryB
{
public:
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
class cExposeObject
{
public:
    cExposeObject();
    virtual ~cExposeObject();                 // vtable 820C9288 (first slot 821EBD70)
};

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

struct sLuaDefaults { void* pUserData; int nReturnCount; };
extern sLuaDefaults g_LuaDefaults;            // retail 82C636E0 (PROVISIONAL: shared defaults of the Lua glue)
// retail 82560B30. PROVISIONAL name: pushes nil for NULL, otherwise the object's Lua instance table.
int ExposePushObject(lua_State* L, cScriptHost* pObj)
{
    if (pObj != 0)
    {
        pObj->PushInstanceTable(L);
    }
    else
    {
        lua_pushnil(L);
    }
    return g_LuaDefaults.nReturnCount;
}

// retail 82560B90. PROVISIONAL name: pushes pVector as a new table {x, y, z}.
void ExposePushVector3(lua_State* L, const float* pVector)
{
    lua_newtable(L);
    lua_pushliteral(L, "x");
    lua_pushnumber(L, pVector[0]);
    lua_rawset(L, -3);
    lua_pushliteral(L, "y");
    lua_pushnumber(L, pVector[1]);
    lua_rawset(L, -3);
    lua_pushliteral(L, "z");
    lua_pushnumber(L, pVector[2]);
    lua_rawset(L, -3);
}
