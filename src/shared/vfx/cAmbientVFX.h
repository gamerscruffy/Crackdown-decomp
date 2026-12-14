// z:\rtw\depts\prog\libraries\shared\vfx\cAmbientVFX.h
#ifndef CAMBIENTVFX_H
#define CAMBIENTVFX_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cGameBase.h"

class cNonGameBase;
namespace GOM { class cObjectPrototype; }

// PROVISIONAL name for retail 8224DE40 (AudioInterface.cpp, uses "Silence"): reads three sound ids from an attribute payload.
void ParseSoundIdTriple(const void* pData, int* pFirst, int* pSecond, int* pThird);

// PROVISIONAL name: the prototype built by retail 825D4C60 (size 0xF0); its base is cGameBasePrototype (members end at 0xC8, sizeof 0xD0).
class cAmbientVFXPrototype : public cGameBasePrototype
{
public:
    int m_nEffectId;     // +0xD0 PROVISIONAL name: particle effect id (attribute 0), -1 from MakeNew
    bool m_bUnknownD4;   // +0xD4 attribute 1 (non-zero test)
    unsigned char m_UnknownD5[3]; // +0xD5
    float m_fUnknownD8;  // +0xD8 attribute 2
    int m_nSoundDC;      // +0xDC PROVISIONAL name: attribute 3 via ParseSoundIdTriple (-7 from MakeNew)
    int m_nSoundE0;      // +0xE0 (-6 from MakeNew)
    int m_nSoundE4;      // +0xE4 (-6 from MakeNew)
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 825D56D0
};

class cAmbientVFX
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825D4C60
    // retail 825D4F90. Builds the class descriptor on first use: class ID 6555, size 0x210.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 825D4D20 (no .pdata)
    void SpawnEffect(); // retail 825D5528 PROVISIONAL name: calls SpawnParticleEffect
public:
    bool EnterRenderableState(); // retail 825D5328
public:
    Fun_Runtime::RetVal Term(); // retail 825D52B8
public:
    Fun_Runtime::RetVal Init(struct cObjectPrototypeUnknown* pPrototype); // retail 825D5238
};

extern Fun_Runtime::cClass* g_pClass_cAmbientVFX; // retail 83194EB4 PROVISIONAL name

#endif // CAMBIENTVFX_H
