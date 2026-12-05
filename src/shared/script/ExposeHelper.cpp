// z:\rtw\depts\prog\libraries\shared\script\exposure\exposehelper.cpp (part: Lua argument readers for pointer types)
// The readers take an unused leading argument (a type tag in retail's calls); its type is not known yet.
extern "C"
{
#include "../../middleware/lua/lua.h"
#include "../../middleware/lua/lauxlib.h"
}
#include "script/cExposeManager.h"

class cInfo;                 // PROVISIONAL: owner namespace unknown
class cAIEventSubscription;  // PROVISIONAL: owner namespace unknown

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
