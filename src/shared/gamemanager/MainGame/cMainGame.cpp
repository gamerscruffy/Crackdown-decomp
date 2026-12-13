// z:\rtw\depts\prog\libraries\shared\gamemanager\MainGame\cMainGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cMainGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cMainGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 32) Fun_Runtime::cClass(257, "cMainGame", 0x2C0);
    return s_pClass;
}

// retail 82B207A8: static initialiser caching the class descriptor in 830710F8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cMainGame = cMainGame::StaticCreateClass();

// retail 82B20838: static initialiser registering the class with the RWS class factory (object 830710FD).
RWS_REGISTERCLASS_FN(cMainGame, cMainGame::MakePrototype, 0x2C0);

// retail 82B20888: static initialiser registering the class's spawn function with the GOM (object 830710FE).
GOM_REGISTER_SPAWNABLE(cMainGame);

// retail 82B207D0: cMainGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cMainGame_cGameManager(*cMainGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 8238F680
cNonGameBase* cMainGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cMainGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

cMainGame::~cMainGame() // retail 8238F7C8
{
}
