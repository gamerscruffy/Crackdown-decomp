// z:\rtw\depts\prog\libraries\shared\script\exposure\exposehelper.cpp (Lua argument readers and result pushers)
// The readers take an unused leading argument (a type tag in retail's calls); its type is not known yet.
// retail Lua uses float numbers (see tools/tuflags.txt for middleware/lua/)
#define LUA_USER_H "luser_number.h"
#define USE_FLOAT
extern "C"
{
#include "../../middleware/lua/lua.h"
#include "fundamental/cNumbers.h"
#include "../../middleware/lua/lauxlib.h"
#include "../../middleware/lua/lobject.h"
#include "../../middleware/lua/lstate.h"
#include "../../middleware/lua/lvm.h"
#include "../../middleware/lua/ltable.h"
}
#include "script/cScriptManager.h"
#include "script/cExposeManager.h"
#include "script/cScriptHost.h"
#include "script/cExposeObject.h"
#include "ai/targeting/AiTargetingScalars.h"
#include <new>

float ExposeGetTableNumber(lua_State* L, const char* pKey, size_t nLen, int idx); // retail 825613F0, below
float ExposeGetArrayNumber(lua_State* L, lua_Number fIndex, int idx);            // retail 82561480, below
float* ExposeGetTableVector3(float* pOut, lua_State* L, const char* pKey, size_t nLen, int idx); // retail 82561540, below

class cInfo;                 // PROVISIONAL: owner namespace unknown
class cAIEventSubscription;  // PROVISIONAL: owner namespace unknown

// retail 82560B30. PROVISIONAL name: pushes nil for NULL, otherwise the object's Lua instance table.
#pragma optimize("s", on)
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
#pragma optimize("", on)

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

// retail 82560EB8: nil gives 0, a light userdata gives the pointer, anything else raises a Lua argument error.
cInfo* ExposeGetCInfo(int /*nTag*/, lua_State* L, int idx)
{
    int nType = lua_type(L, idx);
    if (nType == LUA_TNIL)
        return 0;
    if (nType != LUA_TLIGHTUSERDATA)
    {
        luaL_argerror(L, idx, "Invalid argument type passed from Lua function - expected a pointer to a cInfo");
        return 0;
    }
    return static_cast<cInfo*>(lua_touserdata(L, idx));
}

// retail 82560F20: as ExposeGetCInfo.
cAIEventSubscription* ExposeGetCAIEventSubscription(int /*nTag*/, lua_State* L, int idx)
{
    int nType = lua_type(L, idx);
    if (nType == LUA_TNIL)
        return 0;
    if (nType != LUA_TLIGHTUSERDATA)
    {
        luaL_argerror(L, idx,
                  "Invalid argument type passed from Lua function - expected a pointer to a cAIEventSubscription");
        return 0;
    }
    return static_cast<cAIEventSubscription*>(lua_touserdata(L, idx));
}

// retail 82560F88: a subscription ID (a pointer-sized handle, type unmodelled) or nil, which reads as the default.
void** ExposeGetSubscriptionID(void** pOut, int /*nTag*/, lua_State* L, int idx)
{
    void* pID;
    int nType = lua_type(L, idx);
    if (nType == LUA_TNIL)
        pID = g_pLuaUserDataDefault2;
    else if (nType != LUA_TLIGHTUSERDATA)
    {
        luaL_argerror(L, idx, "Invalid argument type passed from Lua function - expected a Subscription ID or nil");
        pID = g_pLuaUserDataDefault2;
    }
    else
        pID = lua_touserdata(L, idx);
    *pOut = pID;
    return pOut;
}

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

// retail 825611D0. PROVISIONAL name: reads the integer array {[1], [2], [3]} at idx into pOut; the three words start
// as Fun_Runtime::g_Numbers.m_n0 (the unmodelled type's constructor).
int* ExposeGetIntVector3(int* pOut, int /*a*/, int /*b*/, lua_State* L, int idx)
{
    pOut[0] = pOut[1] = pOut[2] = Fun_Runtime::g_Numbers.m_n0;
    pOut[0] = static_cast<int>(ExposeGetArrayNumber(L, 1.0f, idx));
    pOut[1] = static_cast<int>(ExposeGetArrayNumber(L, 2.0f, idx));
    pOut[2] = static_cast<int>(ExposeGetArrayNumber(L, 3.0f, idx));
    return pOut;
}

// retail 82561268. PROVISIONAL name: reads the targeting scalars table at idx into pOut (default-constructed first).
sAITargetingScalars* ExposeGetAITargetingScalars(sAITargetingScalars* pOut, sAITargetingScalars /*Tag*/, lua_State* L,
                                                 int idx)
{
    new (pOut) sAITargetingScalars;
    pOut->nEnemyDistanceScalar = ExposeGetTableNumber(L, "nEnemyDistanceScalar", 20, idx);
    pOut->nTeamDamageScalar = ExposeGetTableNumber(L, "nTeamDamageScalar", 17, idx);
    pOut->nEnemyVisibleScalar = ExposeGetTableNumber(L, "nEnemyVisibleScalar", 19, idx);
    pOut->nEnemyPoints = ExposeGetTableNumber(L, "nEnemyPoints", 12, idx);
    pOut->afStatusScalar[1] = ExposeGetTableNumber(L, "nFriendlyFireStatusScalar", 25, idx);
    pOut->afStatusScalar[2] = ExposeGetTableNumber(L, "nSuspiciousStatusScalar", 23, idx);
    pOut->afStatusScalar[3] = ExposeGetTableNumber(L, "nAlertStatusScalar", 18, idx);
    pOut->afStatusScalar[4] = ExposeGetTableNumber(L, "nActiveStatusScalar", 19, idx);
    pOut->afStatusScalar[5] = ExposeGetTableNumber(L, "nLostStatusScalar", 17, idx);
    pOut->afStatusScalar[6] = ExposeGetTableNumber(L, "nDeadStatusScalar", 17, idx);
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

// retail 82561480. PROVISIONAL name: reads element fIndex of the table at idx; nil reads as g_fLuaNumberDefault.
float ExposeGetArrayNumber(lua_State* L, lua_Number fIndex, int idx)
{
    lua_pushnumber(L, fIndex);
    lua_gettable(L, idx);
    float fValue = lua_isnil(L, -1) ? g_fLuaNumberDefault : lua_tonumber(L, -1);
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

// retail 82564F98 (38 callers: the enum exposers). PROVISIONAL name: sets field pKey of the table on top of the stack
// to fValue. The owner (the enum object whose Expose runs) is unused.
void ExposeSetTableNumber(const cExposeObject* /*pOwner*/, lua_State* L, const char* pKey, size_t nLen, float fValue)
{
    lua_pushlstring(L, pKey, nLen);
    setnvalue(L->top, fValue);
    L->top++;
    TObject* pTable = L->top - 3;
    TObject* pVal = L->top - 1;
    luaV_settable(L, pTable, L->top - 2, pVal);
    L->top -= 2;
}

// retail 82564E10 (PROVISIONAL name). Pushes the global "CreateReadOnly" (raw luaH_get on the globals), builds the enum's table with the
// virtual Expose (slot 2), calls it (1 arg, 1 result; run on the script manager's own lua state, which is L), then stores the result
// as a global under the virtual RetName (slot 1; nil when null).
void cExposeObject::CreateReadOnly(lua_State* L)
{
    lua_pushlstring(L, "CreateReadOnly", 14);
    const TObject* pFn = luaH_get(hvalue(gt(L)), L->top - 1);
    setobj(L->top - 1, pFn);
    lua_newtable(L);
    Expose(L);
    lua_pcall(cScriptManager::ms_pInstance->RetLuaState(), 1, 1, 0);
    const char* pName = RetName();
    if (pName == 0)
    {
        setnilvalue(L->top);
        L->top++;
    }
    else
    {
        lua_pushlstring(L, pName, strlen(pName));
    }
    lua_insert(L, -2);
    luaV_settable(L, gt(L), L->top - 2, L->top - 1);
    L->top -= 2;
}
