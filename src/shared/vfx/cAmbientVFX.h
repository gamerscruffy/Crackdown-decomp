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
    // retail 825D5830 (vtable 820D9DC0 slot beside HandleAttributes), PROVISIONAL name: returns the shared 'none' result 8319328C.
    Fun_Runtime::RetVal Unknown825D5830() const;
};

// PROVISIONAL names: the 800 0x88-byte voice records at 82D57968 and the flag 82DE239E that allows marking one.
struct sAmbientSoundHandle { unsigned char m_Unknown00[0x7C]; int m_nUnknown7C; }; // non-zero while playing
struct sAmbientVoice82D57968
{
    unsigned char m_bUsed;
    unsigned char m_bUnknown01;
    unsigned char m_nType;                  // +0x02
    void* m_pOwner;                         // +0x04
    unsigned char m_Unknown08[0x68 - 0x08];
    sAmbientSoundHandle* m_apSounds[8];     // +0x68
};
extern sAmbientVoice82D57968 g_aVoices82D57968[800];
extern unsigned char g_c82DE239E;
extern unsigned int g_nVoiceCount82DE2484;
int PlayAmbientSound(int nUnknown5, void* pOwner); // retail 82257AD0, PROVISIONAL name; claims a voice, or returns a negative error

class cAmbientVFX
{
public:
    const char* RetName() const; // retail 825D4D10 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825D4C60
    // retail 825D4F90. Builds the class descriptor on first use: class ID 6555, size 0x210.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 825D4BE0 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 825D4BF0 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 825D4D20 (no .pdata)
    void InitFromPrototype(const cGameBasePrototype* pPrototype); // retail 825D5320 PROVISIONAL name: forwards to cGameBase::InitFromPrototype
    void Construct(); // retail 825D5038 PROVISIONAL name: constructor body
    void UpdateEffect(); // retail 825D53C8 PROVISIONAL name
    void SpawnEffect(); // retail 825D5528 PROVISIONAL name: calls SpawnParticleEffect
    void ReleaseEffect(); // retail 825D55F8 PROVISIONAL name: hands the particle effect (+0x200) to the orphan list and frees the sound slot (+0x184)
public:
    bool EnterRenderableState(); // retail 825D5328
public:
    Fun_Runtime::RetVal Term(); // retail 825D52B8
public:
    Fun_Runtime::RetVal Init(struct cObjectPrototypeUnknown* pPrototype); // retail 825D5238
};

extern Fun_Runtime::cClass* g_pClass_cAmbientVFX; // retail 83194EB4 PROVISIONAL name

#endif // CAMBIENTVFX_H
