// z:\rtw\depts\prog\libraries\shared\gamemanager\cDeathMatch.cpp (only the header's prototype factory so far)
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "rws/classfactory.h"
#include "cDeathMatch.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "gameobjectmanager/GOMManager.h"

Fun_Runtime::cClass* cDeathMatch::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 34) Fun_Runtime::cClass(259, "cDeathMatch", 0x2C0);
    return s_pClass;
}

// retail 82B1FD70: static initialiser caching the class descriptor in 830710A8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cDeathMatch = cDeathMatch::StaticCreateClass();

// retail 82B1FE00: static initialiser registering the class with the RWS class factory (object 830710AC).
RWS_REGISTERCLASS_FN(cDeathMatch, cDeathMatch::MakePrototype, 0x2C0);

// retail 82B1FE50: static initialiser registering the class's spawn function with the GOM (object 830710AD).
GOM_REGISTER_SPAWNABLE(cDeathMatch);

// retail 82B1FD98: cDeathMatch inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cDeathMatch_cGameManager(*cDeathMatch::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 823875C0 (no .pdata)
const Fun_Runtime::cClass& cDeathMatch::RetClass() const
{
    return *g_pClass_cDeathMatch;
}

// retail 823875D0 (no .pdata)
bool cDeathMatch::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cDeathMatch->IsA(testClass);
}

// retail 823876C0 (no .pdata)
const char* cDeathMatch::RetName() const
{
    return "cDeathMatch";
}

// retail 823876D0
cNonGameBase* cDeathMatch::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cDeathMatch(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

cDeathMatch::~cDeathMatch() // retail 8238BCD0
{
}

void cDeathMatch::HandleEvents(RWS::CMsg& msg) // retail 8238BD78 (tail-calls the base)
{
    cGameManager::HandleEvents(msg);
}

void cDeathMatch::InitGameTimer() // retail 8238BD80
{
    cDeathMatchTimer* pTimer = new(eMem_Game, __FILE__, 72) cDeathMatchTimer;
    m_pGameTimer = pTimer;
    m_nGameTimerSize = sizeof(cDeathMatchTimer);
    wcscpy(m_szPageName, L"Deathmatch");
    static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown28 = 0x20;
    static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown2A = 0;
    const int* pSettings = g_pUnknown82DE27E4->m_pUnknown408;
    if (pSettings == 0)
    {
        static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown24 = 10;
        m_pGameTimer->m_nUnknown14 = 20000;
        m_pGameTimer->m_nUnknown18 = 600000;
        m_pGameTimer->m_nUnknown1C = 20000;
    }
    else
    {
        static_cast<cDeathMatchTimer*>(m_pGameTimer)->m_nUnknown24 = pSettings[3];
        m_pGameTimer->m_nUnknown14 = pSettings[0];
        m_pGameTimer->m_nUnknown18 = pSettings[2];
        m_pGameTimer->m_nUnknown1C = pSettings[1];
    }
    m_pGameTimer->m_nState = 0;
}

extern Fun_Runtime::cClass* g_pClass_830A33AC; // retail 830A33AC (PROVISIONAL name: the class FindObjectByUniqueID is asked for)

// retail 8238BF88 (cDeathMatchTimer vtable 820A0058 +0x04): the base reads the state back, then the +0x48 id and the
// 15-character name of that object (copied to +0x28) follow.
void cDeathMatchTimer::Virtual_04()
{
    m_nUnknown04 = 0;
    cGameTimer::Virtual_04();
    const unsigned char* pBuffer = (const unsigned char*)m_nUnknown08;
    ((unsigned char*)this)[0x48] = pBuffer[0];
    ((unsigned char*)this)[0x49] = pBuffer[1];
    ((unsigned char*)this)[0x4A] = pBuffer[2];
    ((unsigned char*)this)[0x4B] = pBuffer[3];
    m_nUnknown08 += 4;
    m_nUnknown04 += 4;
    cNonGameBase* pObject = GOM::FindObjectByUniqueID(m_nUnknown48, *g_pClass_830A33AC);
    if (pObject != 0)
    {
        void** pSub = (void**)((char*)pObject + 0x20);
        const char* pName = ((const char* (*)(void*))(*(void***)pSub)[0x10 / 4])(pSub);
        Fun_Runtime::cString sName(pName);
        wcsncpy((wchar_t*)((char*)this + 0x28), sName.c_str(), 0xF);
        *(short*)((char*)this + 0x46) = 0;
    }
}

extern void sub_8238BCD0(void* pThis, unsigned nFlags); // retail 8238BCD0 (cDeathMatch scalar deleting destructor)

// retail 82390B00 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cDeathMatch_Slot0_82390B00(char* pThis, unsigned nFlags)
{
    sub_8238BCD0(pThis - 0x20, nFlags);
}

// retail 82390B28 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cDeathMatch_Slot0_82390B28(char* pThis, unsigned nFlags)
{
    sub_8238BCD0(pThis - 0x40, nFlags);
}

// retail 82390B88 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void cDeathMatch_Slot0_82390B88(char* pThis, unsigned nFlags)
{
    sub_8238BCD0(pThis - 0x100, nFlags);
}

// retail 82390BD8 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cDeathMatch::IsA
bool cDeathMatch_IsA_82390BD8(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cDeathMatch*>(pThis - 0xCC)->cDeathMatch::IsA(testClass);
}

// retail 82390BE0 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cDeathMatch::RetClass
const Fun_Runtime::cClass& cDeathMatch_RetClass_82390BE0(char* pThis)
{
    return reinterpret_cast<const cDeathMatch*>(pThis - 0xCC)->cDeathMatch::RetClass();
}

// retail 82390C80 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cDeathMatch_Slot0_82390C80(char* pThis, unsigned nFlags)
{
    sub_8238BCD0(pThis - 0x18, nFlags);
}
