#pragma once
#include "rws/classfactory.h"
#include "fundamental/cClass.h"

class cNonGameBase;
namespace GOM { class cObjectPrototype; }

class cAITrigger
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247C9F8
    // retail 8247CB50. Builds the class descriptor on first use: class ID 9909, size 0x1E0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247CA90 (no .pdata)
    // retail 8247CDC0. Script method: spawns a trigger at a named location.
    static cNonGameBase* SpawnAITrigger(const char* pName, const char* pLocationName);
};
