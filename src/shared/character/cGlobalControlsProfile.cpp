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

extern float g_f82BAE768;  // retail 82BAE768 (PROVISIONAL name)
extern float g_f82BAE748;  // retail 82BAE748 (PROVISIONAL name)
extern cGlobalControlsProfile* g_pGlobalControlsProfile; // retail 82DE258C (PROVISIONAL name)

// retail 822C5EC8
cGlobalControlsProfile::cGlobalControlsProfile()
{
    unsigned int* p = reinterpret_cast<unsigned int*>(this);
    float fScaleA = g_f82BAE768 * 0.75f;
    float fScaleB = g_f82BAE768 * 0.65f;
    m_bUnknown18 = false;
    g_pGlobalControlsProfile = this;
    m_fUnknown1C = g_f82BAE748;
    m_fUnknown20 = g_f82BAE748;
    m_fUnknown24 = g_f82BAE748;
    m_fUnknown28 = g_f82BAE748;
    m_nUnknown2C[0] = 2000;
    m_nUnknown2C[1] = 0;
    m_nUnknown2C[2] = 2000;
    m_nUnknown2C[3] = 0;
    p[0xf] = 0x40c00000;
    p[0x10] = 0x40800000;
    p[0x11] = 0x40c00000;
    p[0x12] = 0x40800000;
    m_nUnknown4C = 0;
    p[0x14] = 0xbf95adf0;
    p[0x15] = 0x3f95adf0;
    p[0x16] = 0x40200000;
    p[0x17] = 0x3fc90fdb;
    p[0x18] = 0xbf91361e;
    p[0x19] = 0x3dfa35dd;
    p[0x1a] = 0xbe860a92;
    m_fUnknown6C = fScaleA;
    m_fUnknown70 = fScaleB;
}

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

extern void sub_8270E458(void* pThis);              // retail 8270E458 (member dtor helper), declared only
extern char Vtbl_82075144[];                        // retail 82075144 (base vtable; slot 0 = 825D4E18)

// retail 822C5FD0 (PROVISIONAL name): scalar deleting destructor; clears the singleton pointer 82DE258C.
// Owner: stores NULL to 82DE258C, which cGlobalControlsProfile::cGlobalControlsProfile (822C5EC8) sets.
cGlobalControlsProfile* cGlobalControlsProfile_DeletingDtor_822C5FD0(cGlobalControlsProfile* pThis, unsigned nFlags)
{
    *(char**)pThis = Vtbl_82075144;
    g_pGlobalControlsProfile = 0;
    sub_8270E458((char*)pThis + 8);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}
