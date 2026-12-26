// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.h (part; cGamePrototype.h holds the prototype half of
// the same retail header). cGameManager: the GOM object every game type (cMainGame, cDeathMatch, ...) derives from.
// Retail size 0x2C0 (its class descriptor, built by 82388120). Bases from the constructor 82388310: cNonGameBase
// at +0x00 and GDb::cDebugPageHandler at +0x100. Vtables: 8209FE58 (primary), 8209FFD0 (CEventHandler), 8209FFE8,
// 820A0000 (cRegisteredClass), 820A0008 (cNetRoleObject) and 820A0020 (cDebugPageHandler).
// Burn's and RuffKing's GMan::cGameManager are a different, 0x10-byte class; only the timer statics and the
// message names carry over. Members are PROVISIONAL names unless noted.
#ifndef CGAMEMANAGER_H
#define CGAMEMANAGER_H

#include "gameobjectmanager/cNonGameBase.h"
#include "graphicaldebug/cDebugPageHandler.h"
#include "fundamental/cClass.h"
#include "fundamental/cString.h"
#include "fundamental/result.h"
#include "rws/message.h"
#include "cGamePrototype.h"

namespace GOM
{
class cObjectPrototype;
}
class cPlayerStart;

// Messages cGameManager.cpp defines at global scope (RuffKing's cGameManager.cpp does the same for BeginPlay,
// EndPlay, RestartPlayer and LocalPlayerCreated). Retail registers all 13 in 823881C8 under these names.
extern RWS::CEventId iMsgBeginPlay;          // retail 8307100C
extern RWS::CEventId iMsgEndPlay;            // retail 83071014
extern RWS::CEventId iMsgScoreKill;          // retail 8307101C, format "Int32 *"
extern RWS::CEventId iMsgStartMatch;         // retail 83071024
extern RWS::CEventId iMsgEndMatch;           // retail 8307102C, format "Int32 *"
extern RWS::CEventId iMsgRestartPlayer;      // retail 83071034, format "Mtx *"
extern RWS::CEventId iMsgRequestRestart;     // retail 8307103C, format "Int32 *"
extern RWS::CEventId iMsgScoreDistrict;      // retail 83071044, format "Int32 *"
extern RWS::CEventId iMsgScoreMarker;        // retail 8307104C, format "Int32 *"
extern RWS::CEventId iMsgScoreDamage;        // retail 83071054, format "Int32 *"
extern RWS::CEventId iMsgNetworkPaused;      // retail 8307105C
extern RWS::CEventId iMsgNetworkHostQuit;    // retail 83071064
extern RWS::CEventId iMsgLocalPlayerCreated; // retail 8307106C
extern RWS::CEventId iMsgPlayerDied;         // retail 830710CC, format "Int32 *"

// PROVISIONAL name. The 0x24-byte object cGameManager allocates in 823892E0 (with cGameManager.cpp's __FILE__)
// and keeps at +0x274. Vtable 8209FDF4 { deleting destructor 8238DE38, 8238BAF8, 8238B9F0, 82A2E8F0 };
// cExplosionEffectManager's update reads +0x20 as a timer. Members not modelled yet.
class cGameTimer
{
public:
    cGameTimer() : m_nUnknown04(0), m_nState(0), m_nUnknown14(0), m_nUnknown18(0), m_nUnknown1C(0), m_nUnknown20(0) { m_nUnknown0C = 0; }
    virtual ~cGameTimer() {}
    virtual void Virtual_04(); // +0x04 PROVISIONAL name
    virtual void Virtual_08(); // +0x08 PROVISIONAL name
    virtual void Virtual_0C(); // +0x0C PROVISIONAL name

    // PROVISIONAL helper names: unaligned 4-byte copies to/from the buffer whose address is in +0x08.
    __forceinline void Read(void* pValue)
    {
        memcpy(pValue, (const unsigned char*)m_nUnknown08, 4);
        m_nUnknown08 += 4;
        m_nUnknown04 += 4;
    }
    __forceinline void Write(const void* pValue)
    {
        memcpy((unsigned char*)m_nUnknown08, pValue, 4);
        m_nUnknown08 += 4;
        m_nUnknown04 += 4;
    }

    int m_nUnknown04; // +0x04 bytes read or written
    int m_nUnknown08; // +0x08 cGameManager's Virtual_140/Virtual_148 store their argument here before calling Virtual_08/Virtual_04
    int m_nUnknown0C; // +0x0C
    int m_nState;     // +0x10 cGameManager's Virtual_124 sets 2 when the match ends
    int m_nUnknown14; // +0x14 InitGameTimer fills +0x14..+0x1C from three settings values
    int m_nUnknown18; // +0x18
    int m_nUnknown1C; // +0x1C
    int m_nUnknown20; // +0x20 cleared by Virtual_124 (cExplosionEffectManager's update reads it as a timer)
};

// PROVISIONAL address name: what cUnknown82DE27E4 +0x418/+0x41C point to.
struct cUnknownPlayerRef
{
    unsigned char m_Unknown000[0x140];
    bool m_bUnknown140;  // +0x140
    unsigned char m_Unknown141[0x1DC - 0x141];
    void* m_pUnknown1DC; // +0x1DC
};

// PROVISIONAL address name: the flags Virtual_134 consumes in the object at retail 82DE3EA8.
struct cUnknown82DE3EA8
{
    unsigned char m_Unknown00[0x93];
    bool m_bUnknown93; // +0x93
    bool m_bUnknown94; // +0x94
};

// PROVISIONAL address name: the object at retail 82DE27E4; InitGameTimer reads three values through +0x408.
struct cUnknown82DE27E4
{
    unsigned char m_Unknown000[0x408];
    const int* m_pUnknown408; // +0x408
    unsigned char m_Unknown40C[0x416 - 0x40C];
    unsigned char m_nUnknown416; // +0x416 (PROVISIONAL name)
    unsigned char m_nUnknown417; // +0x417 (PROVISIONAL name)
    int m_nUnknown418; // +0x418 a cUnknownPlayerRef address (retail tests it signed)
    int m_nUnknown41C; // +0x41C likewise
    unsigned char m_Unknown420[0x4D8 - 0x420];
    int m_nUnknown4D8; // +0x4D8 likewise
};
extern cUnknown82DE27E4* g_pUnknown82DE27E4; // retail 82DE27E4

// PROVISIONAL: the first slots of the CEventHandler subobject (+0x18) as cNonGameBase's table 820A15C4 fills them.
// Slot +0x08 is 823997C8, which returns a bool; RWS::CEventHandler models it as a void Virtual_08.
class cEventHandlerSlotView
{
public:
    virtual ~cEventHandlerSlotView();
    virtual unsigned int RetUniqueID(); // +0x04
    virtual bool Virtual_08();          // +0x08
};

class cGameManager : public cNonGameBase, public GDb::cDebugPageHandler
{
public:
    const char* RetName() const; // retail 82387480 (non-virtual here: the base chain is unmodelled)
    cGameManager(const RWS::CAttributePacket& attr); // retail 82388310
    virtual ~cGameManager();                         // retail 823885C8 (deleting 82388560)

    // retail 82388120 (13 callers, the static initialisers that register cGameManager's inheritance).
    // PROVISIONAL name. Builds the class descriptor on first use: class ID 9, size 0x2C0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82387398 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 823873A8 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387490 (no .pdata)

    virtual Fun_Runtime::RetVal Term();                                  // +0x18, retail 82388C38
    virtual void Virtual_34(GOM::cObjectPrototype* pPrototype);          // +0x34, retail 82388CB0
    virtual Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // +0x44, retail 82388B80
    virtual void HandleEvents(RWS::CMsg& msg);                           // CEventHandler slot +0x14 (secondary vtable), retail 82388D90
    virtual Fun_Runtime::RetVal Virtual_D8(int nUniqueID);               // +0xD8, retail 823891B8

    // New virtuals, from +0x104 (cNonGameBase's last slot is +0x100). PROVISIONAL names throughout.
    virtual void TermGameTimer();  // +0x104 retail 82389290: deletes m_pGameTimer (Term and the destructor call it)
    virtual void InitGameTimer();  // +0x108 retail 823892E0: allocates m_pGameTimer (Init(proto) calls it)
    virtual void Virtual_10C();    // +0x10C retail 82389620
    virtual Fun_Runtime::RetVal Virtual_110(char* pPlayer, bool bFlag); // +0x110 retail 823893E8
    virtual Fun_Runtime::RetVal Virtual_114(char* pPlayer); // +0x114 retail 8238AE28
    void GiveStartingWeapons(char* pPlayer); // retail 8238B368 PROVISIONAL name: gives the three configured weapons (m_sString2/1/3)
    virtual void Virtual_118();    // +0x118 retail 8238B028
    virtual void Virtual_11C(int nUnknown1, int nUnknown2); // +0x11C retail 8238C2E0 (cDemoGame's: both arguments are compared with 82387280's result)
    virtual void Virtual_120();    // +0x120
    // +0x124 retail 8238D428. Defined in this header: retail emits it in cSphereGame.cpp's address range.
    // Stops the game timer and announces the end of the match.
    virtual void Virtual_124(int /*nUnused*/) // Virtual_134 passes 0
    {
        m_pGameTimer->m_nState = 2;
        m_pGameTimer->m_nUnknown20 = 0;
        RWS::CMsg msg(iMsgEndMatch, 0);
        RWS::SendMsg(msg);
    }
    virtual void Virtual_128();    // +0x128 retail 8238C3D0
    virtual void Virtual_12C(void* pArg);    // +0x12C retail 8238B020
    virtual void Virtual_130();    // +0x130 retail 8238BEB8 (Term calls it)
    virtual void Virtual_134();    // +0x134 retail 8238B220
    virtual void Virtual_138(cNonGameBase* pObject); // +0x138 (the base's is the no-op 82299000; cStarGame/cSphereGame share the override 8238CD98)
    virtual void Virtual_13C();    // +0x13C
    virtual void Virtual_140(int nValue); // +0x140 retail 82389238 (no .pdata row)
    virtual void Virtual_144();           // +0x144 retail 82389258 (no .pdata row)
    virtual void Virtual_148(int nValue); // +0x148 retail 82389270 (no .pdata row)
    virtual void Virtual_14C();    // +0x14C (cGameBase's Init calls it with the new object)
    virtual void Virtual_150(void* pUnknown);    // +0x150
    virtual cNonGameBase* Virtual_154(int nUnused, cUnknownPlayerRef* pPlayer); // +0x154 retail 8238A7F8: spawns a BasePlayer
    virtual cNonGameBase* Virtual_158(int nUnused, cUnknownPlayerRef* pPlayer);    // +0x158 retail 823874B0
    virtual void Virtual_15C();    // +0x15C
    // +0x160 retail 8238A8B0 (no .pdata row). PROVISIONAL name: each cPlayerStart passes itself on BeginPlay.
    virtual void AddPlayerStart(cPlayerStart* pPlayerStart);
    virtual bool Virtual_164(char* pCharacter);    // +0x164 retail 8238AC10
    virtual void* Virtual_168(unsigned char nUnknown1, unsigned char nUnknown2); // +0x168 retail 8238A8D0
    virtual void* Virtual_16C(char* pPlayer); // +0x16C retail 8238FE58 (tail-calls Virtual_168 with the player's +0x144 byte and +0x1710)
    virtual int Virtual_170();     // +0x170 retail 8213FFA8 (-1: no teams; else the local team, see cPlayerStart)
    virtual Fun_Runtime::cStringc Virtual_174(DWORD nCharacterId); // +0x174 retail 823899C0

    // Burn's/RuffKing's GMan::cGameManager names and order; retail 8307107C / 83071080 / 83071084.
    static unsigned int ms_nGameTicks;
    static unsigned int ms_nGameTimer;
    static float ms_fGameTimerSecs;

    static cGameManager* ms_pInstance; // retail 82DE2674 PROVISIONAL name: set by the constructor, cleared by the destructor

    // Copied from the prototype's strings by Virtual_34; the constructor's default for the first is "Jose Guerra".
    Fun_Runtime::cString m_sString0; // +0x104
    Fun_Runtime::cString m_sString1; // +0x120
    Fun_Runtime::cString m_sString2; // +0x13C
    Fun_Runtime::cString m_sString3; // +0x158
    Fun_Runtime::cString m_sString4; // +0x174
    Fun_Runtime::cString m_sString5; // +0x190
    Fun_Runtime::cString m_sString6; // +0x1AC
    // Copied from the prototype's m_nSetting0..5 by Virtual_34.
    unsigned short m_nSetting0; // +0x1C8
    unsigned short m_nSetting1; // +0x1CA
    unsigned short m_nSetting2; // +0x1CC
    unsigned short m_nSetting3; // +0x1CE
    unsigned short m_nSetting4; // +0x1D0
    unsigned short m_nSetting5; // +0x1D2
    // Flags the constructor and Init(proto) reset (only +0x1D6 starts true).
    bool m_bFlag1D4; // +0x1D4
    bool m_bFlag1D5; // +0x1D5
    bool m_bFlag1D6; // +0x1D6
    bool m_bFlag1D7; // +0x1D7
    bool m_bFlag1D8; // +0x1D8
    unsigned char m_nCount1D9; // +0x1D9 incremented by Virtual_114 (PROVISIONAL name)
    bool m_bFlag1DA; // +0x1DA
    bool m_bFlag1DB; // +0x1DB
    unsigned char m_Unknown1DC[0x1E0 - 0x1DC];
    cPlayerStart** m_ppPlayerStartsEnd; // +0x1E0 next free m_apPlayerStarts entry (constructor: the first)
    unsigned char m_Unknown1E4[0x1F0 - 0x1E4];
    cPlayerStart* m_apPlayerStarts[32]; // +0x1F0 filled by AddPlayerStart
    unsigned int m_nUnknown270;       // +0x270 cleared by the constructor and Init(proto)
    cGameTimer* m_pGameTimer;         // +0x274
    unsigned int m_nGameTimerSize;    // +0x278 InitGameTimer stores sizeof(cGameTimer) (0x24)
    wchar_t m_szPageName[0x20];       // +0x27C InitGameTimer copies L"Game" in (cDebugPageHandler page name)
    unsigned char m_Unknown2BC[0x2C0 - 0x2BC];
};

#endif // CGAMEMANAGER_H
