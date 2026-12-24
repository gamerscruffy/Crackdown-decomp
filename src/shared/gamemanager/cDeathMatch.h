// z:\rtw\depts\prog\libraries\shared\gamemanager\cDeathMatch.h (part; the game type itself is not decompiled yet)
#ifndef CDEATHMATCH_H
#define CDEATHMATCH_H

#include <new>
#include "fundamental/cClass.h"
#include "cGameManager.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

// PROVISIONAL name. The 0x4C-byte timer 8238BD80 allocates (vtable 820A0058, own virtual overrides not modelled).
class cDeathMatchTimer : public cGameTimer
{
public:
    cDeathMatchTimer() : m_nUnknown24(0), m_nUnknown48(0) {}
    virtual void Virtual_04(); // +0x04 retail 8238BF88
    int m_nUnknown24;                                 // +0x24 default 10 (or settings +0x0C)
    short m_nUnknown28;                               // +0x28 set to 0x20 by InitGameTimer
    short m_nUnknown2A;                               // +0x2A
    unsigned char m_Unknown2C[0x48 - 0x2C];           // +0x2C
    int m_nUnknown48;                                 // +0x48
};

class cDeathMatch : public cGameManager
{
public:
    virtual ~cDeathMatch(); // retail 8238BCD0 (deleting)
    virtual void InitGameTimer(); // +0x108 retail 8238BD80
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cDeathMatch(const RWS::CAttributePacket& attr) : cGameManager(attr) {}
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // retail 8238BD78
    // retail 8238BC28. Builds the class descriptor on first use: class ID 259, size 0x2C0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 823876D0 (no .pdata)
    // retail 82387640. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cDeathMatch.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cDeathMatch, 34)

#endif // CDEATHMATCH_H
