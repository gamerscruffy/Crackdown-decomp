// z:\rtw\depts\prog\libraries\shared\physics\cCarProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "physics/vehiclepartnames.h"
#include "cCarProfile.h"
#include "rws/message.h"
#include <string>

// retail 824A91A0 (no .pdata)
const char* cCarProfile::RetName() const
{
    return "cCarProfile";
}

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

cCarProfile::~cCarProfile() // retail 824A91B0
{
}

void cCarProfile::HandleAttributes(const RWS::CAttributePacket& attr) // retail 824A92C0
{
    cLandVehicleProfile::HandleAttributes(attr);
    const std::wstring& name = *reinterpret_cast<const std::wstring*>(reinterpret_cast<char*>(this) + 0x330);
    const wchar_t* pName = name.c_str();
    RWS::CMsg msg(*reinterpret_cast<RWS::CEventId*>(reinterpret_cast<char*>(this) + 0x930), 0);
    msg.pData = const_cast<wchar_t*>(pName);
    msg.nNetCommID = 0;
    RWS::SendMsg(msg);
}

// retail 824A9350 (no .pdata): if *pQuery equals the id at +0x334, stores the base object (this-0x18) into pQuery[1]
void cCarProfile_MatchId_824A9350(char* pThis, int* pQuery)
{
    if (static_cast<unsigned int>(pQuery[0]) != *reinterpret_cast<unsigned int*>(pThis + 0x334))
        return;
    pQuery[1] = reinterpret_cast<int>(pThis - 0x18);
}

extern void sub_824A91B0(void* pThis, unsigned nFlags); // retail 824A91B0 (cCarProfile scalar deleting destructor)

// retail 824F1D80 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cCarProfile_Slot0_824F1D80(char* pThis, unsigned nFlags)
{
    sub_824A91B0(pThis - 0x18, nFlags);
}

// retail 824F1E88 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cCarProfile_Slot0_824F1E88(char* pThis, unsigned nFlags)
{
    sub_824A91B0(pThis - 0x20, nFlags);
}

// retail 824F1EB8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cCarProfile_Slot0_824F1EB8(char* pThis, unsigned nFlags)
{
    sub_824A91B0(pThis - 0x40, nFlags);
}
