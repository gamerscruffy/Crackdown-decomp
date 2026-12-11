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
