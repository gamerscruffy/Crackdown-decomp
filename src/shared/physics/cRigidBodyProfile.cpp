// z:\rtw\depts\prog\libraries\shared\physics\cRigidBodyProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cRigidBodyProfile.h"
#include "rws/attributes.h"
#include "fundamental/cString.h"
#include "fundamental/Vector.h"
#include "rws/message.h"

extern void RegisterAndLinkMsg(void* pHandler, void* pId, const char* szName, const char* szType); // retail 82710430
extern float g_fUnknown82C626C4; // retail 82C626C4

// retail 824801F8 (no .pdata)
const char* cRigidBodyProfile::RetName() const
{
    return "cRigidBodyProfile";
}

// retail 82B2B5D8: static initialiser registering the class with the RWS class factory (object 8309E1D4).
RWS_REGISTERCLASS(cRigidBodyProfile, 0x360);
// retail 824B0A50
void cRigidBodyProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cRigidBodyProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            *(Fun_Runtime::cString*)(p + 0x330) = Fun_Runtime::cString((const char*)&cursor.m_pEntry->m_Data);
            RegisterAndLinkMsg(p + 0x18, p + 0x34C, (const char*)&cursor.m_pEntry->m_Data, "return cRigidBodyProfile*");
            break;
        case 1:
            switch (SwapU32(cursor.m_pEntry->m_Data))
            {
            case 0:
                *(unsigned char*)(p + 0x1C0) = 7;
                break;
            case 2:
                *(unsigned char*)(p + 0x1C0) = 3;
                break;
            case 3:
                *(unsigned char*)(p + 0x1C0) = 4;
                break;
            case 4:
                *(unsigned char*)(p + 0x1C0) = 5;
                break;
            case 5:
                *(unsigned char*)(p + 0x1C0) = 6;
                break;
            default:
                *(unsigned char*)(p + 0x1C0) = 2;
                break;
            }
            break;
        case 2:
        {
            float fMass = static_cast<float>(SwapU32(cursor.m_pEntry->m_Data));
            *(float*)(p + 0x1A0) = fMass;
            if (fMass > 0.01f)
                *(float*)(p + 0x1D4) = g_fUnknown82C626C4 / fMass;
            else
                *(float*)(p + 0x1D4) = g_fUnknown82C626C4;
            break;
        }
        case 3:
            *(float*)(p + 0x1AC) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 4:
            *(float*)(p + 0x1B0) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 5:
            *(float*)(p + 0x1A4) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 6:
            *(float*)(p + 0x1A8) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 7:
            *(unsigned char*)(p + 0x1D0) = static_cast<unsigned char>(SwapU32(cursor.m_pEntry->m_Data));
            if (*(unsigned char*)(p + 0x1D0) < 10)
                *(unsigned char*)(p + 0x1D0) = 10;
            break;
        case 8:
            *(unsigned char*)(p + 0x1D1) = static_cast<unsigned char>(SwapU32(cursor.m_pEntry->m_Data));
            break;
        case 9:
        {
            Fun_Runtime::Vec3 v(0.0f, 0.0f, 0.0f);
            v = RWS::ReadEntryVector(*cursor.m_pEntry);
            *(Fun_Runtime::Vec3*)(p + 0x100) = Fun_Runtime::Vec3(v.X() * 0.01f, v.Y() * 0.01f, v.Z() * 0.01f);
            break;
        }
        case 10:
            *(float*)(p + 0x1E0) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 35:
            *(bool*)(p + 0x1D9) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 36:
            *(bool*)(p + 0x1DA) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 37:
            *(bool*)(p + 0x1DB) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 38:
            *(bool*)(p + 0x1DC) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 11:
            *(float*)(p + 0x1F0) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 12:
            *(Fun_Runtime::Vec3*)(p + 0x200) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 13:
            *(float*)(p + 0x210) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 14:
            *(float*)(p + 0x214) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 15:
            *(float*)(p + 0x218) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 16:
            *(float*)(p + 0x21C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 17:
            *(float*)(p + 0x220) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 18:
            *(float*)(p + 0x224) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 19:
            *(Fun_Runtime::Vec3*)(p + 0x230) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 20:
            *(Fun_Runtime::Vec3*)(p + 0x240) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 21:
            *(Fun_Runtime::Vec3*)(p + 0x250) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 22:
            *(Fun_Runtime::Vec3*)(p + 0x260) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 23:
            *(Fun_Runtime::Vec3*)(p + 0x270) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 24:
            *(Fun_Runtime::Vec3*)(p + 0x280) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 25:
            *(Fun_Runtime::Vec3*)(p + 0x290) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 26:
            *(Fun_Runtime::Vec3*)(p + 0x2A0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 27:
            *(Fun_Runtime::Vec3*)(p + 0x2B0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 28:
            *(Fun_Runtime::Vec3*)(p + 0x2C0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 29:
            *(Fun_Runtime::Vec3*)(p + 0x2D0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 30:
            *(Fun_Runtime::Vec3*)(p + 0x2E0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 31:
            *(Fun_Runtime::Vec3*)(p + 0x2F0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 32:
            *(Fun_Runtime::Vec3*)(p + 0x300) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 33:
            *(Fun_Runtime::Vec3*)(p + 0x310) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 34:
            *(Fun_Runtime::Vec3*)(p + 0x320) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 824B07A8 - PROVISIONAL name: initialises the limits sub-block at +0x100 of cRigidBodyProfile (called by its base ctor Linear_824B08B0).
extern unsigned* CtorInitFloat4F800000(unsigned* p); // retail 8247F628
extern float g_f820722DC; // retail 820722DC
char* cRigidBodyProfile_InitLimits_824B07A8(char* pThis)
{
    CtorInitFloat4F800000((unsigned*)pThis);
    float fInit = g_f820722DC;
    *(float*)(pThis + 0x100) = fInit;
    *(float*)(pThis + 0x104) = fInit;
    *(float*)(pThis + 0x108) = fInit;
    *(float*)(pThis + 0x130) = fInit;
    *(float*)(pThis + 0x134) = fInit;
    *(float*)(pThis + 0x138) = fInit;
    *(float*)(pThis + 0x140) = fInit;
    *(float*)(pThis + 0x144) = fInit;
    *(float*)(pThis + 0x148) = fInit;
    *(float*)(pThis + 0x150) = fInit;
    *(float*)(pThis + 0x154) = fInit;
    *(float*)(pThis + 0x158) = fInit;
    *(float*)(pThis + 0x160) = fInit;
    *(float*)(pThis + 0x164) = fInit;
    *(float*)(pThis + 0x168) = fInit;
    *(float*)(pThis + 0x170) = fInit;
    *(float*)(pThis + 0x174) = fInit;
    *(float*)(pThis + 0x178) = fInit;
    *(float*)(pThis + 0x180) = fInit;
    *(float*)(pThis + 0x184) = fInit;
    *(float*)(pThis + 0x188) = fInit;
    *(float*)(pThis + 0x190) = fInit;
    *(float*)(pThis + 0x194) = fInit;
    *(float*)(pThis + 0x198) = fInit;
    *(float*)(pThis + 0x1A0) = fInit;
    *(float*)(pThis + 0x1A4) = fInit;
    *(float*)(pThis + 0x1A8) = fInit;
    *(float*)(pThis + 0x1B0) = fInit;
    *(float*)(pThis + 0x1B4) = fInit;
    *(float*)(pThis + 0x1B8) = fInit;
    *(float*)(pThis + 0x1C0) = fInit;
    *(float*)(pThis + 0x1C4) = fInit;
    *(float*)(pThis + 0x1C8) = fInit;
    *(float*)(pThis + 0x1D0) = fInit;
    *(float*)(pThis + 0x1D4) = fInit;
    *(float*)(pThis + 0x1D8) = fInit;
    *(float*)(pThis + 0x1E0) = fInit;
    *(float*)(pThis + 0x1E4) = fInit;
    *(float*)(pThis + 0x1E8) = fInit;
    *(float*)(pThis + 0x1F0) = fInit;
    *(float*)(pThis + 0x1F4) = fInit;
    *(float*)(pThis + 0x1F8) = fInit;
    *(float*)(pThis + 0x200) = fInit;
    *(float*)(pThis + 0x204) = fInit;
    *(float*)(pThis + 0x208) = fInit;
    *(float*)(pThis + 0x210) = fInit;
    *(float*)(pThis + 0x214) = fInit;
    *(float*)(pThis + 0x218) = fInit;
    *(float*)(pThis + 0x220) = fInit;
    *(float*)(pThis + 0x224) = fInit;
    *(float*)(pThis + 0x228) = fInit;
    return pThis;
}

extern void sub_827101E0(void* pHandler, void* pId); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8213BFF8(void* pStr, int nA, int nB); // retail 8213BFF8 (string _Tidy)
extern void sub_82398E60(void* pThis); // retail 82398E60 (cNonGameBase::~cNonGameBase)
extern char Vtbl_820B4EE0[]; // retail 820B4EE0
extern char Vtbl_820B4FE8[]; // retail 820B4FE8
extern char Vtbl_820B5000[]; // retail 820B5000
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B5018[]; // retail 820B5018

// retail 824B09C0: cRigidBodyProfile destructor body (called by DeletingDtor_824B0958); +0x330 name string, +0x34C event id.
void Dtor_824B09C0(void* pThisV)
{
    char* pThis = (char*)pThisV;
    *(char**)pThis = Vtbl_820B4EE0;
    *(char**)(pThis + 0x18) = Vtbl_820B4FE8;
    *(char**)(pThis + 0x20) = Vtbl_820B5000;
    *(char**)(pThis + 0x34) = Vtbl_820A15F4;
    *(char**)(pThis + 0x40) = Vtbl_820B5018;
    sub_827101E0(pThis + 0x18, pThis + 0x34C);
    ((RWS::CEventId*)(pThis + 0x34C))->~CEventId();
    sub_8213BFF8(pThis + 0x330, 1, 0);
    sub_82398E60(pThis);
}

// retail 82480188: stores the byte at +0x11DC
void cRigidBodyProfile::Unknown82480188(unsigned char nValue)
{
    *((unsigned char*)this + 0x11DC) = nValue;
}

extern void* DeletingDtor_824B0958(void* pThis, unsigned nFlags); // retail 824B0958

// retail 824F1DC8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void* cRigidBodyProfile_Slot0_824F1DC8(char* pThis, unsigned nFlags)
{
    return DeletingDtor_824B0958(pThis - 0x18, nFlags);
}

// retail 824F1F40 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void* cRigidBodyProfile_Slot0_824F1F40(char* pThis, unsigned nFlags)
{
    return DeletingDtor_824B0958(pThis - 0x20, nFlags);
}

// retail 824F1F70 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void* cRigidBodyProfile_Slot0_824F1F70(char* pThis, unsigned nFlags)
{
    return DeletingDtor_824B0958(pThis - 0x40, nFlags);
}
