// z:\rtw\depts\prog\libraries\shared\worldmanager\cWorldManager.h (part)
#ifndef CWORLDMANAGER_H
#define CWORLDMANAGER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cNonGameBase.h"

class cWorldManager : public cNonGameBase
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 826032C0
    // retail 826039D0. Builds the class descriptor on first use: class ID 1549, size 0x4530.
    static Fun_Runtime::cClass* StaticCreateClass();

    bool IsCollisionLoadedAt(sFloat3 vPosition);                   // retail 82603348 (script name)
    bool IsCollisionLoadedAt(const Fun_Runtime::Vec3& vPosition);  // retail 82605F08 (not decompiled)
};

#endif // CWORLDMANAGER_H
