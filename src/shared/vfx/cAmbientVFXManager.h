// z:\rtw\depts\prog\libraries\shared\vfx\cAmbientVFXManager.h
#ifndef CAMBIENTVFXMANAGER_H
#define CAMBIENTVFXMANAGER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Vector.h"

class cAmbientVFX;

class cAmbientVFXManager
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825D4F08
    // retail 825D5938. Builds the class descriptor on first use: class ID 6556, size 0x168.
    static Fun_Runtime::cClass* StaticCreateClass();
    // Script functions (registered by 825D59E0). Owner PROVISIONAL: they sit among this file's code.
    // Five script parameters each (factory line 0xC0); retail never reads the last two.
    static cAmbientVFX* SpawnAmbientVFXAtNamedLocation(const char* pName, const char* pLocation, float fScale, int a4, int a5); // retail 825D6130
    static cAmbientVFX* SpawnAmbientVFX(const char* pName, const Fun_Runtime::Vec3& vPos, float fScale, int a4, int a5);         // retail 825D6290
    static void ReleaseAmbientVFX(cAmbientVFX* pEffect);                                                        // retail 825D6428
};

#endif // CAMBIENTVFXMANAGER_H
