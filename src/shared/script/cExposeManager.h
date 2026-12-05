// z:\rtw\depts\prog\libraries\shared\script\Exposure\cExposeManager.h (part: Lua push helpers; names PROVISIONAL)
#ifndef CEXPOSEMANAGER_H
#define CEXPOSEMANAGER_H

struct lua_State;
class cScriptHost;

extern void* g_pLuaUserDataDefault2; // retail 82C636E0 (PROVISIONAL: default of a nil Lua handle argument)

int ExposePushObject(lua_State* L, cScriptHost* pObj);      // retail 82560B30
void ExposePushVector3(lua_State* L, const float* pVector); // retail 82560B90
void ExposePushMatrix(lua_State* L, const float* pMatrix);  // retail 82560CE0

#endif // CEXPOSEMANAGER_H
