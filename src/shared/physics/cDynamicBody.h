// z:\rtw\depts\prog\libraries\shared\physics\cDynamicBody.h (partial; the base chain is not modelled)
#ifndef CDYNAMICBODY_H
#define CDYNAMICBODY_H

#include "fundamental/Vector.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "gameobjectmanager/cNonGameBase.h" // sFloat3

class cGameBase;
namespace Fun_Runtime { class cClass; }
namespace RWS { class CAttributeHandler; class CAttributePacket; }

// Stands for N virtuals that are not modelled, so the ones after them land in their retail slots.
template <int N> struct cUnmodelledSlot;
template <int N> class cUnmodelledVirtuals : public cUnmodelledVirtuals<N - 1>
{
    virtual void Unmodelled(cUnmodelledSlot<N>*);
};
template <> class cUnmodelledVirtuals<0> {};

class cDynamicBody : public cUnmodelledVirtuals<0x3A8 / 4>
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247FE80
    // retail 82484738. Builds the class descriptor on first use: class ID 1605, size 0x480.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247FEE8 (no .pdata)

    // Target queries registered as script methods by 824847E0 (retail's script names). The by-value forms are the script
    // wrappers; the by-reference forms call the virtuals at the noted slots.
    bool CanAttackTarget(cGameBase* pTarget, float fRange, sFloat3 vFrom, sFloat3 vTarget, unsigned int nFlags, bool bCheck);
    virtual bool CanAttackTarget(cGameBase* pTarget, float fRange, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget, unsigned int nFlags, bool bCheck); // +0x3A8
    virtual void Unmodelled3AC();
    bool IsTargetInRange(cGameBase* pTarget, float fRange, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetInRange(cGameBase* pTarget, float fRange, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3B0
    bool IsTargetTooClose(cGameBase* pTarget, float fRange, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetTooClose(cGameBase* pTarget, float fRange, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3B4
    bool IsTargetAreaClear(cGameBase* pTarget, float fRange, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetAreaClear(cGameBase* pTarget, float fRange, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3B8
    bool IsTargetPathClear(cGameBase* pTarget, float fRange, sFloat3 vFrom, sFloat3 vTarget);
    virtual bool IsTargetPathClear(cGameBase* pTarget, float fRange, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget); // +0x3BC
};

#endif // CDYNAMICBODY_H
