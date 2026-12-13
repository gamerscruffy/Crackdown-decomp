// z:\rtw\depts\prog\libraries\shared\gamemanager\cDeathMatch.h (part; the game type itself is not decompiled yet)
#ifndef CDEATHMATCH_H
#define CDEATHMATCH_H

#include <new>
#include "fundamental/cClass.h"
#include "cGameManager.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cDeathMatch : public cGameManager
{
public:
    virtual ~cDeathMatch(); // retail 8238BCD0 (deleting)
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cDeathMatch(const RWS::CAttributePacket& attr) : cGameManager(attr) {}
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    // retail 8238BC28. Builds the class descriptor on first use: class ID 259, size 0x2C0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 823876D0 (no .pdata)
    // retail 82387640. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cDeathMatch.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cDeathMatch, 34)

#endif // CDEATHMATCH_H
