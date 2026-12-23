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
