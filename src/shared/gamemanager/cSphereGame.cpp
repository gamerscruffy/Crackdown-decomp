// z:\rtw\depts\prog\libraries\shared\gamemanager\cSphereGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cSphereGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "gameobjectmanager/GOMManager.h"
#include "fundamental/tGlobalConstants.h"

Fun_Runtime::cClass* cSphereGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 41) Fun_Runtime::cClass(263, "cSphereGame", 0x380);
    return s_pClass;
}

// retail 82B20360: static initialiser caching the class descriptor in 830710E4 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cSphereGame = cSphereGame::StaticCreateClass();

// retail 82B203F0: static initialiser registering the class with the RWS class factory (object 830710DA).
RWS_REGISTERCLASS_FN(cSphereGame, cSphereGame::MakePrototype, 0x380);

// retail 82B20440: static initialiser registering the class's spawn function with the GOM (object 830710DB).
GOM_REGISTER_SPAWNABLE(cSphereGame);

// retail 82B20388: cSphereGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cSphereGame_cGameManager(*cSphereGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387C08 (no .pdata)
const Fun_Runtime::cClass& cSphereGame::RetClass() const
{
    return *g_pClass_cSphereGame;
}

// retail 82387C18 (no .pdata)
bool cSphereGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cSphereGame->IsA(testClass);
}

// retail 82387D08 (no .pdata)
const char* cSphereGame::RetName() const
{
    return "cSphereGame";
}

RWS::CEventId iMsgSpherePicked; // retail 830710DC

cSphereGame::cSphereGame(const RWS::CAttributePacket& attr) // retail 8238CF70
    : cGameManager(attr),
      m_fUnknown2C0(Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0),
      m_fUnknown2C4(Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0),
      m_fUnknown2C8(Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0),
      m_fUnknown2E0(Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0),
      m_fUnknown2E4(Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0),
      m_fUnknown2E8(Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0)
{
    iMsgSpherePicked.Register("iMsgSpherePicked", "Int32 *");
    LinkMsg(iMsgSpherePicked, 0x8000);
    iMsgPlayerDied.Register("iMsgPlayerDied", "Int32 *");
    LinkMsg(iMsgPlayerDied, 0x8000);
    ms_pInstance = this;
    for (int i = 0; i < 11; i++)
    {
        m_Entries[i].m_nUnknown0 = 0;
        m_Entries[i].m_nUnknown4 = 0;
    }
    m_fUnknown2C0 = 154.99f;
    m_fUnknown2D0 = 4.0f;
    m_fUnknown2F0 = 4.0f;
    m_fUnknown2C4 = 29.59f;
    m_fUnknown2C8 = 4.99f;
    m_fUnknown2E0 = -155.0f;
    m_fUnknown2E4 = 1.64f;
    m_fUnknown2E8 = 2.67f;
}

extern Fun_Runtime::cClass* g_pClass_cCharacter; // retail 82E523F0 (cCharacter.cpp)

extern void* g_pUnknown82DE267C; // retail 82DE267C (object manager instance)
extern char* sub_8213BD68(void* pMgr, Fun_Runtime::cClass* pClass); // returns object with vector begin at +4, end at +8

// retail 8238D338 (vtable +0x118): restarts the timer and runs Virtual_164 for every character.
void cSphereGame::Virtual_118()
{
    m_pGameTimer->m_nState = 1;
    m_pGameTimer->m_nUnknown20 = 0;
    char* pList = sub_8213BD68(g_pUnknown82DE267C, g_pClass_cCharacter);
    typedef void (*tVirtual164)(cSphereGame*, int);
    for (int* p = *reinterpret_cast<int**>(pList + 4); *reinterpret_cast<int**>(pList + 8) != p; ++p)
    {
        reinterpret_cast<tVirtual164*>(*reinterpret_cast<void***>(this))[0x164 / 4](this, *p);
    }
    RWS::CMsg msg(iMsgStartMatch, 0);
    RWS::SendMsg(msg);
}

// retail 8238D100 (scalar deleting destructor): unlinks the two messages the constructor 8238CF70 links.
cSphereGame::~cSphereGame()
{
    UnLinkMsg(iMsgSpherePicked);
    iMsgSpherePicked.~CEventId();
    UnLinkMsg(iMsgPlayerDied);
    iMsgPlayerDied.~CEventId();
}

// retail 8238D1C8 (secondary vtable 820A099C slot +0x14)
void cSphereGame::HandleEvents(RWS::CMsg& msg)
{
    cGameManager::HandleEvents(msg);
    if (msg.Id == iMsgSpherePicked.pEventId)
    {
        GOM::FindObjectByUniqueID(*static_cast<int*>(msg.pData), *g_pClass_cCharacter);
    }
}

void cSphereGame::InitGameTimer() // retail 8238D220
{
    m_pGameTimer = new(eMem_Game, __FILE__, 135) cSphereGameTimer;
    m_nGameTimerSize = sizeof(cSphereGameTimer);
    wcscpy(m_szPageName, L"SphereGame");
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings != 0)
    {
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    else
    {
        m_pGameTimer->m_nUnknown14 = 10000;
        m_pGameTimer->m_nUnknown18 = 1200000;
        m_pGameTimer->m_nUnknown1C = 15000;
    }
    m_pGameTimer->m_nState = 0;
    m_bFlag1DB = true;
}

// retail 8238CD98 (vtable +0x138; the same body as cStarGame's, folded by the linker)
void cSphereGame::Virtual_138(cNonGameBase* pObject)
{
    cEventHandlerSlotView* pHandler = reinterpret_cast<cEventHandlerSlotView*>(reinterpret_cast<char*>(pObject) + 0x18);
    if (pHandler->Virtual_08())
    {
        int nUniqueID = pHandler->RetUniqueID();
        RWS::CMsg msg(iMsgPlayerDied, 0);
        msg.pData = &nUniqueID;
        msg.nDataSize = 4;
        msg.bSendNetworked = 1;
        msg.nNetCommID = 0;
        RWS::SendMsg(msg);
    }
}

extern cNonGameBase* sub_8238CF70(void* pMem, GOM::cObjectPrototype* pProto); // retail 8238CF70 (prototype constructor, unmodelled)

// retail 82387D18 (no .pdata): constructs the object in place from the prototype; null when no memory was given.
cNonGameBase* cSphereGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    if (pMem)
        return sub_8238CF70(pMem, pProto);
    return 0;
}

extern int g_nStrcmpMatch_8306F504;        // retail 8306F504 (compared against the inline strcmp difference)
extern unsigned int g_nTraitType_830A771C; // retail 830A771C

// retail 8238D4A0 (PROVISIONAL name; vtable 820A0964 = slot +0x14C, cGameManager's no-op is 82299000): when an entity
// with the prop trait is added, files it in the first free m_Entries slot if its prototype name is one of the four
// sphere props (PROP_SphereRed/Green/Blue/Yellow).
void cSphereGame_RegisterSphere_8238D4A0(cSphereGame* pThis, char* pEntity)
{
    char* pTrait = pEntity + 0x34;
    typedef unsigned char (*tHasTrait)(void*, unsigned int);
    if (!(*(tHasTrait**)pTrait)[1](pTrait, g_nTraitType_830A771C))
        return;
    typedef const char* (*tGetName)(void*);
    char* pProto = *(char**)(pEntity + 0x98);
    const char* pName = pProto ? *(const char**)(pProto + 0x34) : (*(tGetName**)pEntity)[0x2C / 4](pEntity);
    if (strcmp(pName, "PROP_SphereRed") == g_nStrcmpMatch_8306F504)
    {
        for (int i = 0; i < 11; i++)
        {
            if (pThis->m_Entries[i].m_nUnknown0 == 0)
            {
                pThis->m_Entries[i].m_nUnknown0 = (int)pEntity;
                break;
            }
        }
    }
    pProto = *(char**)(pEntity + 0x98);
    pName = pProto ? *(const char**)(pProto + 0x34) : (*(tGetName**)pEntity)[0x2C / 4](pEntity);
    if (strcmp(pName, "PROP_SphereGreen") == g_nStrcmpMatch_8306F504)
    {
        for (int i = 0; i < 11; i++)
        {
            if (pThis->m_Entries[i].m_nUnknown0 == 0)
            {
                pThis->m_Entries[i].m_nUnknown0 = (int)pEntity;
                break;
            }
        }
    }
    pProto = *(char**)(pEntity + 0x98);
    pName = pProto ? *(const char**)(pProto + 0x34) : (*(tGetName**)pEntity)[0x2C / 4](pEntity);
    if (strcmp(pName, "PROP_SphereBlue") == g_nStrcmpMatch_8306F504)
    {
        for (int i = 0; i < 11; i++)
        {
            if (pThis->m_Entries[i].m_nUnknown0 == 0)
            {
                pThis->m_Entries[i].m_nUnknown0 = (int)pEntity;
                break;
            }
        }
    }
    pProto = *(char**)(pEntity + 0x98);
    pName = pProto ? *(const char**)(pProto + 0x34) : (*(tGetName**)pEntity)[0x2C / 4](pEntity);
    if (strcmp(pName, "PROP_SphereYellow") == g_nStrcmpMatch_8306F504)
    {
        for (int i = 0; i < 11; i++)
        {
            if (pThis->m_Entries[i].m_nUnknown0 == 0)
            {
                pThis->m_Entries[i].m_nUnknown0 = (int)pEntity;
                break;
            }
        }
    }
}

extern void sub_8238D100(void* pThis, unsigned nFlags); // retail 8238D100 (cSphereGame scalar deleting destructor)

// retail 82390AF8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cSphereGame_Slot0_82390AF8(char* pThis, unsigned nFlags)
{
    sub_8238D100(pThis - 0x20, nFlags);
}

// retail 82390B18 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cSphereGame_Slot0_82390B18(char* pThis, unsigned nFlags)
{
    sub_8238D100(pThis - 0x40, nFlags);
}

// retail 82390B78 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void cSphereGame_Slot0_82390B78(char* pThis, unsigned nFlags)
{
    sub_8238D100(pThis - 0x100, nFlags);
}

// retail 82390BA8 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cSphereGame::IsA
bool cSphereGame_IsA_82390BA8(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cSphereGame*>(pThis - 0xCC)->cSphereGame::IsA(testClass);
}

// retail 82390BB8 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cSphereGame::RetClass
const Fun_Runtime::cClass& cSphereGame_RetClass_82390BB8(char* pThis)
{
    return reinterpret_cast<const cSphereGame*>(pThis - 0xCC)->cSphereGame::RetClass();
}

// retail 82390C78 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cSphereGame_Slot0_82390C78(char* pThis, unsigned nFlags)
{
    sub_8238D100(pThis - 0x18, nFlags);
}

#include "gamemanager/cGameManager.h"

extern char* g_pUnknown82DE2674;

// retail 8238DE98 (PROVISIONAL name; vtable 820A099C slot 25): writes the timer state, then four byte values of the two players' records.
void cSphereGame_Slot25_8238DE98(char* pThis)
{
    *(int*)(pThis + 4) = 0;
    ((cGameTimer*)pThis)->cGameTimer::Virtual_08();
    char* pGame = g_pUnknown82DE2674;
    char* pFirst = *(char**)(pGame + 0x2C4);
    char c = (char)*(int*)(pFirst + 0xB4);
    **(char**)(pThis + 8) = *(volatile char*)&c;
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    c = (char)*(int*)(pFirst + 0xA0);
    **(char**)(pThis + 8) = *(volatile char*)&c;
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    char* pSecond = *(char**)(pGame + 0x2C0);
    c = (char)*(int*)(pSecond + 0xB4);
    **(char**)(pThis + 8) = *(volatile char*)&c;
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    c = (char)*(int*)(pSecond + 0xA0);
    **(char**)(pThis + 8) = *(volatile char*)&c;
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
}

#include <string.h>

extern void sub_8238E750(void* pZone, unsigned int nState); // retail 8238E750

// retail 8238DF88 (PROVISIONAL name; vtable 820A099C slot 24): reads back what slot 25 wrote.
void cSphereGame_Slot24_8238DF88(char* pThis)
{
    *(int*)(pThis + 4) = 0;
    ((cGameTimer*)pThis)->cGameTimer::Virtual_04();
    char* pGame = g_pUnknown82DE2674;
    char* pFirst = *(char**)(pGame + 0x2C4);
    unsigned char c;
    memcpy(&c, *(char**)(pThis + 8), 1);
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    sub_8238E750(pFirst, c);
    memcpy(&c, *(char**)(pThis + 8), 1);
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    *(int*)(pFirst + 0xA0) = c;
    char* pSecond = *(char**)(pGame + 0x2C0);
    memcpy(&c, *(char**)(pThis + 8), 1);
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    sub_8238E750(pSecond, c);
    memcpy(&c, *(char**)(pThis + 8), 1);
    ++*(char**)(pThis + 8);
    ++*(int*)(pThis + 4);
    *(int*)(pSecond + 0xA0) = c;
}
