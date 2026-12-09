// z:\rtw\depts\prog\libraries\shared\physics\cEightWheelerProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "cEightWheelerProfile.h"

// retail 82B2B458: static initialiser registering the class with the RWS class factory (object 8309E1CC).
RWS_REGISTERCLASS(cEightWheelerProfile, 0x940);

extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B83A0[]; // retail 820B83A0
extern char Vtbl_820B84B0[]; // retail 820B84B0
extern char Vtbl_820B84C8[]; // retail 820B84C8
extern char Vtbl_820B84E0[]; // retail 820B84E0
extern char Glob_8207047C[]; // retail 8207047C (float)
struct sRaw_824A9370 { char b[0x940]; };
extern void* sub_824ABFE8(void* pMem, const RWS::CAttributePacket& attr); // retail 824ABFE8
RWS::CAttributeHandler* cEightWheelerProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 824A9370
{
    void* pMem = new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cEightWheelerProfile.h", 37) sRaw_824A9370;
    if (pMem)
    {
        sub_824ABFE8(pMem, attr);
        float f0 = *(float*)Glob_8207047C;
        *(int*)pMem = (int)Vtbl_820B83A0;
        *(int*)((char*)pMem + 0x18) = (int)Vtbl_820B84B0;
        *(int*)((char*)pMem + 0x20) = (int)Vtbl_820B84C8;
        *(int*)((char*)pMem + 0x34) = (int)Vtbl_820A15F4;
        *(int*)((char*)pMem + 0x40) = (int)Vtbl_820B84E0;
        *(volatile int*)((char*)pMem + 0x930) = 0;
        *(volatile short*)((char*)pMem + 0x934) = 0;
        *(volatile short*)((char*)pMem + 0x936) = 0;
        *(volatile float*)((char*)pMem + 0x77c) = f0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}
