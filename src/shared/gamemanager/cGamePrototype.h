// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.h (part; the rest of the header is not
// decompiled yet). PROVISIONAL names throughout: no build names these classes.
// The prototype every game type (cMainGame, cDeathMatch, cTimeTrialGame, ...) is created from: retail size
// 0x140, seven strings after the GOM prototype. Vtable retail 820A002C { deleting destructor 8238B5A8 }.
#ifndef CGAMEPROTOTYPE_H
#define CGAMEPROTOTYPE_H

#include "fundamental/cString.h"
#include "gameobjectmanager/cObjectPrototype.h"

class cGamePrototype : public GOM::cNonGameBasePrototype
{
public:
    cGamePrototype(const RWS::CAttributePacket& attr); // retail 8238B4F0
    virtual ~cGamePrototype();                         // retail 8238B610 (deleting: 8238B5A8)
    // retail 8238B6E0 (vtable 820A002C slot +0x04): the resources, then the "cGameManager" entries 0..12.
    virtual void HandleAttributes(const RWS::CAttributePacket& attr);

    // retail 82387418 (cGameManager.h line 110). The prototype factory of the base game type. Retail
    // defines it inline in the header (its address goes to the class registration, not decompiled yet).
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    Fun_Runtime::cString m_sString0; // +0x70 (contents unknown yet)
    Fun_Runtime::cString m_sString1; // +0x8c (contents unknown yet)
    Fun_Runtime::cString m_sString2; // +0xa8 (contents unknown yet)
    Fun_Runtime::cString m_sString3; // +0xc4 (contents unknown yet)
    Fun_Runtime::cString m_sString4; // +0xe0 (contents unknown yet)
    Fun_Runtime::cString m_sString5; // +0xfc (contents unknown yet)
    Fun_Runtime::cString m_sString6; // +0x118 (contents unknown yet)
    unsigned short m_nSetting0; // +0x134 PROVISIONAL name (contents unknown yet; cGameManager::Virtual_34 copies it)
    unsigned short m_nSetting1; // +0x136 PROVISIONAL name (contents unknown yet; cGameManager::Virtual_34 copies it)
    unsigned short m_nSetting2; // +0x138 PROVISIONAL name (contents unknown yet; cGameManager::Virtual_34 copies it)
    unsigned short m_nSetting3; // +0x13a PROVISIONAL name (contents unknown yet; cGameManager::Virtual_34 copies it)
    unsigned short m_nSetting4; // +0x13c PROVISIONAL name (contents unknown yet; cGameManager::Virtual_34 copies it)
    unsigned short m_nSetting5; // +0x13e PROVISIONAL name (contents unknown yet; cGameManager::Virtual_34 copies it)
};

// One per game type header (cDeathMatch.h, cSpectatorGame.h, ...): adds nothing but its own vtable. Retail's
// linker folded all of them into one (820A07DC { deleting destructor 8238CE50 }), so the per-type factories
// differ only in __FILE__/__LINE__. Modelled as a template; the real declaration is unknown.
template <class T>
class tGamePrototype : public cGamePrototype
{
public:
    tGamePrototype(const RWS::CAttributePacket& attr) : cGamePrototype(attr) {}
    virtual ~tGamePrototype() {}
};

// The factory body each game type header defines (eMem_Prototype, the header's own __FILE__/__LINE__).
#define GAME_PROTOTYPE_FACTORY(T, nLine)                                                                    \
    GOM::cObjectPrototype* T::MakePrototype(const RWS::CAttributePacket& attr)                              \
    {                                                                                                       \
        return new(eMem_Prototype, __FILE__, nLine) tGamePrototype<T>(attr);                   \
    }

#endif // CGAMEPROTOTYPE_H
