// z:\rtw\depts\prog\libraries\shared\player\cPlayer.h (part)
#ifndef CPLAYER_H
#define CPLAYER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Memory.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "ai/cCharacterEntityIF.h"

class cScriptTypeRegistration;
class cPlayer
{
public:
    // The prototype MakeNew builds (0x90 bytes: no members of its own). Vtable 820BC648: HandleAttributes 82504AA0
    // (tail-calls the base), Init 82504AA8; secondary table 820BF55C (the streaming client's).
    class cPlayerPrototype : public cCharacterEntityIF::cCharacterEntityIFPrototype
    {
    public:
        cPlayerPrototype(const RWS::CAttributePacket& attr) : cCharacterEntityIF::cCharacterEntityIFPrototype(attr) {}
        virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82504AA0
        // retail 82504AA8: returns the word at 830A18A4.
        virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);
    };

    // retail 824F2D18 (defined in the header: the allocation names cPlayer.h, line 112)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new(eMem_Prototype, __FILE__, 112) cPlayerPrototype(attr);
    }
    // retail 824F2EB8. Builds the class descriptor on first use: class ID 4, size 0x1730.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 824F2C98 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 824F2CA8 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 824F2EA8 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAD3C0 PROVISIONAL name. Declared only.
    const char* RetName() const; // retail 824F2D98 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 824F2DA8 (no .pdata)
public:
    void PostTickUpdate(float fTime); // retail 825032F8
public:
    void PreTickUpdate(float fTime); // retail 82500DA8
    // Script-exposed accessors (ExposeMethods_824F2F60); raw offsets, members unmodelled.
    void* RetCameraPtr() const;                          // retail 82504180
    void SetAIActive(unsigned char bActive);             // retail 82504348
    void SetAITargeting(unsigned char bTargeting);       // retail 82504358 (script name)
    unsigned char IsAITargeting() const;                 // retail 825043D8
    void SetAutomaticAIBreakout(unsigned char b, int nFlags); // retail 825044D8
    unsigned char IsAutomaticAIBreakout() const;         // retail 825044E8
    int RetAutomaticAIBreakoutFlags() const;             // retail 825044F0
    static cPlayer* RetFirstPlayer();                    // retail 825042B0 (script)
    static cPlayer* RetPlayerByIndex(unsigned int nIndex); // retail 825042D8 (script)
    static int RetPlayerCount();                         // retail 82504328 (script)
    static cPlayer* RetLocalPlayer();                    // retail 82130978 (script)
    static cPlayer* RetRemotePlayer();                   // retail 82130988 (script)
    static cPlayer* RetSecondPlayer();                   // retail 82130998 (script)
    void* RetListEntry1Based(float fIndex) const;        // retail 825048B8 (PROVISIONAL name)
    unsigned char IsAIActive() const;                    // retail 82504938
};

#endif // CPLAYER_H
