// Z:\RTW\Depts\Prog\Libraries\Shared\HUD/HUD_cManager.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "HUD_cManager.h"
#include "rwlegacy/src/plcore/bastream.h"

// retail 82B24EC0: static initialiser registering the class with the RWS class factory (object 83083094).
RWS_REGISTERCLASS(cHUDSettings, 0x20);

float g_fHUDSetting82BA8E0C = 1600.0f;
float g_fHUDSetting82BA8E00 = 5.0f;
float g_fHUDSetting82BA8DFC = 60.0f;
float g_fHUDSetting82BA8E08 = 75.0f;
float g_fHUDSetting82BA8E04 = 100.0f;
unsigned short g_nHUDSetting82DE4094;
unsigned short g_nHUDSetting82DE4098;

// retail 823FF848
void cHUDSettings::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cHUDSettings";
    cursor.Step(0);

    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            g_fHUDSetting82BA8E0C = fValue * fValue;
            break;
        }
        case 1:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            g_fHUDSetting82BA8E00 = fValue;
            break;
        }
        case 2:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            g_fHUDSetting82BA8DFC = fValue;
            break;
        }
        case 3:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            g_fHUDSetting82BA8E08 = fValue;
            break;
        }
        case 4:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            g_fHUDSetting82BA8E04 = fValue;
            break;
        }
        case 5:
        {
            unsigned short nValue = *reinterpret_cast<const unsigned short*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative16(&nValue, 2);
            g_nHUDSetting82DE4094 += nValue;
            break;
        }
        case 6:
        {
            unsigned short nValue = *reinterpret_cast<const unsigned short*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative16(&nValue, 2);
            g_nHUDSetting82DE4098 += nValue;
            break;
        }
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
