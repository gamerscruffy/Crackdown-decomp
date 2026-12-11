// z:\rtw\depts\prog\libraries\shared\vfx\cAmbientVFX.h
#ifndef CAMBIENTVFX_H
#define CAMBIENTVFX_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"

class cNonGameBase;
namespace GOM { class cObjectPrototype; }

class cAmbientVFX
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825D4C60
    // retail 825D4F90. Builds the class descriptor on first use: class ID 6555, size 0x210.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 825D4D20 (no .pdata)
    void SpawnEffect(); // retail 825D5528 PROVISIONAL name: calls SpawnParticleEffect
};

extern Fun_Runtime::cClass* g_pClass_cAmbientVFX; // retail 83194EB4 PROVISIONAL name

#endif // CAMBIENTVFX_H
