// z:\rtw\depts\prog\libraries\shared\physics\cRigidBodyProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cRigidBodyProfile.h"
#include "rws/attributes.h"
#include "fundamental/cString.h"
#include "fundamental/Vector.h"

extern void RegisterAndLinkMsg(void* pHandler, void* pId, const char* szName, const char* szType); // retail 82710430
extern float g_fUnknown82C626C4; // retail 82C626C4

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
