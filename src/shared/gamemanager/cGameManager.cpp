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
#include "gameobjectmanager/GOMManager.h"
#include "fundamental/cString.h"
#include "rws/message.h"

extern Fun_Runtime::cClass* g_pBasePlayerClass;   // retail 830A33AC PROVISIONAL name
extern cNonGameBase* g_pUnknown82DE3F40;          // retail 82DE3F40
extern void sub_82543DB0(void* pSkills, int nSkill, int nLevel, int nFlag); // retail 82543DB0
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

// retail 82387480 (no .pdata)
const char* cGameManager::RetName() const
{
    return "cGameManager";
}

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
    m_nCount1D9 = 0;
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
    m_nCount1D9 = 0;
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

// PROVISIONAL callee/global names for HandleEvents (retail 82388D90).
extern void* g_pUnknown82D98EE4;                  // retail 82D98EE4 (non-zero while the network library is up)
extern RWS::CEventId iMsgRunningPreTick;          // retail 831A4678
extern RWS::CEventId iMsgRunningTick;             // retail 831A4680
extern void* XUIFE_SingletonInstance_8232EAB8();  // retail 8232EAB8
extern void* XUIFE_SingletonInstance_8232EC10();  // retail 8232EC10
extern void* XUIFE_SingletonInstance_8232ED50();  // retail 8232ED50
extern void* XUIFE_SingletonInstance_826935E0();  // retail 826935E0
extern void* XUIFE_SingletonInstance_8268D168();  // retail 8268D168
extern void* XUIFE_SingletonInstance_82390910();  // retail 82390910
extern void* sub_823508F8();                      // retail 823508F8
extern bool XUIFE_cXUIFrontEnd_IsIdle_82610540(); // retail 82610540
extern float sub_8254C568();                      // retail 8254C568: seconds added per tick
extern void sub_826A6848();                       // retail 826A6848 ("ProcessingWhileLoading")
extern void sub_826819B8(void* pObject);          // retail 826819B8
extern void sub_823795B8(void* pObject, int a, int b); // retail 823795B8
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c); // retail 82628918
extern Fun_Runtime::cClass* g_pClass_cCharacter;  // retail 82E523F0
extern unsigned char* g_p82DE25C0;                // retail 82DE25C0 (+0xD: paused)
extern unsigned char g_b82DE3FB0;                 // retail 82DE3FB0
extern int g_n82D99128;                           // retail 82D99128 (ms per tick)
extern unsigned char g_b82DE4509;                 // retail 82DE4509
extern unsigned char g_b82DE4D18;                 // retail 82DE4D18
extern unsigned char g_b82DE450A;                 // retail 82DE450A
extern unsigned char g_82DE450C[];                // retail 82DE450C
extern unsigned char g_b82D57967;                 // retail 82D57967
extern void* g_pUnknown82DE3F3C;                  // retail 82DE3F3C: the local player

// retail 82388D90 (CEventHandler slot +0x14): the per-tick time keeping, the ready-to-play tick, score kills, restart
// requests and the local-player-created message.
void cGameManager::HandleEvents(RWS::CMsg& msg)
{
    Fun_Runtime::cClass* pCharacterClass = g_pClass_cCharacter;
    cUnknownPlayerRef* pPlayerRef = reinterpret_cast<cUnknownPlayerRef*>(g_pUnknown82DE27E4->m_nUnknown4D8);
    if (*(reinterpret_cast<unsigned char*>(pPlayerRef) + 0x13F) == 0 && g_pUnknown82D98EE4 != 0)
    {
        XUIFE_SingletonInstance_8232EAB8();
        bool bIdle = XUIFE_cXUIFrontEnd_IsIdle_82610540();
        if (!bIdle && !m_bFlag1D5)
        {
            m_bFlag1D5 = true;
            cUnknownPlayerRef* pRef = reinterpret_cast<cUnknownPlayerRef*>(g_pUnknown82DE27E4->m_nUnknown4D8);
            pRef->m_bUnknown140 = true;
            pRef->m_pUnknown1DC = 0;
        }
        if (g_pHelicamBlocker == 0)
        {
            return;
        }
    }
    if (msg.Id == iMsgRunningPreTick.pEventId)
    {
        if (!m_bFlag1D5)
        {
            return;
        }
        ms_nGameTicks = ms_nGameTicks + 1;
        int nStep;
        if (g_p82DE25C0[0xD] == 0)
        {
            if (g_b82DE3FB0 == 0)
            {
                nStep = 0x10;
            }
            else
            {
                nStep = g_n82D99128;
            }
        }
        else
        {
            nStep = 0x21;
        }
        ms_nGameTimer = ms_nGameTimer + nStep;
        int nTimer = ms_nGameTimer;
        float fSeconds = sub_8254C568();
        m_pGameTimer->m_nUnknown20 = nTimer;
        ms_fGameTimerSecs = fSeconds + ms_fGameTimerSecs;
        return;
    }
    if (msg.Id == iMsgRunningTick.pEventId)
    {
        if (!m_bFlag1D5 && g_pHelicamBlocker == 0 && g_b82DE4509 != 0)
        {
            sub_826A6848();
            typedef void (*tVirtual10C)(cGameManager* pThis, bool bFlag, int nUnknown);
            reinterpret_cast<tVirtual10C>((*reinterpret_cast<void***>(this))[0x10C / 4])(
                this, *(reinterpret_cast<char*>(g_pUnknown82DE27E4) + 0x2F6) != 0, 0);
            g_b82DE4D18 = 1;
            sub_823795B8(g_82DE450C, 0, 1);
            g_b82DE450A = 0;
        }
        if (!m_bFlag1D5)
        {
            return;
        }
        Virtual_134();
        return;
    }
    if (msg.Id == iMsgScoreKill.pEventId)
    {
        const unsigned int* pData = static_cast<const unsigned int*>(msg.pData);
        cNonGameBase* pVictim = GOM::FindObjectByUniqueID(pData[1], *pCharacterClass);
        cNonGameBase* pKiller = GOM::FindObjectByUniqueID(pData[0], *pCharacterClass);
        Virtual_11C(reinterpret_cast<int>(pKiller), reinterpret_cast<int>(pVictim));
        return;
    }
    if (msg.Id != iMsgRequestRestart.pEventId)
    {
        if (msg.Id == iMsgLocalPlayerCreated.pEventId)
        {
            unsigned char* pInstance = static_cast<unsigned char*>(XUIFE_SingletonInstance_82390910());
            pInstance[0xC] = 1;
            pInstance[0xD] = 1;
            pInstance[0xE] = 1;
            pInstance[0xF] = 1;
        }
        return;
    }
    char* pPlayer = reinterpret_cast<char*>(GOM::FindObjectByUniqueID(*static_cast<const unsigned int*>(msg.pData), *pCharacterClass));
    char* pPlayerObject = 0;
    if (*reinterpret_cast<int*>(pPlayer + 0x141C) != 0 && *reinterpret_cast<int*>(pPlayer + 0x141C) != 0x20)
    {
        char* pLinked = reinterpret_cast<char*>(*reinterpret_cast<int*>(pPlayer + 0x141C) - 0x20);
        typedef bool (*tIsKindOf)(void* pThis, void* pClass);
        void* pSub = pLinked + 0x34;
        if ((*reinterpret_cast<tIsKindOf**>(pSub))[1](pSub, g_pBasePlayerClass) && *reinterpret_cast<int*>(pPlayer + 0x141C) != 0)
        {
            pPlayerObject = pLinked;
        }
    }
    XUIFE_SingletonInstance_8232EAB8();
    unsigned char* pFrontEnd = static_cast<unsigned char*>(XUIFE_SingletonInstance_8232EC10());
    pFrontEnd[0x5C] = 0;
    *reinterpret_cast<int*>(pFrontEnd + 0x60) = 0;
    g_b82D57967 = 0;
    unsigned char* pScreens = static_cast<unsigned char*>(XUIFE_SingletonInstance_826935E0());
    *reinterpret_cast<int*>(pScreens + 0xC) = 0;
    sub_826819B8(pScreens + 0x10);
    bool bHandled;
    if (g_pUnknown82DE27E4 == 0 || 1 < *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(g_pUnknown82DE27E4) + 0x304) - 3U)
    {
        if (pPlayerObject == g_pUnknown82DE3F3C)
        {
            unsigned char* pMap = static_cast<unsigned char*>(XUIFE_SingletonInstance_8232ED50());
            *reinterpret_cast<int*>(pMap + 0x10) = 1;
            sub_82628918(reinterpret_cast<int>(sub_823508F8()), 0x50, 0, 0, 0);
        }
        bHandled = true;
    }
    else
    {
        bHandled = false;
    }
    if (!bHandled)
    {
        typedef void (*tVirtual164)(cGameManager* pThis, char* pPlayer);
        reinterpret_cast<tVirtual164>((*reinterpret_cast<void***>(this))[0x164 / 4])(this, pPlayer);
        char* pLocal = 0;
        if (g_pUnknown82DE3F3C != 0 && *reinterpret_cast<int*>(static_cast<char*>(g_pUnknown82DE3F3C) + 0x124) != 0)
        {
            pLocal = reinterpret_cast<char*>(*reinterpret_cast<int*>(static_cast<char*>(g_pUnknown82DE3F3C) + 0x124) - 0x20);
        }
        if (pPlayer == pLocal)
        {
            unsigned char* pScreen = static_cast<unsigned char*>(XUIFE_SingletonInstance_8268D168());
            *reinterpret_cast<int*>(pScreen + 4) = 3;
            sub_82628918(reinterpret_cast<int>(sub_823508F8()), 0x41, 0, 0, 0);
        }
    }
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
void sub_824F6008(void* pArg);

void cGameManager::Virtual_12C(void* pArg) // retail 8238B020 (tail-calls sub_824F6008(pArg))
{
    sub_824F6008(pArg);
}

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

cNonGameBase* cGameManager::Virtual_158(int nUnused, cUnknownPlayerRef* pPlayer) // retail 823874B0
{
    // PROVISIONAL: retail tail-calls slot 0x154 with r6 = 0
    return Virtual_154(nUnused, pPlayer);
}

void* cGameManager::Virtual_16C(char* pPlayer) // retail 8238FE58
{
    return Virtual_168(*(char*)(*(char**)(pPlayer + 0x1320) + 0x144), (unsigned char)*(int*)(pPlayer + 0x1710));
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

extern char* sub_822A30D8(char* pCharacter);                 // retail 822A30D8 (character -> its player)
extern void sub_8213C980(void* pDest, void* pSrc);            // retail 8213C980 (fills the 0x40-byte message payload)
extern void cPopulationManager_RefreshHandlers_82510C60(void* pMgr, int nArg, int nFlag); // retail 82510C60
extern void* XUIFE_SingletonInstance_823508F8();              // retail 823508F8
extern unsigned char sub_82629C48(void* pInst, int nArg);     // retail 82629C48
extern void sub_82629758(void* pInst, int nArg);              // retail 82629758
extern void sub_82287130(char* pCamera);                      // retail 82287130 (PlayerCam)
extern void DebugConsole_CopyPlayerTransform_82505020();      // retail 82505020
extern RWS::CEventId g_Msg_83071034;                          // retail 83071034
extern void* g_p82DE3F50;                                     // retail 82DE3F50 (cPopulationManager)
extern char* g_p82DE3F3C;                                     // retail 82DE3F3C
extern char g_b82DE25B3;                                      // retail 82DE25B3
extern int g_n82DE3EA8;                                       // retail 82DE3EA8
extern const float g_aConsts_820722CC[];                      // retail 820722CC

// retail 8238AC10 (vtable +0x164): per-character reset; broadcasts the character's message (when the game has a net info
// and no helicam blocker the payload carries the net-info byte), refreshes the population handlers and the HUD.
bool cGameManager::Virtual_164(char* pCharacter)
{
    char* pPlayer = sub_822A30D8(pCharacter);
    char aPayload[0x40];
    sub_8213C980(aPayload, Virtual_16C(pPlayer));
    *(float*)(*(char**)(pPlayer + 0x163C) + 0x1B7C) = g_aConsts_820722CC[0];

    RWS::CMsg msg(g_Msg_83071034, 0);
    msg.pData = aPayload;
    msg.nDataSize = 0x40;
    msg.nToId = (unsigned int)(*(void* (**)(char*))(**(char***)(pCharacter + 0x18) + 0x4))(pCharacter + 0x18);
    msg.bSendNetworked = 1;
    if (*(int*)((char*)this + 0xC4) != 0 && g_n82DE3EA8 == 0)
    {
        msg.nNetCommID = *(unsigned char*)(*(char**)(pCharacter + 0xC4) + 0x23);
    }
    else
    {
        msg.nNetCommID = 0;
    }
    RWS::SendMsg(msg);

    if (g_p82DE3F50)
        cPopulationManager_RefreshHandlers_82510C60(g_p82DE3F50, *(int*)(pPlayer + 0x150C), 0);

    char* pCurrent = 0;
    if (g_p82DE3F3C && *(int*)(g_p82DE3F3C + 0x124) != 0)
        pCurrent = (char*)(*(int*)(g_p82DE3F3C + 0x124) - 0x20);
    if (pCharacter == pCurrent)
    {
        if (!sub_82629C48(XUIFE_SingletonInstance_823508F8(), 3))
            sub_82629758(XUIFE_SingletonInstance_823508F8(), 3);
    }
    if (*(char**)(pPlayer + 0x163C) != 0)
        sub_82287130(*(char**)(pPlayer + 0x163C));
    if (g_b82DE25B3)
        DebugConsole_CopyPlayerTransform_82505020();
    return true;
}

// retail 823893E8: PROVISIONAL name/signature. Hands a player object to the game: the net info (+0xC4) takes it
// (vtable slot +0x68, or +0x64 with a leading 1 when bFlag), then the player's own virtual +0x1EC and our +0x114 run.
extern void sub_82503788(char* pPlayer); // retail 82503788
extern unsigned int* sub_82284948(void* pRetOut, void* pArg, char* pObj, int nFlag); // retail 82284948
extern char* g_pUnknown82DE2574; // retail 82DE2574

Fun_Runtime::RetVal cGameManager::Virtual_110(char* pPlayer, bool bFlag)
{
    Fun_Runtime::RetVal result = s_RetOK8306F504;
    char* pPlayerInfo = *(char**)(pPlayer + 0x1320);
    char* pNetInfo = (char*)m_pNetInfo;
    if (pNetInfo != 0 && g_pHelicamBlocker == 0)
    {
        *(unsigned char*)(pPlayer + 0x14F1) = *(unsigned char*)(pPlayerInfo + 0x13B);
        void** pVtbl = *(void***)pNetInfo;
        if (bFlag)
            ((Fun_Runtime::RetVal(*)(void*, int, char*))pVtbl[0x64 / 4])(pNetInfo, 1, pPlayer);
        else
            ((Fun_Runtime::RetVal(*)(void*, char*))pVtbl[0x68 / 4])(pNetInfo, pPlayer);
    }
    else
    {
        *(unsigned char*)(pPlayer + 0x14F1) = *(unsigned char*)(pPlayerInfo + 0x13B);
        sub_82503788(pPlayer);
    }
    if (bFlag && g_pHelicamBlocker == 0)
    {
        char* pRef = (char*)g_pUnknown82DE27E4->m_nUnknown4D8;
        *(bool*)(pRef + 0x140) = true;
        *(char**)(pRef + 0x1DC) = pPlayer;
    }
    ((Fun_Runtime::RetVal(*)(char*, bool))(*(void***)pPlayer)[0x1EC / 4])(pPlayer, bFlag);
    Virtual_114(pPlayer);
    unsigned int tmp;
    result = Fun_Runtime::RetVal(*sub_82284948(&tmp, g_pUnknown82DE2574, pPlayer, bFlag));
    return result;
}

// retail 8238AE28: PROVISIONAL name/signature. Per-player setup after Virtual_110: counts the player, runs 824F5F30,
// and when the player's +0x18 sub-object says so (virtual +0x8) and the network library is up without a helicam
// blocker, calls 8238B368; with net info present it then sets the player's five skills (0..4) to level 5.
extern void sub_824F5F30(char* pPlayer); // retail 824F5F30
extern void* g_pUnknown82D98EE4;         // retail 82D98EE4 (non-zero while the network library is up)

extern Fun_Runtime::cClass* g_pClass_8306BBFC; // retail 8306BBFC: the weapon class
extern void* g_pUnknown82DE3F3C;               // retail 82DE3F3C: the local player
extern void* g_pHelicamBlocker;                // retail 82DE3EA8
extern void sub_822B7210(void* pPlayer, void* pPrototype, int a, int b, int c); // gives a weapon
extern void sub_82642428();                    // retail 82642428
extern void* XUIFE_SingletonInstance_8268D208(); // retail 8268D208
extern void sub_8267FAA0(void* pInstance, void** ppBuffer); // retail 8267FAA0

// retail 8238B368 - PROVISIONAL name: looks up the three configured weapon names (+0x13C, +0x120, +0x158) and gives
// them to the player; then, for the local player, pokes the UI.
void cGameManager::GiveStartingWeapons(char* pPlayer)
{
    if (pPlayer != 0)
    {
        sub_822B7210(pPlayer, GOM::g_pGameObjectManager->FindPrototype(m_sString2.c_strc().c_str(), *g_pClass_8306BBFC), 1, 1, m_nSetting1);
        sub_822B7210(pPlayer, GOM::g_pGameObjectManager->FindPrototype(m_sString1.c_strc().c_str(), *g_pClass_8306BBFC), 1, 1, m_nSetting0);
        sub_822B7210(pPlayer, GOM::g_pGameObjectManager->FindPrototype(m_sString3.c_strc().c_str(), *g_pClass_8306BBFC), 0, 1, m_nSetting2);
    }
    if (pPlayer == (char*)g_pUnknown82DE3F3C)
    {
        if (g_pHelicamBlocker == 0)
            sub_82642428();
        else
        {
            void* pBuf = (void*)0xFF0000;
            sub_8267FAA0((char*)XUIFE_SingletonInstance_8268D208() + 0xC, &pBuf);
        }
    }
}

Fun_Runtime::RetVal cGameManager::Virtual_114(char* pPlayer)
{
    m_nCount1D9 = m_nCount1D9 + 1;
    sub_824F5F30(pPlayer);
    if (((bool (*)(char*))(*(void***)(pPlayer + 0x18))[0x8 / 4])(pPlayer + 0x18))
    {
        if (!(g_pUnknown82D98EE4 != 0 && g_pHelicamBlocker == 0))
            GiveStartingWeapons(pPlayer);
        if (m_pNetInfo != 0)
        {
            int nField = *(int*)(pPlayer + 0x124);
            char* pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            sub_82543DB0(((char* (*)(char*))(*(int**)pObj)[0x4C4 / 4])(pObj), 0, 5, 0);
            nField = *(int*)(pPlayer + 0x124);
            pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            sub_82543DB0(((char* (*)(char*))(*(int**)pObj)[0x4C4 / 4])(pObj), 0, 5, 0);
            nField = *(int*)(pPlayer + 0x124);
            pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            sub_82543DB0(((char* (*)(char*))(*(int**)pObj)[0x4C4 / 4])(pObj), 1, 5, 0);
            nField = *(int*)(pPlayer + 0x124);
            pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            sub_82543DB0(((char* (*)(char*))(*(int**)pObj)[0x4C4 / 4])(pObj), 2, 5, 0);
            nField = *(int*)(pPlayer + 0x124);
            pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            sub_82543DB0(((char* (*)(char*))(*(int**)pObj)[0x4C4 / 4])(pObj), 4, 5, 0);
            nField = *(int*)(pPlayer + 0x124);
            pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            sub_82543DB0(((char* (*)(char*))(*(int**)pObj)[0x4C4 / 4])(pObj), 3, 5, 0);
        }
    }
    return s_RetOK8306F504;
}

// PROVISIONAL name: a trigger zone found by name in the registry at 82DE44F4; only vtable slot +0x34 is used here.
struct cUnknownNamedZone
{
    virtual void Virtual_00();
    virtual void Virtual_04();
    virtual void Virtual_08();
    virtual void Virtual_0C();
    virtual void Virtual_10();
    virtual void Virtual_14();
    virtual void Virtual_18();
    virtual void Virtual_1C();
    virtual void Virtual_20();
    virtual void Virtual_24();
    virtual void Virtual_28();
    virtual void Virtual_2C();
    virtual void Virtual_30();
    virtual Fun_Runtime::RetVal Virtual_34();
};
extern cUnknownNamedZone* sub_826A3D80(void* pRegistry, const char* pName); // retail 826A3D80 (RetNamedVOATriggerZone)
extern void* g_pUnknown82DE44F4;                                           // retail 82DE44F4 (zone registry)

// retail 8238B028: the game timer's start-of-match transition (state 1 once the timer passed its start value).
void cGameManager::Virtual_118()
{
    if (m_pGameTimer->m_nUnknown14 < m_pGameTimer->m_nUnknown20)
    {
        m_pGameTimer->m_nState = 1;
        m_pGameTimer->m_nUnknown20 = 0;
        RWS::CMsg msg(iMsgStartMatch, 0);
        RWS::SendMsg(msg);
        void* pRegistry = g_pUnknown82DE44F4;
        if (pRegistry)
        {
            if (cUnknownNamedZone* pTZVolkTunnelEntrance = sub_826A3D80(pRegistry, "TZVolkTunnelEntrance"))
                pTZVolkTunnelEntrance->Virtual_34();
            if (cUnknownNamedZone* pTZShaiGenTunnelEntrance = sub_826A3D80(pRegistry, "TZShaiGenTunnelEntrance"))
                pTZShaiGenTunnelEntrance->Virtual_34();
            if (cUnknownNamedZone* pTZLosMuertosTunnelEntrance = sub_826A3D80(pRegistry, "TZLosMuertosTunnelEntrance"))
                pTZLosMuertosTunnelEntrance->Virtual_34();
            if (cUnknownNamedZone* pTZVolkTunnel = sub_826A3D80(pRegistry, "TZVolkTunnel"))
                pTZVolkTunnel->Virtual_34();
            if (cUnknownNamedZone* pTZShaiGenTunnel = sub_826A3D80(pRegistry, "TZShaiGenTunnel"))
                pTZShaiGenTunnel->Virtual_34();
            if (cUnknownNamedZone* pTZLosMuertosTunnel = sub_826A3D80(pRegistry, "TZLosMuertosTunnel"))
                pTZLosMuertosTunnel->Virtual_34();
            if (cUnknownNamedZone* pTZAgencyNodeFight = sub_826A3D80(pRegistry, "TZAgencyNodeFight"))
                pTZAgencyNodeFight->Virtual_34();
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

// retail 82387398 (no .pdata)
const Fun_Runtime::cClass& cGameManager::RetClass() const
{
    return *g_pClass_cGameManager;
}

// retail 823873A8 (no .pdata)
bool cGameManager::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cGameManager->IsA(testClass);
}

extern cNonGameBase* sub_82388310(void* pMem, GOM::cObjectPrototype* pProto); // retail 82388310 (prototype constructor, unmodelled)

// retail 82387490 (no .pdata): constructs the object in place from the prototype; null when no memory was given.
cNonGameBase* cGameManager::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    if (pMem)
        return sub_82388310(pMem, pProto);
    return 0;
}

// retail 823885C8: cGameManager destructor body (called by DeletingDtor_82388560 and the subclasses' scalar deleting destructors; vtable 8209FE58 slot 0).
// Resets the vtables, unhooks seven handlers on the +0x18 sub-object, clears the static vector at 83071088 (element type unknown; ends at 83071090 = begin 8307108C),
// deletes the object at +0x274, clears the instance pointer and tidies the seven std::wstring members.
extern char Vtbl_8209FE58[], Vtbl_8209FFD0[], Vtbl_8209FFE8[], Vtbl_820A0000[], Vtbl_820A0008[], Vtbl_820A0020[], Vtbl_820A1B44[];
extern char Const_831A4678[], Const_831A46A0[], Const_831A4680[], Const_831A4688[], Const_8307101C[], Const_8307103C[], Const_8307106C[];
extern unsigned g_Vec_8307108C; // retail 8307108C (begin of the static vector)
extern unsigned g_Vec_83071090; // retail 83071090 (end of the static vector)
extern void* sub_827101E0(void* pHandler, void* pId); // retail 827101E0 (returns pHandler)
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (wstring _Tidy)
extern void sub_82398E60(void* pThis); // cNonGameBase::~cNonGameBase
void Dtor_823885C8(void* pThisV)
{
    char* pThis = (char*)pThisV;
    *(void**)(pThis + 0x00) = Vtbl_8209FE58;
    *(void**)(pThis + 0x18) = Vtbl_8209FFD0;
    *(void**)(pThis + 0x20) = Vtbl_8209FFE8;
    *(void**)(pThis + 0x34) = Vtbl_820A0000;
    *(void**)(pThis + 0x40) = Vtbl_820A0008;
    *(void**)(pThis + 0x100) = Vtbl_820A0020;
    void* pH = sub_827101E0(pThis + 0x18, Const_831A4678);
    pH = sub_827101E0(pH, Const_831A46A0);
    pH = sub_827101E0(pH, Const_831A4680);
    pH = sub_827101E0(pH, Const_831A4688);
    pH = sub_827101E0(pH, Const_8307101C);
    pH = sub_827101E0(pH, Const_8307103C);
    sub_827101E0(pH, Const_8307106C);
    if (g_Vec_83071090 != g_Vec_8307108C)
        g_Vec_83071090 = g_Vec_8307108C;
    void** pObj = *(void***)(pThis + 0x274);
    cGameManager::ms_pInstance = 0;
    if (pObj != 0)
    {
        typedef void (*tDtor)(void*, int);
        ((tDtor)(*(void***)pObj)[0])(pObj, 1);
        *(void**)(pThis + 0x274) = 0;
    }
    sub_8213BFF8(pThis + 0x1AC, 1, 0);
    sub_8213BFF8(pThis + 0x190, 1, 0);
    sub_8213BFF8(pThis + 0x174, 1, 0);
    sub_8213BFF8(pThis + 0x158, 1, 0);
    sub_8213BFF8(pThis + 0x13C, 1, 0);
    sub_8213BFF8(pThis + 0x120, 1, 0);
    sub_8213BFF8(pThis + 0x104, 1, 0);
    *(void**)(pThis + 0x100) = Vtbl_820A1B44;
    sub_82398E60(pThis);
}

// retail 8238B9E0 (PROVISIONAL name): slot 8 of the +0x100 sub-object vtable 820A0020 - stores this TU's success value
// (8306F504) through the hidden return pointer.
void cGameManager_Slot8_8238B9E0(int* pOut)
{
    *pOut = *(int*)&s_RetOK8306F504;
}

// retail 82390C30 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cGameManager::IsA
bool cGameManager_IsA_82390C30(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cGameManager*>(pThis - 0xCC)->cGameManager::IsA(testClass);
}

// retail 82390C88 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cGameManager::RetClass
const Fun_Runtime::cClass& cGameManager_RetClass_82390C88(char* pThis)
{
    return reinterpret_cast<const cGameManager*>(pThis - 0xCC)->cGameManager::RetClass();
}

extern void* DeletingDtor_82388560(void* pThis, unsigned nFlags); // retail 82388560

// retail 82390AE0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void* cGameManager_Slot0_82390AE0(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82388560(pThis - 0x18, nFlags);
}

// retail 82390B68 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void* cGameManager_Slot0_82390B68(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82388560(pThis - 0x20, nFlags);
}

// retail 82390B90 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void* cGameManager_Slot0_82390B90(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82388560(pThis - 0x40, nFlags);
}

// retail 82390BE8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void* cGameManager_Slot0_82390BE8(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82388560(pThis - 0x100, nFlags);
}

#include <string>

// retail 82629D18: PROVISIONAL name; returns the path of the mounted entry with the given id (empty if none).
std::wstring cGameManager_GetMountPath_82629D18(char* pTable, int nId)
{
    for (char** ppEntry = *(char***)(pTable + 0x18); ppEntry != *(char***)(pTable + 0x1C); ++ppEntry)
    {
        if (*(int*)(*ppEntry + 4) == nId)
            return *(std::wstring*)(*ppEntry + 0x24);
    }
    return std::wstring(L"");
}
