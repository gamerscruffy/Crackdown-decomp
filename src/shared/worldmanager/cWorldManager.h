// z:\rtw\depts\prog\libraries\shared\worldmanager\cWorldManager.h (part)
#ifndef CWORLDMANAGER_H
#define CWORLDMANAGER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "graphicaldebug/cDebugPageHandler.h"

class cWorldManager : public cNonGameBase, public GDb::cDebugPageHandler // vptr at +0x100 (ctor 82603B68)
{
public:
    cWorldManager(const RWS::CAttributePacket& attr); // retail 82603B68

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 826032C0
    // retail 826039D0. Builds the class descriptor on first use: class ID 1549, size 0x4530.
    static Fun_Runtime::cClass* StaticCreateClass();

    bool IsCollisionLoadedAt(sFloat3 vPosition);                   // retail 82603348 (script name)
    bool IsCollisionLoadedAt(const Fun_Runtime::Vec3& vPosition);  // retail 82605F08 (not decompiled)

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82603E60

    unsigned char m_Unknown104[0x121C - 0x104];
    unsigned int m_nUnknown121C; // attribute 0, seconds * 1000, at least 1
    unsigned int m_nUnknown1220; // attribute 1, seconds * 1000, at least 1
    float m_fUnknown1224;        // attribute 2
};

#endif // CWORLDMANAGER_H
