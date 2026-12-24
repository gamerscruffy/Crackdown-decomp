// z:\rtw\depts\prog\libraries\shared\gamemanager\cSpectatorGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cSpectatorGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cSpectatorGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 32) Fun_Runtime::cClass(261, "cSpectatorGame", 0x2C0);
    return s_pClass;
}

// retail 82B200C0: static initialiser caching the class descriptor in 830710BC (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cSpectatorGame = cSpectatorGame::StaticCreateClass();

// retail 82B20150: static initialiser registering the class with the RWS class factory (object 830710C0).
RWS_REGISTERCLASS_FN(cSpectatorGame, cSpectatorGame::MakePrototype, 0x2C0);

// retail 82B201A0: static initialiser registering the class's spawn function with the GOM (object 830710C1).
GOM_REGISTER_SPAWNABLE(cSpectatorGame);

// retail 82B200E8: cSpectatorGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cSpectatorGame_cGameManager(*cSpectatorGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387770 (no .pdata)
const Fun_Runtime::cClass& cSpectatorGame::RetClass() const
{
    return *g_pClass_cSpectatorGame;
}

// retail 82387780 (no .pdata)
bool cSpectatorGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cSpectatorGame->IsA(testClass);
}

// retail 82387870 (no .pdata)
const char* cSpectatorGame::RetName() const
{
    return "cSpectatorGame";
}

// retail 82387880
cNonGameBase* cSpectatorGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cSpectatorGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

cSpectatorGame::~cSpectatorGame() // retail 8238CA28
{
}
