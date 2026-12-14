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

class cDynamicBody : public cUnmodelledVirtuals<0x3A8 / 4>
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247FE80
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82488CD8 (non-virtual here: the base chain is unmodelled)
    // retail 82484738. Builds the class descriptor on first use: class ID 1605, size 0x480.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247FEE8 (no .pdata)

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
public:
    Fun_Runtime::RetVal Term(); // retail 822B8A70
    Fun_Runtime::RetVal TermForReuse(); // retail 822B8AE0
public:
    Fun_Runtime::RetVal Init(struct cObjectPrototypeUnknown* pPrototype); // retail 82484D88
};

#endif // CDYNAMICBODY_H
