// z:\rtw\depts\prog\libraries\shared\script\Exposure\cExposeManager.h (part: Lua push helpers; names PROVISIONAL)
#ifndef CEXPOSEMANAGER_H
#define CEXPOSEMANAGER_H

struct lua_State;
class cScriptHost;

extern int g_nLuaIntDefault;             // retail 82BAAE84: same table as Fun_Runtime::g_Numbers; some code only matches as a plain extern
extern void* g_pLuaUserDataDefault2; // retail 82C636E0 (PROVISIONAL: default of a nil Lua handle argument)
extern const float g_fLuaNumberDefault;  // retail 82C636F0 (value returned when a Lua field is nil)
extern void* g_pLuaUserDataDefault;      // retail 82C636E4 (PROVISIONAL)
extern float g_fLuaFloatDefault;           // retail 82BAAE94 (PROVISIONAL)
struct sLuaDefaults { void* pUserData; int nReturnCount; };
extern sLuaDefaults g_LuaDefaults;       // retail 82C636E0 (PROVISIONAL: shared defaults of the Lua glue)

int ExposePushObject(lua_State* L, cScriptHost* pObj);      // retail 82560B30
void ExposePushVector3(lua_State* L, const float* pVector); // retail 82560B90
void ExposePushMatrix(lua_State* L, const float* pMatrix);  // retail 82560CE0
class cExposeBoundCall;
cExposeBoundCall* ExposeNewBoundCall(int nTarget, __int64 nPayload); // retail 82564970

#endif // CEXPOSEMANAGER_H
