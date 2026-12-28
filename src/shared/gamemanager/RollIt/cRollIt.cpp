// z:\rtw\depts\prog\libraries\shared\gamemanager\RollIt\cRollIt.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cRollIt.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cRollIt::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 41) Fun_Runtime::cClass(265, "cRollIt", 0x2D0);
    return s_pClass;
}

// retail 82B20620: static initialiser caching the class descriptor in 830710F0 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cRollIt = cRollIt::StaticCreateClass();

// retail 82B206B0: static initialiser registering the class with the RWS class factory (object 830710F5).
RWS_REGISTERCLASS_FN(cRollIt, cRollIt::MakePrototype, 0x2D0);

// retail 82B20700: static initialiser registering the class's spawn function with the GOM (object 830710F6).
GOM_REGISTER_SPAWNABLE(cRollIt);

// retail 82B20648: cRollIt inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cRollIt_cGameManager(*cRollIt::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387F28 (no .pdata)
const Fun_Runtime::cClass& cRollIt::RetClass() const
{
    return *g_pClass_cRollIt;
}

// retail 82387F38 (no .pdata)
bool cRollIt::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cRollIt->IsA(testClass);
}

// retail 82388028 (no .pdata)
const char* cRollIt::RetName() const
{
    return "cRollIt";
}

// retail 82388038
cNonGameBase* cRollIt::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cRollIt(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

void cRollIt::InitGameTimer() // retail 8238E9F0
{
    m_pGameTimer = new(eMem_Game, __FILE__, 77) cRollItTimer;
    m_nGameTimerSize = sizeof(cRollItTimer);
    wcscpy(m_szPageName, L"RollIt");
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
        m_pGameTimer->m_nUnknown1C = 7000;
    }
    m_pGameTimer->m_nState = 0;
    m_bFlag1DB = true;
}

extern int g_nStrcmpMatch_8306F504;   // retail 8306F504 (compared against the inline strcmp difference)
extern unsigned int g_nTraitType_830A771C; // retail 830A771C

// retail 8238EB08 (PROVISIONAL name): when an entity with the slammer trait is added, remembers it as the red (+0x2C4)
// or blue (+0x2C8) slammer by its prototype name.
void cRollIt_RegisterSlammer_8238EB08(cRollIt* pThis, char* pEntity)
{
    char* pTrait = pEntity + 0x34;
    typedef unsigned char (*tHasTrait)(void*, unsigned int);
    if (!(*(tHasTrait**)pTrait)[1](pTrait, g_nTraitType_830A771C))
        return;
    typedef const char* (*tGetName)(void*);
    char* pProto = *(char**)(pEntity + 0x98);
    const char* pName = pProto ? *(const char**)(pProto + 0x34) : (*(tGetName**)pEntity)[0x2C / 4](pEntity);
    if (strcmp(pName, "PROP_RedSlammer") == g_nStrcmpMatch_8306F504)
        pThis->m_nUnknown2C4 = (int)pEntity;
    pProto = *(char**)(pEntity + 0x98);
    pName = pProto ? *(const char**)(pProto + 0x34) : (*(tGetName**)pEntity)[0x2C / 4](pEntity);
    if (strcmp(pName, "PROP_BlueSlammer") == g_nStrcmpMatch_8306F504)
        pThis->m_nUnknown2C8 = (int)pEntity;
}

// retail 8238E928 (scalar deleting destructor): unlinks the message the constructor links.
cRollIt::~cRollIt()
{
    UnLinkMsg(iMsgPlayerDied);
    iMsgPlayerDied.~CEventId();
}

// retail 8238F4A8 (cRollItTimer vtable 820A0C30 +0x08): the base writes the timer state, then one more byte (the game's
// +0x2C0 object's +0xA4 value) goes to the buffer.
void cRollItTimer::Virtual_08()
{
    m_nUnknown04 = 0;
    cGameTimer::Virtual_08();
    char* pObject = *(char**)((char*)cGameManager::ms_pInstance + 0x2C0);
    unsigned char nByte = (unsigned char)*(unsigned int*)(pObject + 0xA4);
    *(unsigned char*)m_nUnknown08 = nByte;
    m_nUnknown08++;
    m_nUnknown04++;
}

// retail 8238F510 (cRollItTimer vtable 820A0C30 +0x04): the base reads the timer state back, then one more byte from the
// buffer goes to the game's +0x2C0 object.
void cRollItTimer::Virtual_04()
{
    m_nUnknown04 = 0;
    cGameTimer::Virtual_04();
    char* pObject = *(char**)((char*)cGameManager::ms_pInstance + 0x2C0);
    unsigned char nByte = *(unsigned char*)m_nUnknown08;
    m_nUnknown08++;
    m_nUnknown04++;
    *(unsigned int*)(pObject + 0xA4) = nByte;
}

// retail 82390C98 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cRollIt::IsA
bool cRollIt_IsA_82390C98(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cRollIt*>(pThis - 0xCC)->cRollIt::IsA(testClass);
}

// retail 82390CB0 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cRollIt::RetClass
const Fun_Runtime::cClass& cRollIt_RetClass_82390CB0(char* pThis)
{
    return reinterpret_cast<const cRollIt*>(pThis - 0xCC)->cRollIt::RetClass();
}

extern void sub_8238E928(void* pThis, unsigned nFlags); // retail 8238E928 (cRollIt scalar deleting destructor)

// retail 82390B08 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void cRollIt_Slot0_82390B08(char* pThis, unsigned nFlags)
{
    sub_8238E928(pThis - 0x100, nFlags);
}

// retail 82390C28 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cRollIt_Slot0_82390C28(char* pThis, unsigned nFlags)
{
    sub_8238E928(pThis - 0x18, nFlags);
}

// retail 82390C90 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cRollIt_Slot0_82390C90(char* pThis, unsigned nFlags)
{
    sub_8238E928(pThis - 0x20, nFlags);
}

// retail 82390CA0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cRollIt_Slot0_82390CA0(char* pThis, unsigned nFlags)
{
    sub_8238E928(pThis - 0x40, nFlags);
}

extern int g_831A4680; // retail 831A4680 (message id)

// PROVISIONAL view of the value returned by the interface at +0x20 of the objects held at +0x2AC/+0x2B0 (vtable slot 3).
struct sRollItTemp
{
    int m_Unknown[4];
};
struct sRollItInterface
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual sRollItTemp Slot3();
};

// retail 8238ED78 (vtable 820A0E14 slot 5)
void cRollIt::HandleEvents(RWS::CMsg& msg)
{
    cGameManager::HandleEvents(msg);
    if (*(int*)&msg == g_831A4680)
    {
        char* pThis = (char*)this;
        unsigned int nFirst = *(unsigned int*)(pThis + 0x2AC);
        if (nFirst != 0)
            ((sRollItInterface*)(nFirst + 0x20))->Slot3();
        unsigned int nSecond = *(unsigned int*)(pThis + 0x2B0);
        if (nSecond != 0)
            ((sRollItInterface*)(nSecond + 0x20))->Slot3();
    }
}

extern void* g_pUnknown82DE267C; // retail 82DE267C (object manager instance)
extern char* sub_8213BD68(void* pMgr, Fun_Runtime::cClass* pClass); // returns object with vector begin at +4, end at +8
extern Fun_Runtime::cClass* g_pClass_cCharacter; // retail 82E523F0
extern char* g_82DE27E4;         // retail 82DE27E4

// retail 8238EC38 (vtable +0x118): resets the player-tracking state, runs Virtual_164 for every character, starts the match.
void cRollIt::Virtual_118()
{
    char* pThis = reinterpret_cast<char*>(this);
    typedef unsigned char (*tCanStart)(char*);
    if (!(*reinterpret_cast<tCanStart**>(pThis + 0x18))[2](pThis + 0x18))
        return;
    char* pState = *reinterpret_cast<char**>(pThis + 0x2C0);
    if (pState == 0)
        return;
    *(int*)(pState + 0xA8) = 0;
    *(pState + 0x74) = 0;
    *(pState + 0x75) = 0;
    *(int*)(pState + 0xA4) = *(int*)(pState + 0x98);
    m_pGameTimer->m_nState = 1;
    m_pGameTimer->m_nUnknown20 = 0;
    char* pGlobal = g_82DE27E4;
    pGlobal[0x416] = 0;
    pGlobal[0x417] = 0;
    char* pList = sub_8213BD68(g_pUnknown82DE267C, g_pClass_cCharacter);
    typedef void (*tVirtual164)(cRollIt*, int);
    for (int* p = *reinterpret_cast<int**>(pList + 4); *reinterpret_cast<int**>(pList + 8) != p; ++p)
    {
        reinterpret_cast<tVirtual164*>(*reinterpret_cast<void***>(this))[0x164 / 4](this, *p);
    }
    RWS::CMsg msg(iMsgStartMatch, 0);
    RWS::SendMsg(msg);
}
