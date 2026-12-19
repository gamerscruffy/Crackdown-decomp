// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.cpp (part)
// cGameManager (retail 82388120..8238B4F0). Not decompiled yet: the destructor 823885C8 (it clears a static vector
// at 83071088 whose element type is unknown), and the rest.
#include <vector>
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "cGameManager.h"
#include "fundamental/tGlobalConstants.h"

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include <new>
#include "gameobjectmanager/SpawnClassAtMatrix.h"
#include "fundamental/Matrix.h"

extern Fun_Runtime::cClass* g_pBasePlayerClass;   // retail 830A33AC PROVISIONAL name
extern cNonGameBase* g_pUnknown82DE3F40;          // retail 82DE3F40
extern void SetGlobalAndCheck(int a);             // retail 82503730
extern void sub_824F6098(cNonGameBase* pObject, cUnknownPlayerRef* pPlayer); // retail 824F6098

RWS::CEventId iMsgBeginPlay; // retail 8307100C
RWS::CEventId iMsgEndPlay; // retail 83071014
RWS::CEventId iMsgScoreKill; // retail 8307101C
RWS::CEventId iMsgPlayerDied; // retail 830710CC
RWS::CEventId iMsgStartMatch; // retail 83071024
RWS::CEventId iMsgEndMatch; // retail 8307102C
RWS::CEventId iMsgRestartPlayer; // retail 83071034
RWS::CEventId iMsgRequestRestart; // retail 8307103C
RWS::CEventId iMsgScoreDistrict; // retail 83071044
RWS::CEventId iMsgScoreMarker; // retail 8307104C
RWS::CEventId iMsgScoreDamage; // retail 83071054
RWS::CEventId iMsgNetworkPaused; // retail 8307105C
RWS::CEventId iMsgNetworkHostQuit; // retail 83071064
RWS::CEventId iMsgLocalPlayerCreated; // retail 8307106C

unsigned int cGameManager::ms_nGameTicks = Fun_Runtime::g_GlobalConstants.CONST_INT_0; // retail 8307107C
unsigned int cGameManager::ms_nGameTimer = Fun_Runtime::g_GlobalConstants.CONST_INT_0; // retail 83071080
float cGameManager::ms_fGameTimerSecs = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;  // retail 83071084
cGameManager* cGameManager::ms_pInstance;                                              // retail 82DE2674

// retail 82388120
Fun_Runtime::cClass* cGameManager::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass = new(eMem_System, __FILE__, 102) Fun_Runtime::cClass(9, "cGameManager", 0x2C0);
    return s_pClass;
}

// retail 82388310
cGameManager::cGameManager(const RWS::CAttributePacket& attr)
    : cNonGameBase(attr),
      m_sString0("Jose Guerra"),
      m_sString1(""),
      m_sString2(""),
      m_sString3(""),
      m_sString4(""),
      m_sString5(""),
      m_sString6("")
{
    ms_pInstance = this;
    m_nSetting0 = 0;
    m_nSetting1 = 0;
    m_nSetting2 = 0;
    m_nSetting3 = 0;
    m_nSetting4 = 0;
    m_nSetting5 = 0;
    m_ppPlayerStartsEnd = m_apPlayerStarts;

    LinkMsg(RWS::iMsgRunningTick, 0x8000);
    LinkMsg(RWS::iMsgRunningPostTick, 0x8000);
    LinkMsg(RWS::iMsgRunningPreTick, 0x8000);
    LinkMsg(RWS::iMsgPausedPreTick, 0x8000);
    LinkMsg(iMsgScoreKill, 0x8000);
    LinkMsg(iMsgRequestRestart, 0x8000);
    LinkMsg(iMsgLocalPlayerCreated, 0x8000);

    ms_nGameTimer = Fun_Runtime::g_GlobalConstants.CONST_INT_0;
    ms_fGameTimerSecs = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
    ms_nGameTicks = ms_nGameTimer;
    m_bFlag1D4 = false;
    m_bFlag1D5 = false;
    m_bFlag1D6 = true;
    m_bFlag1D7 = false;
    m_bFlag1D8 = false;
    m_bFlag1D9 = false;
    m_bFlag1DA = false;
    m_bFlag1DB = false;
    m_nUnknown270 = 0;
    m_pGameTimer = 0;
    m_nGameTimerSize = 0;
}

// retail 82388B80 (vtable +0x44)
Fun_Runtime::RetVal cGameManager::Init(GOM::cObjectPrototype* pPrototype)
{
    cNonGameBase::Init(pPrototype);
    InitGameTimer();
    m_bFlag1D6 = true;
    m_bFlag1D4 = false;
    m_bFlag1D5 = false;
    m_bFlag1D7 = false;
    m_bFlag1DB = false;
    ms_fGameTimerSecs = Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0;
    ms_nGameTicks = Fun_Runtime::g_GlobalConstants.CONST_INT_0;
    m_bFlag1D8 = false;
    m_bFlag1D9 = false;
    m_bFlag1DA = false;
    m_nUnknown270 = 0;
    ms_nGameTimer = ms_nGameTicks;
    return Fun_Runtime::Ret_OK;
}

// retail 82388C38 (vtable +0x18)
Fun_Runtime::RetVal cGameManager::Term()
{
    TermGameTimer();
    Virtual_130();
    cNonGameBase::Term();
    return Fun_Runtime::Ret_OK;
}

// retail 82388CB0 (vtable +0x34): takes the game settings from the prototype it was spawned from.
void cGameManager::Virtual_34(GOM::cObjectPrototype* pPrototype)
{
    cGamePrototype* pGamePrototype = static_cast<cGamePrototype*>(pPrototype);
    m_sString0 = pGamePrototype->m_sString0;
    m_sString1 = pGamePrototype->m_sString1;
    m_sString2 = pGamePrototype->m_sString2;
    m_sString3 = pGamePrototype->m_sString3;
    m_sString4 = pGamePrototype->m_sString4;
    m_sString5 = pGamePrototype->m_sString5;
    m_sString6 = pGamePrototype->m_sString6;
    m_nSetting0 = pGamePrototype->m_nSetting0;
    m_nSetting1 = pGamePrototype->m_nSetting1;
    m_nSetting2 = pGamePrototype->m_nSetting2;
    m_nSetting3 = pGamePrototype->m_nSetting3;
    m_nSetting4 = pGamePrototype->m_nSetting4;
    m_nSetting5 = pGamePrototype->m_nSetting5;
}

// retail 82389238 (vtable +0x140)
void cGameManager::Virtual_140(int nValue)
{
    m_pGameTimer->m_nUnknown08 = nValue;
    m_pGameTimer->Virtual_08();
}

// retail 82389258 (vtable +0x144)
void cGameManager::Virtual_144()
{
    m_pGameTimer->Virtual_0C();
}

// retail 82389270 (vtable +0x148)
void cGameManager::Virtual_148(int nValue)
{
    m_pGameTimer->m_nUnknown08 = nValue;
    m_pGameTimer->Virtual_04();
}

// retail 82389290 (vtable +0x104)
void cGameManager::TermGameTimer()
{
    if (m_pGameTimer)
    {
        delete m_pGameTimer;
        m_pGameTimer = 0;
    }
}

// retail 8238A7F8: spawns a BasePlayer for the slot and records which of the two local globals it belongs to.
cNonGameBase* cGameManager::Virtual_154(int /*nUnused*/, cUnknownPlayerRef* pPlayer)
{
    cNonGameBase* pObject = SpawnClassAtMatrix(g_pBasePlayerClass, "BasePlayer",
        *static_cast<Fun_Runtime::Mtx*>(0), 0, true, 0, 0, 0, 0.0f);
    sub_824F6098(pObject, pPlayer);
    if (reinterpret_cast<int>(pPlayer) == g_pUnknown82DE27E4->m_nUnknown4D8)
        SetGlobalAndCheck(reinterpret_cast<int>(pObject));
    else
        g_pUnknown82DE3F40 = pObject;
    pPlayer->m_pUnknown1DC = pObject;
    pPlayer->m_bUnknown140 = true;
    return pObject;
}

// retail 8238A8B0 (vtable +0x160): appends to m_apPlayerStarts (placement new: skipped when null).
void cGameManager::AddPlayerStart(cPlayerStart* pPlayerStart)
{
    new (m_ppPlayerStartsEnd) cPlayerStart*(pPlayerStart);
    ++m_ppPlayerStartsEnd;
}

// retail 8238BEB8 (vtable +0x130; Term calls it): announces the end of play.
void cGameManager::Virtual_130()
{
    RWS::CMsg msg(iMsgEndPlay, 0);
    RWS::SendMsg(msg);
}

// retail 82B1FB88: static initialiser caching the class descriptor in 83071074 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cGameManager = cGameManager::StaticCreateClass();

// retail 82B1FC18: static initialiser registering the class with the RWS class factory (object 83071079).
RWS_REGISTERCLASS_FN(cGameManager, cGamePrototype::MakePrototype, 0x2C0);

// retail 82B1FC68: static initialiser registering the class's spawn function with the GOM (object 8307107A).
GOM_REGISTER_SPAWNABLE(cGameManager);

// retail 82B1FBB0: cGameManager inherits cNonGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cGameManager_cNonGameBase(*cGameManager::StaticCreateClass(), *cNonGameBase::StaticCreateClass());

void cGameManager::InitGameTimer() // retail 823892E0
{
    m_pGameTimer = new(eMem_Game, __FILE__, 631) cGameTimer;
    m_nGameTimerSize = sizeof(cGameTimer);
    wcscpy(m_szPageName, L"Game");
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings)
    {
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    else
    {
        m_pGameTimer->m_nUnknown14 = 0;
        m_pGameTimer->m_nUnknown18 = 0;
        m_pGameTimer->m_nUnknown1C = 0;
    }
    m_pGameTimer->m_nState = 1;
}

void cGameTimer::Virtual_04() // retail 8238BAF8: reads the state back from the buffer at +0x08
{
    m_nUnknown04 = 0;
    m_nUnknown0C = m_nState;
    Read(&m_nState);
    Read(&m_nUnknown14);
    Read(&m_nUnknown18);
    Read(&m_nUnknown1C);
    Read(&m_nUnknown20);
}

void cGameTimer::Virtual_08() // retail 8238B9F0: writes the state to the buffer at +0x08
{
    m_nUnknown04 = 0;
    Write(&m_nState);
    Write(&m_nUnknown14);
    Write(&m_nUnknown18);
    Write(&m_nUnknown1C);
    Write(&m_nUnknown20);
}

// Retail returns this TU's own success value (8306F504), not the shared Ret_OK (Burn: a static per TU).
static Fun_Runtime::RetVal s_RetOK8306F504;

Fun_Runtime::RetVal cGameManager::Virtual_D8(int nUniqueID) // retail 823891B8
{
    sGameManagerPlaceholder* pGameManager = g_pGameManager82DE3EA0;
    bool bUp = pGameManager != 0;
    if (bUp && (pGameManager->m_bUnknown321 || g_pHelicamBlocker))
        return cNonGameBase::Virtual_D8(nUniqueID);
    return s_RetOK8306F504;
}

void cGameManager::Virtual_134() // retail 8238B220
{
    if (m_pGameTimer->m_nState == 0)
    {
        Virtual_118();
    }
    else if (m_pGameTimer->m_nState == 1)
    {
        if (m_pGameTimer->m_nUnknown18 > 0 && m_pGameTimer->m_nUnknown20 > m_pGameTimer->m_nUnknown18)
            Virtual_124(0);
    }
    else if (m_pGameTimer->m_nState == 2)
    {
        if (m_pGameTimer->m_nUnknown20 > m_pGameTimer->m_nUnknown1C)
            Virtual_128();
    }

    cUnknown82DE3EA8* pFlags = static_cast<cUnknown82DE3EA8*>(g_pHelicamBlocker);
    if (pFlags)
    {
        bool bUnknown = pFlags->m_bUnknown93;
        pFlags->m_bUnknown93 = false;
        if (bUnknown)
        {
            int nRef = g_pUnknown82DE27E4->m_nUnknown418;
            Virtual_150(nRef != 0 ? reinterpret_cast<cUnknownPlayerRef*>(nRef)->m_pUnknown1DC : 0);
            pFlags = static_cast<cUnknown82DE3EA8*>(g_pHelicamBlocker);
        }
        bUnknown = pFlags->m_bUnknown94;
        pFlags->m_bUnknown94 = false;
        if (bUnknown)
        {
            int nRef = g_pUnknown82DE27E4->m_nUnknown41C;
            Virtual_150(nRef != 0 ? reinterpret_cast<cUnknownPlayerRef*>(nRef)->m_pUnknown1DC : 0);
        }
    }
}

// PROVISIONAL names: the table of playable character models.
struct sCharacterModel
{
    DWORD m_nId;
    BYTE m_Unknown04[0x20 - 0x04];
    Fun_Runtime::cStringc m_sName; // +0x20
    DWORD m_Unknown3C;
};
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void sub_82389AE0(); // fills the character model table
extern const char Glob_8209EF68[];
extern unsigned g_f835AA6BC; // guard bits for the function-local static below
extern int g_f835AA6C0;      // the lazily created table

// retail 823872D8: lazily creates the character model table (function-local static in cGameManager.h)
std::vector<sCharacterModel>& RetCharacterModels()
{
    if ((g_f835AA6BC & 1) != 0)
        return *(std::vector<sCharacterModel>*)g_f835AA6C0;
    g_f835AA6BC |= 1;
    int* pTable = (int*)sub_82381650(0x10, 0, Glob_8209EF68, 0x56);
    if (pTable == 0)
    {
        g_f835AA6C0 = 0;
        return *(std::vector<sCharacterModel>*)0;
    }
    pTable[1] = 0;
    pTable[2] = 0;
    pTable[3] = 0;
    sub_82389AE0();
    g_f835AA6C0 = (int)pTable;
    return *(std::vector<sCharacterModel>*)pTable;
}

// retail 823899C0: the model name for a character id.
Fun_Runtime::cStringc cGameManager::Virtual_174(DWORD nCharacterId)
{
    for (unsigned int i = 0; i < RetCharacterModels().size(); ++i)
    {
        if (RetCharacterModels()[i].m_nId == nCharacterId)
            return RetCharacterModels()[i].m_sName;
    }
    return Fun_Runtime::cStringc(Fun_Runtime::cString(L"Male Character 1"));
}
