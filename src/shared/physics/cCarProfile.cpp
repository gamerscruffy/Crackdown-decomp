// z:\rtw\depts\prog\libraries\shared\physics\cCarProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "cCarProfile.h"

// retail 82B2B408: static initialiser registering the class with the RWS class factory (object 8309D6EF).
RWS_REGISTERCLASS(cCarProfile, 0x940);

extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B6140[]; // retail 820B6140
extern char Vtbl_820B6250[]; // retail 820B6250
extern char Vtbl_820B6268[]; // retail 820B6268
extern char Vtbl_820B6280[]; // retail 820B6280
struct sRaw_824A90E8 { char b[0x940]; };
extern void* sub_824ABFE8(void* pMem, const RWS::CAttributePacket& attr); // retail 824ABFE8
RWS::CAttributeHandler* cCarProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 824A90E8
{
    void* pMem = new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cCarProfile.h", 38) sRaw_824A90E8;
    if (pMem)
    {
        sub_824ABFE8(pMem, attr);
        *(int*)pMem = (int)Vtbl_820B6140;
        *(int*)((char*)pMem + 0x18) = (int)Vtbl_820B6250;
        *(int*)((char*)pMem + 0x20) = (int)Vtbl_820B6268;
        *(int*)((char*)pMem + 0x34) = (int)Vtbl_820A15F4;
        *(int*)((char*)pMem + 0x40) = (int)Vtbl_820B6280;
        *(int*)((char*)pMem + 0x930) = 0;
        *(short*)((char*)pMem + 0x934) = 0;
        *(short*)((char*)pMem + 0x936) = 0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}
