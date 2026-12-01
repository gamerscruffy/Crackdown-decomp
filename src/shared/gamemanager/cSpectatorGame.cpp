// z:\rtw\depts\prog\libraries\shared\gamemanager\cSpectatorGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cSpectatorGame.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cSpectatorGame::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 32) Fun_Runtime::cClass(261, "cSpectatorGame", 0x2C0);
    return s_pClass;
}

// retail 82B200C0: static initialiser caching the class descriptor in 830710BC (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cSpectatorGame = cSpectatorGame::RetClass();

// retail 82B20150: static initialiser registering the class with the RWS class factory (object 830710C0).
RWS_REGISTERCLASS_FN(cSpectatorGame, cSpectatorGame::MakePrototype, 0x2C0);

// retail 82B201A0: static initialiser registering the class's spawn function with the GOM (object 830710C1).
GOM_REGISTER_SPAWNABLE(cSpectatorGame);

class cGameManager
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 82388120
};

// retail 82B200E8: cSpectatorGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cSpectatorGame_cGameManager(*cSpectatorGame::RetClass(), *cGameManager::RetClass());
