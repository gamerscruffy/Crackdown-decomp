// z:\rtw\depts\prog\libraries\shared\physics\cSixWheelerProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "physics/vehiclepartnames.h"
#include "cSixWheelerProfile.h"
#include "fundamental/cString.h"
#include "rws/message.h"

// retail 824B1360 (no .pdata)
const char* cSixWheelerProfile::RetName() const
{
    return "cSixWheelerProfile";
}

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

extern void sub_824AC390(void* pThis, const RWS::CAttributePacket& attr); // retail 824AC390 (cLandVehicleProfile attribute handler)

// retail 824B14C0
void cSixWheelerProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cSixWheelerProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: *(bool*)(p + 0x79E) = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 1: *(float*)(p + 0x77C) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 2: *(float*)(p + 0x930) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 3: *(float*)(p + 0x934) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 4: *(float*)(p + 0x93C) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 5: *(float*)(p + 0x938) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 6: *(float*)(p + 0x940) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_824AC390(this, attr);
    // Sends the message stored at +0x944 with the profile name (string at +0x330) as its data.
    RWS::CMsg msg(*(RWS::CEventId*)(p + 0x944), 0);
    msg.pData = (void*)((Fun_Runtime::cString*)(p + 0x330))->c_str();
    msg.nNetCommID = 0;
    RWS::SendMsg(msg);
}

extern void Dtor_824AC2D8(void* pThis); // retail 824AC2D8 (base destructor)

// retail 824B1370: cSixWheelerProfile scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cSixWheelerProfile_DeletingDtor(void* pThis, unsigned int nFlags)
{
    *(void**)pThis = Vtbl_820B84F8;
    *(void**)((char*)pThis + 0x18) = Vtbl_820B8608;
    *(void**)((char*)pThis + 0x20) = Vtbl_820B8620;
    *(void**)((char*)pThis + 0x34) = Vtbl_820A15F4;
    *(void**)((char*)pThis + 0x40) = Vtbl_820B8638;
    ((RWS::CEventId*)((char*)pThis + 0x944))->~CEventId();
    Dtor_824AC2D8(pThis);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 824B1778: derives the two drive-mode flags from the attribute byte at +0x79E
void cSixWheelerProfile_UpdateDriveFlags_824B1778(char* pThis)
{
    unsigned char bFlag = *reinterpret_cast<unsigned char*>(pThis + 0x79E);
    *reinterpret_cast<unsigned char*>(pThis + 0x79C) = 0;
    *reinterpret_cast<unsigned char*>(pThis + 0x79D) = 0;
    if (bFlag != 0)
        *reinterpret_cast<unsigned char*>(pThis + 0x79C) = 1;
    else
        *reinterpret_cast<unsigned char*>(pThis + 0x79D) = 1;
}
