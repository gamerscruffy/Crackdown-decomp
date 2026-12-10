// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionManager.h (part)
#ifndef CEXPLOSIONMANAGER_H
#define CEXPLOSIONMANAGER_H

#include "gameobjectmanager/cNonGameBase.h"
#include "fundamental/cClass.h"
#include "fundamental/Matrix.h"
#include "rws/classfactory.h"

class cExplosionManager : public cNonGameBase
{
public:
    static Fun_Runtime::cClass* StaticCreateClass();
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82371A60

    // retail 82374528 / 823745C0 (names from the script method strings). eType indexes the level info table.
    void InitiateExplosion(const Fun_Runtime::Vec3& vecPosition, int eType, unsigned short nMaterialId);
    void InitiateExplosionFromInfo(const char* pInfoName, int eType, unsigned short nMaterialId);
    // retail 82374E60, PROVISIONAL signature, declared only: forwards to 82374630 / 82374A50.
    void InitiateExplosion(const Fun_Runtime::Mtx& mtxTransform, int eType, int nUnknown6, int nUnknown7, int nUnknown8,
                           int nUnknown9, int nUnknown10, unsigned short nMaterialId, unsigned short nUnknown,
                           bool bUnknown11, bool bUnknown12);
};

#endif // CEXPLOSIONMANAGER_H
