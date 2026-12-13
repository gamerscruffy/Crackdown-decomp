// z:\rtw\depts\prog\libraries\shared\physics\cLandVehicleProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cLandVehicleProfile.h"
#include "physics/vehiclepartnames.h"

// retail 82B2B588: static initialiser registering the class with the RWS class factory (object 8309E1CF).
RWS_REGISTERCLASS(cLandVehicleProfile, 0x930);

extern void sub_824AA9D0(void* pThis); // retail 824AA9D0 (member ctor at +0x360)
extern int Linear_824B08B0(int pThis, int pAttr); // retail 824B08B0 (base ctor)
extern char Vtbl_820B5928[]; // retail 820B5928
extern char Vtbl_820B5A38[]; // retail 820B5A38
extern char Vtbl_820B5A50[]; // retail 820B5A50
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B5A68[]; // retail 820B5A68
struct sDefaults_82C626B0 // PROVISIONAL name
{
    int m_Unknown0[4];
    float f;
};
extern sDefaults_82C626B0 g_Defaults82C626B0; // retail 82C626B0

// retail 824ABFE8
cLandVehicleProfile::cLandVehicleProfile(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    sub_824AA9D0(p + 0x360);
    Linear_824B08B0((int)this, (int)&attr);
    *(char**)p = Vtbl_820B5928;
    *(char**)(p + 0x18) = Vtbl_820B5A38;
    *(char**)(p + 0x20) = Vtbl_820B5A50;
    *(char**)(p + 0x34) = Vtbl_820A15F4;
    *(char**)(p + 0x40) = Vtbl_820B5A68;
    *(float*)(p + 0x924) = g_Defaults82C626B0.f;
    *(float*)(p + 0x920) = g_Defaults82C626B0.f;
    *(int*)(p + 0x81C) = 0;
    *(char*)(p + 0x570) = 0;
    *(char**)(p + 0x818) = p + 0x100;
}
