#pragma once
#include "rws/classfactory.h"
#include "fundamental/cClass.h"

class cNonGameBase;
namespace GOM { class cObjectPrototype; }

class cScriptTypeRegistration;
class cAITrigger
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247C9F8
    // retail 8247CB50. Builds the class descriptor on first use: class ID 9909, size 0x1E0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8247C978 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8247C988 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 8247CB40 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C6268C PROVISIONAL name. Declared only.
    const char* RetName() const; // retail 8247CA80 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247CA90 (no .pdata)
    // retail 8247CDC0. Script method: spawns a trigger at a named location.
    static cNonGameBase* SpawnAITrigger(const char* pName, const char* pLocationName);
};
