// z:\rtw\depts\prog\libraries\shared\physics\cDynamicBody.h (partial; the base chain is not modelled)
#ifndef CDYNAMICBODY_H
#define CDYNAMICBODY_H

#include "fundamental/Vector.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "gameobjectmanager/cNonGameBase.h" // sFloat3

class cGameBase;
namespace Fun_Runtime { class cClass; }
namespace RWS { class CAttributeHandler; class CAttributePacket; }

#include "fundamental/cUnmodelledVirtuals.h"

extern int g_nDefaultSurface82C626B0; // retail 82C626B0 (PROVISIONAL)

class cScriptTypeRegistration;
class cDynamicBody : public cUnmodelledVirtuals<0x3A8 / 4>
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247FE80
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82488CD8 (non-virtual here: the base chain is unmodelled)
    // retail 82484738. Builds the class descriptor on first use: class ID 1605, size 0x480.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8247FE00 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8247FE10 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 8247FF08 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C62798 PROVISIONAL name. Declared only.
    const cScriptTypeRegistration* Unknown82297800() const; // retail 82297800 PROVISIONAL name: returns &82E508C0
    float Unknown82297810() const; // retail 82297810 PROVISIONAL name: returns a float constant
    const char* RetName() const; // retail 82297820 (non-virtual here)
    int Unknown82297830() const; // retail 82297830 PROVISIONAL name: reads the int at +0x330
    int Unknown82297840() const; // retail 82297840 PROVISIONAL name: reads the int at +0x334
    void Unknown82297838(int nValue); // retail 82297838 PROVISIONAL name: writes the int at +0x330
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247FEE8 (no .pdata)
    bool RetIsOnFire() const; // retail 8247FF18: script "RetIsOnFire"; byte at +0x2E1
    float RetMass() const;    // retail 8247FF20: script "RetMass"; tail-calls vtable slot +0x16C

    // Target queries registered as script methods by 824847E0 (retail's script names). The by-value forms are the script
    // wrappers; the by-reference forms call the virtuals at the noted slots.
    bool CanAttackTarget(cGameBase* pOwner, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget, unsigned int nFlags, bool bCheck);
    virtual bool CanAttackTarget(cGameBase* pOwner, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget, unsigned int nFlags, bool bCheck); // +0x3A8
    // PROVISIONAL name: returns the point to test from.
    virtual Fun_Runtime::Vec3 Unmodelled3AC(const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget, unsigned int nFlags, bool bCheck);
    bool IsTargetInRange(cGameBase* pOwner, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetInRange(cGameBase* pOwner, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3B0
    bool IsTargetTooClose(cGameBase* pOwner, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetTooClose(cGameBase* pOwner, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3B4
    bool IsTargetAreaClear(cGameBase* pOwner, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetAreaClear(cGameBase* pOwner, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3B8
    bool IsTargetPathClear(cGameBase* pOwner, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetPathClear(cGameBase* pOwner, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3BC
    bool IsTargetBlocked(cGameBase* pOwner, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget); // retail 824876E0
    virtual bool IsTargetBlocked(cGameBase* pOwner, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget,
                                 Fun_Runtime::Vec3& vHit, int& nHit, char& nSurface); // +0x3C0
    bool Unknown82488468() const; // retail 82488468 PROVISIONAL name: int at +0x344 > 1
    int Unknown82488488() const; // retail 82488488 PROVISIONAL name: reads the int at +0x344
    float Unknown824889B8() const; // retail 824889B8 PROVISIONAL name: reads the float at +0x318
    bool Unknown82488B08() const; // retail 82488B08 PROVISIONAL name: tests the object at +0x2A4
public:
    Fun_Runtime::RetVal Term(); // retail 822B8A70
    Fun_Runtime::RetVal TermForReuse(); // retail 822B8AE0
public:
    Fun_Runtime::RetVal Init(struct cObjectPrototypeUnknown* pPrototype); // retail 82484D88
};

#endif // CDYNAMICBODY_H
