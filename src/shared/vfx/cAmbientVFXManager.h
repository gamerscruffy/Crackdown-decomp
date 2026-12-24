// z:\rtw\depts\prog\libraries\shared\vfx\cAmbientVFXManager.h
#ifndef CAMBIENTVFXMANAGER_H
#define CAMBIENTVFXMANAGER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Vector.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "commandprocessor/cConsoleCommand.h"

class cAmbientVFX;

class cAmbientVFXManager : public cNonGameBase
{
public:
    const char* RetName() const; // retail 825D4F70 (non-virtual here: the base chain is unmodelled)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 825D4F80 (override of slot +0x04: returns &82CF6E60)
    cAmbientVFXManager(const RWS::CAttributePacket& attr); // retail 825D5B38

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825D4F08
    // retail 825D5938. Builds the class descriptor on first use: class ID 6556, size 0x168.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 825D4E88 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 825D4E98 (non-virtual here)
    // Script functions (registered by 825D59E0). Owner PROVISIONAL: they sit among this file's code.
    // Five script parameters each (factory line 0xC0); retail never reads the last two.
    static cAmbientVFX* SpawnAmbientVFXAtNamedLocation(const char* pName, const char* pLocation, float fScale, int a4, int a5); // retail 825D6130
    static cAmbientVFX* SpawnAmbientVFX(const char* pName, const Fun_Runtime::Vec3& vPos, float fScale, int a4, int a5);         // retail 825D6290
    static void ReleaseAmbientVFX(cAmbientVFX* pEffect);                                                        // retail 825D6428

    void* m_pUnknownVtbl100;             // +0x100 second base (vtable 820D9D94), unmodelled
    Cmd::cConsoleCommand m_cmdSpawn;     // +0x104 (member names PROVISIONAL)
    Cmd::cConsoleCommand m_cmdRemove;    // +0x124
    Cmd::cConsoleCommand m_cmdUpdate;    // +0x144
};

#endif // CAMBIENTVFXMANAGER_H
