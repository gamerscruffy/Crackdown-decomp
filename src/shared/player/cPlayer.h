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
    int Unknown82130958() const;                         // retail 82130958 (PROVISIONAL name)
    static cPlayer* RetNearestPlayer(const float* pPos); // retail 82504188 (PROVISIONAL name)
    void* RetListEntry1Based(float fIndex) const;        // retail 825048B8 (PROVISIONAL name)
    // cPlayer's own vtable (it starts at slot 4 of the table block 820BC3E0, behind the previous class's 4 slots). Names are
    // PROVISIONAL (vtable offsets); non-virtual here like the rest: the base chain is unmodelled.
    unsigned char Virtual_16C() const;   // retail 824F2DE8 (+0x16C): the byte at +0x1370
    unsigned char Virtual_194() const;   // retail 82504AB8 (+0x194)
    bool Virtual_198();                  // retail 82504AE8 (+0x198)
    void Virtual_1DC();                  // retail 824F4AF8 (+0x1DC)
    void Virtual_1E0();                  // retail 824F4B70 (+0x1E0)
    void* Virtual_21C();                 // retail 82504090 (+0x21C)
    void Unknown824F63B0();              // retail 824F63B0 (PROVISIONAL name)
    bool Unknown824F4B80() const;        // retail 824F4B80 (PROVISIONAL name)
    float Unknown82503FD8() const;       // retail 82503FD8 (PROVISIONAL name)
    void Virtual_DC();                   // retail 824F6528 (+0xDC)
    Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 824F65B8 (+0x44)
    Fun_Runtime::RetVal Term();          // retail 824F6768 (+0x18)
    void* Virtual_210();                 // retail 824F2DC8 (+0x210): address of the static block 82C62AFC
    bool Virtual_19C();                  // retail 824F73C0 (+0x19C)
    void Virtual_1A0();                  // retail 824F7490 (+0x1A0)
    void Virtual_1D8();                  // retail 824F4A08 (+0x1D8)
    void Virtual_1E4();                  // retail 824F4C38 (+0x1E4)
    void Virtual_1E8();                  // retail 824F4CF8 (+0x1E8)
    unsigned char IsAIActive() const;                    // retail 82504938
    // S209 (PROVISIONAL names; non-virtual here like the rest)
    void OnDamageReceived(const sDamageReport* pReport); // retail 824F76A0 (override of cCharacterEntityIF's slot)
    void OnStateChange(int nA, int nB, int nC);          // retail 824F4DB8 (override of cAiPlayer's 821552F8)
    void Unknown824F5740(float* pOut);                   // retail 824F5740
    void Unknown824F3E40(char* pVehicle);                // retail 824F3E40
    void Unknown824F4420(char* pObj, float fScale, int nType); // retail 824F4420
    void* Unknown824F2E98();                             // retail 824F2E98
    static bool Unknown824F56B8(const cPlayer* pPlayer); // retail 824F56B8
    char* Unknown824F78A8() const;                       // retail 824F78A8
    float Unknown82503F20() const;                       // retail 82503F20
    void Unknown82503788();                              // retail 82503788
    void Unknown824F4918();                              // retail 824F4918
    void Unknown824F47D0();                              // retail 824F47D0 (PROVISIONAL name)
    void Unknown82503900(const Fun_Runtime::Mtx* pMtx);  // retail 82503900
    void Unknown824F5010();                              // retail 824F5010
    void Unknown824F3F98(char* pAttacker, int nArg, int nKind); // retail 824F3F98
    void Unknown824F6B78();                              // retail 824F6B78
    void Unknown824F59B8();                              // retail 824F59B8
    Fun_Runtime::RetVal Unknown825034C8(bool bFlag);     // retail 825034C8
};

#endif // CPLAYER_H
