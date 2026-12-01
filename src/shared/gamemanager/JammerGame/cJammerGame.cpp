// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cJammerGame.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cJammerGame::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 44) Fun_Runtime::cClass(264, "cJammerGame", 0x2D0);
    return s_pClass;
}

// retail 82B20498: static initialiser caching the class descriptor in 830710E8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cJammerGame = cJammerGame::RetClass();

// retail 82B20528: static initialiser registering the class with the RWS class factory (object 830710ED).
RWS_REGISTERCLASS_FN(cJammerGame, cJammerGame::MakePrototype, 0x2D0);

// retail 82B20578: static initialiser registering the class's spawn function with the GOM (object 830710EE).
GOM_REGISTER_SPAWNABLE(cJammerGame);

class cGameManager
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 82388120
};

// retail 82B204C0: cJammerGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cJammerGame_cGameManager(*cJammerGame::RetClass(), *cGameManager::RetClass());
