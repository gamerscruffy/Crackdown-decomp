// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionManager.h (part)
#ifndef CEXPLOSIONMANAGER_H
#define CEXPLOSIONMANAGER_H

#include "gameobjectmanager/cNonGameBase.h"
#include "fundamental/cClass.h"
#include "fundamental/Matrix.h"
#include "rws/classfactory.h"

namespace ExplosionManager { class cExplosionEffect; }

class cScriptTypeRegistration;
class cExplosionManager : public cNonGameBase
{
public:
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 823719E0 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 823719F0 (non-virtual here)
    const char* RetName() const; // retail 82371AD0 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 82371AE0 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C3E3CC PROVISIONAL name. Declared only.
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82371A60

    // retail 82374528 / 823745C0 (names from the script method strings). eType indexes the level info table.
    void InitiateExplosion(const Fun_Runtime::Vec3& vecPosition, int eType, unsigned short nMaterialId);
    void InitiateExplosionFromInfo(const char* pInfoName, int eType, unsigned short nMaterialId);
    static cExplosionManager* RetExplosionManager();  // retail 82374288 (script)
    // retail 82374E60, PROVISIONAL signature: forwards to 82374630 / 82374A50.
    void InitiateExplosion(const Fun_Runtime::Mtx& mtxTransform, int eType, int nUnknown6, int nUnknown7, int nUnknown8,
                           int nUnknown9, int nUnknown10, unsigned short nMaterialId, unsigned short nUnknown,
                           bool bUnknown11, bool bUnknown12);

private:
    // retail 82374630 / 82374A50, PROVISIONAL names and signatures, declared only.
    ExplosionManager::cExplosionEffect* CreateExplosionEffect(const Fun_Runtime::Mtx& mtxTransform, int eType, int nUnknown6,
                                            int nUnknown7, int nUnknown8, int nUnknown9, int nUnknown10,
                                            unsigned short nMaterialId, bool bUnknown11, bool bUnknown12,
                                            unsigned short* pUnknown);
    void ApplyExplosion(ExplosionManager::cExplosionEffect* pEffect, int nUnknown7, int nUnknown8, int nUnknown9,
                        unsigned short nUnknown, int nUnknown20CC);

public:
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82374188

    // Member names PROVISIONAL (set from attribute commands 0 and 1).
    char m_Unknown100[0x160 - 0x100];
    int m_nUnknown160; // +0x160
    int m_nUnknown164; // +0x164
};

#endif // CEXPLOSIONMANAGER_H
