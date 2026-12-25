// z:\rtw\depts\prog\libraries\shared\physics\cEightWheelerProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "physics/vehiclepartnames.h"
#include "cEightWheelerProfile.h"
#include "fundamental/cString.h"
#include "rws/message.h"

// retail 824A9430 (no .pdata)
const char* cEightWheelerProfile::RetName() const
{
    return "cEightWheelerProfile";
}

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

extern void sub_824AC390(void* pThis, const RWS::CAttributePacket& attr); // retail 824AC390 (cLandVehicleProfile attribute handler)

// retail 824A9590
void cEightWheelerProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cEightWheelerProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        if (cursor.m_pEntry->m_nType == 0)
            *(float*)(p + 0x77C) = SwapFloat(&cursor.m_pEntry->m_Data);
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_824AC390(this, attr);
    // Sends the message stored at +0x930 with the profile name (string at +0x330) as its data.
    RWS::CMsg msg(*(RWS::CEventId*)(p + 0x930), 0);
    msg.pData = (void*)((Fun_Runtime::cString*)(p + 0x330))->c_str();
    msg.nNetCommID = 0;
    RWS::SendMsg(msg);
}

extern void Dtor_824AC2D8(void* pThis); // retail 824AC2D8 (base destructor)

// retail 824A9440: cEightWheelerProfile scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cEightWheelerProfile_DeletingDtor(void* pThis, unsigned int nFlags)
{
    *(void**)pThis = Vtbl_820B83A0;
    *(void**)((char*)pThis + 0x18) = Vtbl_820B84B0;
    *(void**)((char*)pThis + 0x20) = Vtbl_820B84C8;
    *(void**)((char*)pThis + 0x34) = Vtbl_820A15F4;
    *(void**)((char*)pThis + 0x40) = Vtbl_820B84E0;
    ((RWS::CEventId*)((char*)pThis + 0x930))->~CEventId();
    Dtor_824AC2D8(pThis);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 824F1DF0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void* cEightWheelerProfile_Slot0_824F1DF0(char* pThis, unsigned int nFlags)
{
    return cEightWheelerProfile_DeletingDtor(pThis - 0x20, nFlags);
}

extern void sub_824A9440(void* pThis, unsigned nFlags); // retail 824A9440 (cEightWheelerProfile scalar deleting destructor)

// retail 824F1CF8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cEightWheelerProfile_Slot0_824F1CF8(char* pThis, unsigned nFlags)
{
    sub_824A9440(pThis - 0x18, nFlags);
}

// retail 824F1E20 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cEightWheelerProfile_Slot0_824F1E20(char* pThis, unsigned nFlags)
{
    sub_824A9440(pThis - 0x40, nFlags);
}
