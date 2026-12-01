// z:\rtw\depts\prog\libraries\shared\gamemanager\cDeathMatch.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cDeathMatch.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cDeathMatch::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 34) Fun_Runtime::cClass(259, "cDeathMatch", 0x2C0);
    return s_pClass;
}

// retail 82B1FD70: static initialiser caching the class descriptor in 830710A8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cDeathMatch = cDeathMatch::RetClass();

// retail 82B1FE00: static initialiser registering the class with the RWS class factory (object 830710AC).
RWS_REGISTERCLASS_FN(cDeathMatch, cDeathMatch::MakePrototype, 0x2C0);

// retail 82B1FE50: static initialiser registering the class's spawn function with the GOM (object 830710AD).
GOM_REGISTER_SPAWNABLE(cDeathMatch);
