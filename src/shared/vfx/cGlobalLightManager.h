// z:\rtw\depts\prog\libraries\shared\vfx\cGlobalLightManager.h (partial: only the fields the spawn methods use)
#ifndef CGLOBALLIGHTMANAGER_H
#define CGLOBALLIGHTMANAGER_H

#include <xtl.h>
#include <map>
#include "rws/classfactory.h"
#include "fundamental/cString.h"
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
    const Fun_Runtime::cClass& RetClass() const; // retail 825B8698
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 825B8718 (override of cScriptHost slot +0x04: returns &82C70BF0)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 825B86A8

    unsigned char m_Unknown1C[0x30 - 0x1C];
    Fun_Runtime::Mtx m_Matrix;      // +0x30
    cGlobalLightRenderable* m_pRenderable; // +0x70 PROVISIONAL name
    unsigned char m_Unknown74[0x7C - 0x74];
    char m_cUnknown7C;
    unsigned char m_Unknown7D;
    short m_nSlot;                  // +0x7E
    unsigned int m_nColour;         // +0x80 0xAARRGGBB
    unsigned char m_Unknown84[0x90 - 0x84];

    void SetColour(unsigned char r, unsigned char g, unsigned char b); // retail 825B9238 (script name)
    void Unknown825B9078(bool bEnable); // retail 825B9078 PROVISIONAL name: adds the light to the manager when enabling and it has no slot, removes it when disabling and it has one
    void SetMode(char cMode); // retail 825B90F8 (script "SetMode")
    void SetIntensity(float fScale); // retail 825B8F30 PROVISIONAL name: stores +0x78 and pushes the +0x7C slot's two colours scaled by it
};

// PROVISIONAL names: the slot table behind the global pointer 82DE42A8 (512 twelve-byte slots from +0x4369).
struct sLightSlots
{
    struct sSlot
    {
        bool bUsed;
        unsigned char m_Unknown01[11];
    };
    unsigned char m_Unknown00[0x4369];
    sSlot aSlots[512];

    // Takes the first free slot; -1 when all are in use.
    __forceinline int Allocate()
    {
        for (int i = 0; i < 512; ++i)
        {
            if (!aSlots[i].bUsed)
            {
                aSlots[i].bUsed = true;
                return i;
            }
        }
        return -1;
    }
};
extern sLightSlots* g_pLightSlots; // retail 82DE42A8

// (object, node index) handle a prop light is attached to; stored at cGlobalLight +0x1C/+0x20 (retail copies both words)
struct sPropLightHandle { int nObject; unsigned short nIndex; };

cGlobalLight* Unknown825B8AD8(cGlobalLight* pLight); // retail 825B8AD8, readies a free light; declared only
extern const unsigned __int64 g_n82C430D8;           // retail 82C430D8, PROVISIONAL: a new light's +0x1C value

// PROVISIONAL: the static object at 82C70C40 that spawned lights go back to.
class cGlobalLightFactory
{
public:
    void Free(cGlobalLight* pLight); // retail 82375E30 PROVISIONAL name

    // PROVISIONAL names: a ring of free light pointers.
    unsigned char m_Unknown00[4];
    unsigned int m_nCapacity;  // +0x04
    int m_nAllocated;          // +0x08
    unsigned int m_nTakeIndex; // +0x0C where AllocateLight reads the next pointer
    unsigned int m_nFreeIndex; // +0x10
    cGlobalLight** m_apFree;   // +0x14
};
extern cGlobalLightFactory g_GlobalLightFactory; // retail 82C70C40

class cGlobalLightManager;
extern cGlobalLightManager* g_pGlobalLightManager; // retail 82DE42AC (PROVISIONAL name)

class cGlobalLightManager
{
public:
    cGlobalLightManager(const RWS::CAttributePacket& attr); // retail 825B9590
    const char* RetName() const; // retail 825B8810 (non-virtual here: the base chain is unmodelled)
    const Fun_Runtime::cClass& RetClass() const; // retail 825B8728 (non-virtual here)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 825B8820 (override of cScriptHost slot +0x04: returns &82C70C14)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 825B8738 (non-virtual here)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825B87A8
    // retail 825B9318. Builds the class descriptor on first use: class ID 129407, size 0x5B70.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cGlobalLightManager* RetGlobalLightManager(); // retail 825B9B30 (script "RetGlobalLightManager")

    cGlobalLight* SpawnGlobalLightAtNamedLocation(int nType, const char* pName);      // retail 825BA5E0 (script name)
    cGlobalLight* SpawnGlobalLight(int nType, const Fun_Runtime::Vec3& vPosition);    // retail 825BA6B0 (script name)

    // Declared only; PROVISIONAL names.
    char RetTypeFlag(const char* pType);           // retail 825B9ED0 (-1 when the type is unknown)
    void AllocateLight(cGlobalLight** ppLight);    // retail 825B9F60
    bool AddLight(cGlobalLight* pLight);           // retail 825BA370
    bool RemoveLight(cGlobalLight* pLight);        // retail 825BA430 PROVISIONAL name
    void CreateLight(cGlobalLight** ppLight);      // retail 825BA508 PROVISIONAL name
    void ReleaseLight(cGlobalLight** ppLight);     // retail 825BA588 PROVISIONAL name

    // PROVISIONAL member names.
    unsigned char m_Unknown00[0x104];
    CRITICAL_SECTION m_Lock;                                   // +0x104
    std::map<Fun_Runtime::cString, char> m_TypeFlags;          // +0x120
    unsigned char m_Unknown12C[0x3B50 - 0x12C];
    cGlobalLight** m_ppLightsEnd;                              // +0x3B50
};

void sub_82185FF0(Fun_Runtime::Mtx* pMatrix); // retail 82185FF0, unnamed; declared only

#endif // CGLOBALLIGHTMANAGER_H
