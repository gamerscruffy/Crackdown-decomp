// z:\rtw\depts\prog\libraries\shared\script\Exposure\cExposeManager.cpp (part: Lua argument readers, manager singleton)
// Function names are PROVISIONAL (made up from behaviour). Callees that are not decompiled yet keep retail names.
#include "fundamental/Memory.h"
#include "script/cExposeManager.h"
#include "script/cScriptHost.h"
#include <string>
extern "C"
{
#include "../../middleware/lua/lua.h"
#include "../../middleware/lua/lauxlib.h"
}

extern const float g_fLuaNumberDefault;  // retail 82C636F0 (value returned when a Lua field is nil)
extern void* g_pLuaUserDataDefault;      // retail 82C636E4 (PROVISIONAL)
extern int g_nLuaIntDefault;             // retail 82BAAE84 (PROVISIONAL)

float ExposeGetTableNumber(lua_State* L, const char* pKey, size_t nLen, int idx); // retail 825613F0, below
float ExposeGetArrayNumber(lua_State* L, lua_Number fIndex, int idx);            // retail 82561480, below

// retail 82561000: reads {x,y,z} from the table at idx into pOut.
float* ExposeGetVector3(float* pOut, int /*a*/, int /*b*/, lua_State* L, int idx)
{
    float x = ExposeGetTableNumber(L, "x", 1, idx);
    float y = ExposeGetTableNumber(L, "y", 1, idx);
    float z = ExposeGetTableNumber(L, "z", 1, idx);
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
    return ExposePushWString(L, String.c_str());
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

// retail 82560CE0. PROVISIONAL name: pushes the 4x4 matrix pMatrix as a new table {vRight, vUp, vAt, vPos} of {x,y,z}
// tables. Retail passes each row as a by-value copy of the (unmodelled) vector type.
void ExposePushMatrix(lua_State* L, const float* pMatrix)
{
    lua_newtable(L);
    lua_pushliteral(L, "vRight");
    ExposePushVector3(L, &pMatrix[0]);
    lua_rawset(L, -3);
    lua_pushliteral(L, "vUp");
    ExposePushVector3(L, &pMatrix[4]);
    lua_rawset(L, -3);
    lua_pushliteral(L, "vAt");
    ExposePushVector3(L, &pMatrix[8]);
    lua_rawset(L, -3);
    lua_pushliteral(L, "vPos");
    ExposePushVector3(L, &pMatrix[12]);
    lua_rawset(L, -3);
}

// retail 825611D0. PROVISIONAL name: reads the integer array {[1], [2], [3]} at idx into pOut; the three words start
// as g_nLuaIntDefault (the unmodelled type's constructor).
int* ExposeGetIntVector3(int* pOut, int /*a*/, int /*b*/, lua_State* L, int idx)
{
    pOut[0] = pOut[1] = pOut[2] = g_nLuaIntDefault;
    pOut[0] = static_cast<int>(ExposeGetArrayNumber(L, 1.0f, idx));
    pOut[1] = static_cast<int>(ExposeGetArrayNumber(L, 2.0f, idx));
    pOut[2] = static_cast<int>(ExposeGetArrayNumber(L, 3.0f, idx));
    return pOut;
}

// retail 825613F0. PROVISIONAL name: reads the number field pKey of the table at idx; non-numbers read as 0.
float ExposeGetTableNumber(lua_State* L, const char* pKey, size_t nLen, int idx)
{
    lua_pushlstring(L, pKey, nLen);
    lua_gettable(L, idx);
    float fValue = lua_tonumber(L, -1);
    lua_pop(L, 1);
    return fValue;
}

// retail 82561540. PROVISIONAL name: reads the {x,y,z} table in field pKey of the table at idx into pOut. Retail reads
// z first: the three reads were the arguments of a vector constructor, evaluated right to left.
float* ExposeGetTableVector3(float* pOut, lua_State* L, const char* pKey, size_t nLen, int idx)
{
    lua_pushlstring(L, pKey, nLen);
    lua_gettable(L, idx);
    int nTable = lua_gettop(L);
    float z = ExposeGetTableNumber(L, "z", 1, nTable);
    float y = ExposeGetTableNumber(L, "y", 1, nTable);
    float x = ExposeGetTableNumber(L, "x", 1, nTable);
    pOut[0] = x;
    pOut[1] = y;
    pOut[2] = z;
    lua_pop(L, 1);
    return pOut;
}

// retail 82561090. PROVISIONAL name: reads the table at idx as a 4x4 matrix (rows vRight, vUp, vAt, vPos), starting
// from identity; the fourth column is left untouched.
float* ExposeGetMatrix(float* pOut, int /*nTag*/, lua_State* L, int idx)
{
    pOut[0] = 1.0f; pOut[1] = 0.0f; pOut[2] = 0.0f;
    pOut[4] = 0.0f; pOut[5] = 1.0f; pOut[6] = 0.0f;
    pOut[8] = 0.0f; pOut[9] = 0.0f; pOut[10] = 1.0f;
    pOut[12] = 0.0f; pOut[13] = 0.0f; pOut[14] = 0.0f;
    float aRow[3];
    const float* pRow = ExposeGetTableVector3(aRow, L, "vRight", 6, idx);
    pOut[0] = pRow[0]; pOut[1] = pRow[1]; pOut[2] = pRow[2];
    pRow = ExposeGetTableVector3(aRow, L, "vUp", 3, idx);
    pOut[4] = pRow[0]; pOut[5] = pRow[1]; pOut[6] = pRow[2];
    pRow = ExposeGetTableVector3(aRow, L, "vAt", 3, idx);
    pOut[8] = pRow[0]; pOut[9] = pRow[1]; pOut[10] = pRow[2];
    pRow = ExposeGetTableVector3(aRow, L, "vPos", 4, idx);
    pOut[12] = pRow[0]; pOut[13] = pRow[1]; pOut[14] = pRow[2];
    return pOut;
}

// retail 82561480. PROVISIONAL name: reads element fIndex of the table at idx; nil reads as g_fLuaNumberDefault.
float ExposeGetArrayNumber(lua_State* L, lua_Number fIndex, int idx)
{
    lua_pushnumber(L, fIndex);
    lua_gettable(L, idx);
    float fValue = lua_isnil(L, -1) ? g_fLuaNumberDefault : lua_tonumber(L, -1);
    lua_pop(L, 1);
    return fValue;
}
