// File and class name PROVISIONAL (see cSpatialQuery.h).
#include "fundamental/Vector.h"
#include "ai/cSpatialQuery.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/cUnmodelledVirtuals.h"

extern Fun_Runtime::cClass* g_pClass_cDynamicBody; // retail 83098230 (cDynamicBody.cpp)

// PROVISIONAL view of cDynamicBody's slot +0x3D0, past the slots modelled in physics/cDynamicBody.h.
class cCarriableBody : public cUnmodelledVirtuals<0x3D0 / 4>
{
public:
    virtual bool Virtual_3D0(int nCarryLevel);
};

// retail 822D8CA0
bool cCarryChecker::CanCarry(cGameBase* pObject)
{
    if (pObject && pObject->IsA(*g_pClass_cDynamicBody))
        // +0x104 PROVISIONAL name: what the body weighs itself against.
        return reinterpret_cast<cCarriableBody*>(pObject)->Virtual_3D0(
            *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x104));
    return false;
}
