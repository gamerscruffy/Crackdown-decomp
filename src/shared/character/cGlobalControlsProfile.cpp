// z:\rtw\depts\prog\libraries\shared\character\cGlobalControlsProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cGlobalControlsProfile.h"
#include <math.h>

// retail 822B7998 (no .pdata)
const char* cGlobalControlsProfile::RetName() const
{
    return "cGlobalControlsProfile";
}

// retail 82B146B8: static initialiser registering the class with the RWS class factory (object 82E52869).
RWS_REGISTERCLASS(cGlobalControlsProfile, 0x78);

// retail 822C6050
void cGlobalControlsProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cGlobalControlsProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 12:
            m_fUnknown20 = -fabsf(m_fUnknown20);
            m_bUnknown18 = false;
            m_fUnknown28 = -fabsf(m_fUnknown20);
            break;
        case 0:
            m_fUnknown1C = SwapFloat(cursor.m_pEntry->m_Data) * 0.5f;
            break;
        case 1:
            m_fUnknown20 = SwapFloat(cursor.m_pEntry->m_Data);
            if (m_bUnknown18)
                m_fUnknown20 *= 0.5f;
            else
                m_fUnknown20 *= -0.5f;
            break;
        case 4:
            m_fUnknown24 = SwapFloat(cursor.m_pEntry->m_Data) * 0.5f;
            break;
        case 5:
            m_fUnknown28 = SwapFloat(cursor.m_pEntry->m_Data);
            if (m_bUnknown18)
                m_fUnknown28 *= 0.5f;
            else
                m_fUnknown28 *= -0.5f;
            break;
        case 2:
            m_fUnknown3C = SwapFloat(cursor.m_pEntry->m_Data) * 0.5f;
            break;
        case 6:
            m_fUnknown40 = SwapFloat(cursor.m_pEntry->m_Data) * 0.5f;
            break;
        case 8:
            m_nUnknown2C[0] = static_cast<unsigned int>(SwapFloat(cursor.m_pEntry->m_Data) * 1000.0f);
            break;
        case 9:
            m_nUnknown2C[1] = static_cast<unsigned int>(SwapFloat(cursor.m_pEntry->m_Data) * 1000.0f);
            break;
        case 3:
            m_fUnknown44 = SwapFloat(cursor.m_pEntry->m_Data) * 0.5f;
            break;
        case 7:
            m_fUnknown48 = SwapFloat(cursor.m_pEntry->m_Data) * 0.5f;
            break;
        case 10:
            m_nUnknown2C[2] = static_cast<unsigned int>(SwapFloat(cursor.m_pEntry->m_Data) * 1000.0f);
            break;
        case 11:
            m_nUnknown2C[3] = static_cast<unsigned int>(SwapFloat(cursor.m_pEntry->m_Data) * 1000.0f);
            break;
        case 13:
            m_nUnknown4C = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 14:
            m_fUnknown50 = SwapFloat(cursor.m_pEntry->m_Data) * 0.017453292f;
            break;
        case 15:
            m_fUnknown54 = SwapFloat(cursor.m_pEntry->m_Data) * 0.017453292f;
            break;
        case 23:
            m_fUnknown58 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 16:
            m_fUnknown5C = SwapFloat(cursor.m_pEntry->m_Data) * 0.017453292f;
            break;
        case 17:
            m_fUnknown60 = SwapFloat(cursor.m_pEntry->m_Data) * -0.017453292f;
            break;
        case 18:
            m_fUnknown68 = SwapFloat(cursor.m_pEntry->m_Data) * -0.017453292f;
            break;
        case 19:
            m_fUnknown64 = SwapFloat(cursor.m_pEntry->m_Data) * 0.017453292f;
            break;
        case 20:
            m_fUnknown6C = SwapFloat(cursor.m_pEntry->m_Data) * 0.017453292f;
            break;
        case 21:
            m_fUnknown70 = SwapFloat(cursor.m_pEntry->m_Data) * 0.017453292f;
            break;
        case 22:
            m_fUnknown74 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
