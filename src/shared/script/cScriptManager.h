// z:\rtw\depts\prog\libraries\shared\script\cScriptManager.h
// Owner of the game's Lua state (class ID 1547, size 0x4B8). CD2: cScriptManager : cNonGameBase, GDb::cDebugPageHandler
// with a static ms_pInstance; neither base is modelled here yet, so the members below are raw-offset stopgaps.
#ifndef CSCRIPTMANAGER_H
#define CSCRIPTMANAGER_H

#include "fundamental/cClass.h"
#include <stddef.h>

struct lua_State;
namespace RWS
{
class CAttributePacket;
class CAttributeHandler;
}

class cScriptManager
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8255CB18
    // retail 8255E1B0. Builds the class descriptor on first use: class ID 1547, size 0x4B8.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8255CA98 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8255CAA8 (non-virtual here)
    const void* RetScriptTypeRegistration() const; // retail 8255CB90 (non-virtual here: returns &82C63768)
    const char* RetName() const; // retail 8255CB80 (non-virtual here)

    // retail 8255F0F0 PROVISIONAL name: lua_pcall on the manager's state, no error handler; returns the status.
    int CallFunction(int nArgs, int nResults);
    // retail 8255F148 PROVISIONAL name: calls the Lua global require(pName) for nResults results; true on success.
    bool Require(const char* pName, size_t nLength, int nResults);
    // retail 82562440 PROVISIONAL name: require()s pFileName without its extension if it ends in ".lua".
    void RequireLuaFile(const char* pFileName);
    // retail 825620C0 PROVISIONAL name: walks D:\Scripts\<pDirectory> depth first (a 64-entry directory stack) and
    // RequireLuaFile()s every file found.
    void RequireLuaDirectory(const char* pDirectory);

    static cScriptManager* GetScriptManager(); // retail 82140D58 (script "GetScriptManager")
    static unsigned char RetMissionsEnabled(); // retail 8255FF20 (script "RetMissionsEnabled")

    lua_State* RetLuaState() const
    {
        return *reinterpret_cast<lua_State* const*>(reinterpret_cast<const unsigned char*>(this) + 0x4AC); // TODO typed member
    }

    static cScriptManager* ms_pInstance; // retail 82DE403C (CD2 name; cleared by the destructor 8255EA08)
};

#endif // CSCRIPTMANAGER_H
