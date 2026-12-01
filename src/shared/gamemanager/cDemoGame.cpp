// z:\rtw\depts\prog\libraries\shared\gamemanager\cDemoGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cDemoGame.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cDemoGame::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 32) Fun_Runtime::cClass(260, "cDemoGame", 0x2D0);
    return s_pClass;
}

// retail 82B1FEA8: static initialiser caching the class descriptor in 830710B0 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cDemoGame = cDemoGame::RetClass();

// retail 82B1FF38: static initialiser registering the class with the RWS class factory (object 830710AF).
RWS_REGISTERCLASS_FN(cDemoGame, cDemoGame::MakePrototype, 0x2D0);

// retail 82B1FF88: static initialiser registering the class's spawn function with the GOM (object 830710B4).
GOM_REGISTER_SPAWNABLE(cDemoGame);

class cGameManager
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 82388120
};

// retail 82B1FED0: cDemoGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cDemoGame_cGameManager(*cDemoGame::RetClass(), *cGameManager::RetClass());
