// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.cpp
#include "rws/classfactory.h"
#include "cJammerGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cJammerGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 44) Fun_Runtime::cClass(264, "cJammerGame", 0x2D0);
    return s_pClass;
}

// retail 8238D9B8 (vtable +0x18). The base Term already deleted the game timer; this repeats it.
Fun_Runtime::RetVal cJammerGame::Term()
{
    cGameManager::Term();
    if (m_pObject2C4)
    {
        m_pObject2C4->Term();
        delete m_pObject2C4;
    }
    if (m_pObject2C0)
    {
        m_pObject2C0->Term();
        delete m_pObject2C0;
    }
    if (m_pGameTimer)
    {
        delete m_pGameTimer;
        m_pGameTimer = 0;
    }
    return Fun_Runtime::Ret_OK;
}

// retail 8238DCE8 (vtable +0x10C)
void cJammerGame::Virtual_10C()
{
    *(reinterpret_cast<unsigned char*>(this) + 0x1DB) = 1;
    cGameManager::Virtual_10C();
}

extern void* g_pUnknown82DE267C;                 // retail 82DE267C (object manager instance)
extern Fun_Runtime::cClass* g_pClass_cCharacter; // retail 82E523F0 (cCharacter.cpp)
extern char* sub_8213BD68(void* pMgr, Fun_Runtime::cClass* pClass); // returns object with vector begin at +4, end at +8

// retail 8238DBA8 (vtable +0x118): resets the match state and both owned objects, then runs Virtual_164 for every character.
void cJammerGame::Virtual_118()
{
    if (m_pObject2C4 != 0 && m_pObject2C0 != 0)
    {
        m_pGameTimer->m_nState = 1;
        m_pGameTimer->m_nUnknown20 = 0;
        int* pObject = reinterpret_cast<int*>(m_pObject2C4);
        pObject[0x9C / 4] = 0;
        pObject[0xA0 / 4] = 0;
        pObject[0xA4 / 4] = 0;
        pObject[0xB4 / 4] = 0;
        pObject = reinterpret_cast<int*>(m_pObject2C0);
        pObject[0x9C / 4] = 0;
        pObject[0xA0 / 4] = 0;
        pObject[0xA4 / 4] = 0;
        pObject[0xB4 / 4] = 0;
        g_pUnknown82DE27E4->m_nUnknown416 = 0;
        g_pUnknown82DE27E4->m_nUnknown417 = 0;
        char* pList = sub_8213BD68(g_pUnknown82DE267C, g_pClass_cCharacter);
        typedef void (*tVirtual164)(cJammerGame*, int);
        for (int* p = *reinterpret_cast<int**>(pList + 4); *reinterpret_cast<int**>(pList + 8) != p; ++p)
        {
            reinterpret_cast<tVirtual164*>(*reinterpret_cast<void***>(this))[0x164 / 4](this, *p);
        }
        RWS::CMsg msg(iMsgStartMatch, 0);
        RWS::SendMsg(msg);
    }
}

// retail 82B20498: static initialiser caching the class descriptor in 830710E8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cJammerGame = cJammerGame::StaticCreateClass();

// retail 82B20528: static initialiser registering the class with the RWS class factory (object 830710ED).
RWS_REGISTERCLASS_FN(cJammerGame, cJammerGame::MakePrototype, 0x2D0);

// retail 82B20578: static initialiser registering the class's spawn function with the GOM (object 830710EE).
GOM_REGISTER_SPAWNABLE(cJammerGame);

// retail 82B204C0: cJammerGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cJammerGame_cGameManager(*cJammerGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387D38 (no .pdata)
const Fun_Runtime::cClass& cJammerGame::RetClass() const
{
    return *g_pClass_cJammerGame;
}

// retail 82387D48 (no .pdata)
bool cJammerGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cJammerGame->IsA(testClass);
}

// retail 82387E38 (no .pdata)
const char* cJammerGame::RetName() const
{
    return "cJammerGame";
}

// retail 82387E48
cNonGameBase* cJammerGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cJammerGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

void cJammerGame::InitGameTimer() // retail 8238DA90
{
    m_pGameTimer = new(eMem_Game, __FILE__, 140) cJammerGameTimer;
    m_nGameTimerSize = sizeof(cJammerGameTimer);
    wcscpy(m_szPageName, L"JammerGame");
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings == 0)
    {
        m_pGameTimer->m_nUnknown14 = 10000;
        m_pGameTimer->m_nUnknown18 = 1200000;
        m_pGameTimer->m_nUnknown1C = 7000;
    }
    else
    {
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    m_pGameTimer->m_nState = 0;
    m_bFlag1DB = true;
}

// retail 8238D8F0 (scalar deleting destructor): unlinks the message the constructor links.
cJammerGame::~cJammerGame()
{
    UnLinkMsg(iMsgPlayerDied);
    iMsgPlayerDied.~CEventId();
}

// retail 82390C60 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cJammerGame::IsA
bool cJammerGame_IsA_82390C60(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cJammerGame*>(pThis - 0xCC)->cJammerGame::IsA(testClass);
}

// retail 82390C70 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cJammerGame::RetClass
const Fun_Runtime::cClass& cJammerGame_RetClass_82390C70(char* pThis)
{
    return reinterpret_cast<const cJammerGame*>(pThis - 0xCC)->cJammerGame::RetClass();
}

extern void sub_8238D8F0(void* pThis, unsigned nFlags); // retail 8238D8F0 (cJammerGame scalar deleting destructor)

// retail 82390B70 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cJammerGame_Slot0_82390B70(char* pThis, unsigned nFlags)
{
    sub_8238D8F0(pThis - 0x18, nFlags);
}

// retail 82390BF8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cJammerGame_Slot0_82390BF8(char* pThis, unsigned nFlags)
{
    sub_8238D8F0(pThis - 0x20, nFlags);
}

// retail 82390C10 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cJammerGame_Slot0_82390C10(char* pThis, unsigned nFlags)
{
    sub_8238D8F0(pThis - 0x40, nFlags);
}

// retail 82390C58 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void cJammerGame_Slot0_82390C58(char* pThis, unsigned nFlags)
{
    sub_8238D8F0(pThis - 0x100, nFlags);
}
