// PROVISIONAL: per-class script method exposure virtuals (vtable +4 of the script-exposed classes). The target classes
// are not known yet; each is a stand-in declaring only the exposed method.
#include "script/cScriptMethodTable.h"
#include "fundamental/Memory.h"

template <class C>
static __forceinline sScriptMethod* CreateMethod(const char* pName, void (C::*pMethod)())
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sScriptMethod(pName, pMethod);
}

struct cExposedTarget_821E3780 { void RetEntity(); }; // retail 821E3780

// retail 821655E8 (vtable 8207CA10 +4)
void ExposeMethods_821655E8(cScriptMethodTable* pTable)
{
    sScriptMethod* pMethod = CreateMethod("RetEntity", &cExposedTarget_821E3780::RetEntity);
    pTable->m_Methods.push_back(pMethod);
}
