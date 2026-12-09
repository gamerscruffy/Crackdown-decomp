// z:\rtw\depts\prog\libraries\shared\physics\cSixWheelerProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "cSixWheelerProfile.h"

// retail 82B2B628: static initialiser registering the class with the RWS class factory (object 8309E1D5).
RWS_REGISTERCLASS(cSixWheelerProfile, 0x950);

extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B84F8[]; // retail 820B84F8
extern char Vtbl_820B8608[]; // retail 820B8608
extern char Vtbl_820B8620[]; // retail 820B8620
extern char Vtbl_820B8638[]; // retail 820B8638
extern char Glob_8207047C[]; // retail 8207047C (float)
struct sRaw_824B12A0 { char b[0x950]; };
extern void* sub_824ABFE8(void* pMem, const RWS::CAttributePacket& attr); // retail 824ABFE8
RWS::CAttributeHandler* cSixWheelerProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 824B12A0
{
    void* pMem = new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cSixWheelerProfile.h", 47) sRaw_824B12A0;
    if (pMem)
    {
        sub_824ABFE8(pMem, attr);
        float f0 = *(float*)Glob_8207047C;
        *(int*)pMem = (int)Vtbl_820B84F8;
        *(int*)((char*)pMem + 0x18) = (int)Vtbl_820B8608;
        *(int*)((char*)pMem + 0x20) = (int)Vtbl_820B8620;
        *(int*)((char*)pMem + 0x34) = (int)Vtbl_820A15F4;
        *(int*)((char*)pMem + 0x40) = (int)Vtbl_820B8638;
        *(volatile int*)((char*)pMem + 0x944) = 0;
        *(volatile short*)((char*)pMem + 0x948) = 0;
        *(volatile short*)((char*)pMem + 0x94a) = 0;
        *(volatile float*)((char*)pMem + 0x77c) = f0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}
