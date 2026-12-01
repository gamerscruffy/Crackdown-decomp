// z:\rtw\depts\prog\libraries\shared\gamemanager\cPlayerStart.cpp (only the header's factory so far)
#include "rws/classfactory.h"
#include "cPlayerStart.h"

Fun_Runtime::cClass* cPlayerStart::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 25) Fun_Runtime::cClass(1593, "cPlayerStart", 0x90);
    return s_pClass;
}

// retail 82B1FFE0: static initialiser caching the class descriptor in 830710B8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cPlayerStart = cPlayerStart::RetClass();

// retail 82B20070: static initialiser registering the class with the RWS class factory (object 830710B6).
RWS_REGISTERCLASS(cPlayerStart, 0x90);

class cGameBase
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 82394B70
};

// retail 82B20008: cPlayerStart inherits cGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cPlayerStart_cGameBase(*cPlayerStart::RetClass(), *cGameBase::RetClass());
