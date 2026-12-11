// z:\rtw\depts\prog\libraries\shared\vfx\cGlobalLightManager.h (partial: only the fields the spawn methods use)
#ifndef CGLOBALLIGHTMANAGER_H
#define CGLOBALLIGHTMANAGER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Matrix.h"
#include "script/cScriptHost.h"

// PROVISIONAL names: the colour passed to the light's renderable.
struct sLightColour
{
    float r, g, b, a;
};

class cGlobalLightRenderable
{
public:
    virtual void Slot0();
    virtual void SetColour(sLightColour diffuse, sLightColour specular); // +0x04 PROVISIONAL name
};

class cGlobalLight : public cScriptHost
{
public:
    // retail 825B8930. Builds the class descriptor on first use: class ID 129408, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass();

    unsigned char m_Unknown1C[0x30 - 0x1C];
    Fun_Runtime::Mtx m_Matrix;      // +0x30
    cGlobalLightRenderable* m_pRenderable; // +0x70 PROVISIONAL name
    unsigned char m_Unknown74[0x7C - 0x74];
    bool m_bUnknown7C;
    unsigned char m_Unknown7D[0x80 - 0x7D];
    unsigned int m_nColour;         // +0x80 0xAARRGGBB
    unsigned char m_Unknown84[0x90 - 0x84];

    void SetColour(unsigned char r, unsigned char g, unsigned char b); // retail 825B9238 (script name)
};

class cGlobalLightManager
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825B87A8
    // retail 825B9318. Builds the class descriptor on first use: class ID 129407, size 0x5B70.
    static Fun_Runtime::cClass* StaticCreateClass();

    cGlobalLight* SpawnGlobalLightAtNamedLocation(int nType, const char* pName);      // retail 825BA5E0 (script name)
    cGlobalLight* SpawnGlobalLight(int nType, const Fun_Runtime::Vec3& vPosition);    // retail 825BA6B0 (script name)

    // Declared only; PROVISIONAL names.
    bool RetTypeFlag(int nType);                   // retail 825B9ED0
    void AllocateLight(cGlobalLight** ppLight);    // retail 825B9F60
    void AddLight(cGlobalLight* pLight);           // retail 825BA370
};

void sub_82185FF0(Fun_Runtime::Mtx* pMatrix); // retail 82185FF0, unnamed; declared only

#endif // CGLOBALLIGHTMANAGER_H
