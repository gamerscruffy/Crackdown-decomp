// z:\rtw\depts\prog\libraries\shared\gamemanager\cStarGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cStarGame.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cStarGame::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 39) Fun_Runtime::cClass(262, "cStarGame", 0x2C0);
    return s_pClass;
}

// retail 82B20218: static initialiser caching the class descriptor in 830710D4 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cStarGame = cStarGame::RetClass();

// retail 82B202A8: static initialiser registering the class with the RWS class factory (object 830710C3).
RWS_REGISTERCLASS_FN(cStarGame, cStarGame::MakePrototype, 0x2C0);

// retail 82B202F8: static initialiser registering the class's spawn function with the GOM (object 830710D8).
GOM_REGISTER_SPAWNABLE(cStarGame);

class cGameManager
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 82388120
};

// retail 82B20240: cStarGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cStarGame_cGameManager(*cStarGame::RetClass(), *cGameManager::RetClass());
