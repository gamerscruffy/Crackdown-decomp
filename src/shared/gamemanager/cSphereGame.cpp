// z:\rtw\depts\prog\libraries\shared\gamemanager\cSphereGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cSphereGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cSphereGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 41) Fun_Runtime::cClass(263, "cSphereGame", 0x380);
    return s_pClass;
}

// retail 82B20360: static initialiser caching the class descriptor in 830710E4 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cSphereGame = cSphereGame::StaticCreateClass();

// retail 82B203F0: static initialiser registering the class with the RWS class factory (object 830710DA).
RWS_REGISTERCLASS_FN(cSphereGame, cSphereGame::MakePrototype, 0x380);

// retail 82B20440: static initialiser registering the class's spawn function with the GOM (object 830710DB).
GOM_REGISTER_SPAWNABLE(cSphereGame);

// retail 82B20388: cSphereGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cSphereGame_cGameManager(*cSphereGame::StaticCreateClass(), *cGameManager::StaticCreateClass());
