// z:\rtw\depts\prog\libraries\shared\gamemanager\TimeTrial\cTimeTrialGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cTimeTrialGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cTimeTrialGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 30) Fun_Runtime::cClass(258, "cTimeTrialGame", 0x2E0);
    return s_pClass;
}

// retail 82B208E0: static initialiser caching the class descriptor in 83071100 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cTimeTrialGame = cTimeTrialGame::StaticCreateClass();

// retail 82B20970: static initialiser registering the class with the RWS class factory (object 83071104).
RWS_REGISTERCLASS_FN(cTimeTrialGame, cTimeTrialGame::MakePrototype, 0x2E0);

// retail 82B209C0: static initialiser registering the class's spawn function with the GOM (object 83071105).
GOM_REGISTER_SPAWNABLE(cTimeTrialGame);

// retail 82B20908: cTimeTrialGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cTimeTrialGame_cGameManager(*cTimeTrialGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

cTimeTrialGame::~cTimeTrialGame() // retail 8238FCC8
{
}

// retail 8238FB10
cNonGameBase* cTimeTrialGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cTimeTrialGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}
