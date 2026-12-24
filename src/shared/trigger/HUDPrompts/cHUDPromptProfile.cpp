// z:\rtw\depts\prog\libraries\shared\trigger\hudprompts\cHUDPromptProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cHUDPromptProfile.h"

// retail 82B3BDC8: static initialiser registering the class with the RWS class factory (object 830CC9D3).
RWS_REGISTERCLASS(cHUDPromptProfile, 0x18);

std::map<int, sHUDPromptSetting> g_mHUDPromptSettings;

static unsigned int Swap16(const RWS::CAttributePacket& attr)
{
    unsigned short n = *reinterpret_cast<const unsigned short*>(attr.m_Data);
    return static_cast<unsigned short>((n << 8) | (n >> 8));
}

static unsigned int Swap32(const RWS::CAttributePacket& attr)
{
    unsigned int n = attr.m_Data[0];
    return (n >> 24) | ((n >> 8) & 0xFF00) | ((n << 8) & 0xFF0000) | (n << 24);
}

// each prompt has a pair of attribute types; the first of the pair also clears the entry
#define HUD_VALUE0(key) \
    g_mHUDPromptSettings[key] = sHUDPromptSetting(); \
    g_mHUDPromptSettings[key].m_nValue0 = Swap16(*cursor.m_pEntry); \
    break;
#define HUD_VALUE1(key) \
    g_mHUDPromptSettings[key].m_nValue1 = Swap16(*cursor.m_pEntry); \
    break;

// retail 825896E0
void cHUDPromptProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cHUDPromptProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: g_n82DE409C = Swap32(*cursor.m_pEntry); break;
        case 1: g_n82DE40A0 = static_cast<unsigned short>(Swap32(*cursor.m_pEntry)); break;
        case 2: g_n82DE40A4 = static_cast<unsigned short>(Swap32(*cursor.m_pEntry)); break;
        case 3: HUD_VALUE0(0x2)
        case 4: HUD_VALUE1(0x2)
        case 5: HUD_VALUE0(0x4)
        case 6: HUD_VALUE1(0x4)
        case 7: HUD_VALUE0(0x9)
        case 8: HUD_VALUE1(0x9)
        case 9: HUD_VALUE0(0xD)
        case 10: HUD_VALUE1(0xD)
        case 11: HUD_VALUE0(0xF)
        case 12: HUD_VALUE1(0xF)
        case 13: HUD_VALUE0(0x13)
        case 14: HUD_VALUE1(0x13)
        case 15: HUD_VALUE0(0x23)
        case 16: HUD_VALUE1(0x23)
        case 17: HUD_VALUE0(0x24)
        case 18: HUD_VALUE1(0x24)
        case 19: HUD_VALUE0(0x25)
        case 20: HUD_VALUE1(0x25)
        case 21: HUD_VALUE0(0x3A)
        case 22: HUD_VALUE1(0x3A)
        case 23: HUD_VALUE0(0x4F)
        case 24: HUD_VALUE1(0x4F)
        case 25: HUD_VALUE0(0x50)
        case 26: HUD_VALUE1(0x50)
        case 27: HUD_VALUE0(0x6F)
        case 28: HUD_VALUE1(0x6F)
        case 29: HUD_VALUE0(0x70)
        case 30: HUD_VALUE1(0x70)
        case 31: HUD_VALUE0(0x71)
        case 32: HUD_VALUE1(0x71)
        case 33: HUD_VALUE0(0x72)
        case 34: HUD_VALUE1(0x72)
        case 35: HUD_VALUE0(0x73)
        case 36: HUD_VALUE1(0x73)
        case 37: HUD_VALUE0(0x74)
        case 38: HUD_VALUE1(0x74)
        case 39: HUD_VALUE0(0x75)
        case 40: HUD_VALUE1(0x75)
        case 41: HUD_VALUE0(0x76)
        case 42: HUD_VALUE1(0x76)
        case 43: HUD_VALUE0(0x77)
        case 44: HUD_VALUE1(0x77)
        case 45: HUD_VALUE0(0x78)
        case 46: HUD_VALUE1(0x78)
        case 47: HUD_VALUE0(0x79)
        case 48: HUD_VALUE1(0x79)
        case 49: HUD_VALUE0(0x7A)
        case 50: HUD_VALUE1(0x7A)
        case 51: HUD_VALUE0(0x7B)
        case 52: HUD_VALUE1(0x7B)
        case 53: HUD_VALUE0(0x7C)
        case 54: HUD_VALUE1(0x7C)
        case 55: HUD_VALUE0(0x7D)
        case 56: HUD_VALUE1(0x7D)
        case 57: HUD_VALUE0(0x7E)
        case 58: HUD_VALUE1(0x7E)
        case 59: HUD_VALUE0(0x7F)
        case 60: HUD_VALUE1(0x7F)
        case 61: HUD_VALUE0(0x80)
        case 62: HUD_VALUE1(0x80)
        case 63: HUD_VALUE0(0x81)
        case 64: HUD_VALUE1(0x81)
        case 65: HUD_VALUE0(0x82)
        case 66: HUD_VALUE1(0x82)
        case 67: HUD_VALUE0(0x83)
        case 68: HUD_VALUE1(0x83)
        case 69: HUD_VALUE0(0x87)
        case 70: HUD_VALUE1(0x87)
        case 71: HUD_VALUE0(0xC6)
        case 72: HUD_VALUE1(0xC6)
        case 73: HUD_VALUE0(0xCC)
        case 74: HUD_VALUE1(0xCC)
        case 75: HUD_VALUE0(0xCD)
        case 76: HUD_VALUE1(0xCD)
        case 77: HUD_VALUE0(0xCE)
        case 78: HUD_VALUE1(0xCE)
        case 79: HUD_VALUE0(0xF6)
        case 80: HUD_VALUE1(0xF6)
        case 81: HUD_VALUE0(0xF7)
        case 82: HUD_VALUE1(0xF7)
        case 83: HUD_VALUE0(0xF8)
        case 84: HUD_VALUE1(0xF8)
        case 85: HUD_VALUE0(0xFA)
        case 86: HUD_VALUE1(0xFA)
        case 87: HUD_VALUE0(0x104)
        case 88: HUD_VALUE1(0x104)
        case 89: HUD_VALUE0(0x61)
        case 90: HUD_VALUE1(0x61)
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

#undef HUD_VALUE0
#undef HUD_VALUE1

// retail 8258AD40 (no .pdata): state word +4 == 5 -> +0x14 = 3
void cHUDPromptProfile_SetStateFrom5_8258AD40(char* pThis)
{
    if (*reinterpret_cast<unsigned int*>(pThis + 4) != 5)
        return;
    *reinterpret_cast<int*>(pThis + 0x14) = 3;
}

// retail 8258AD58 (no .pdata): state word +4 == 4 -> +0x14 = 3
void cHUDPromptProfile_SetStateFrom4_8258AD58(char* pThis)
{
    if (*reinterpret_cast<unsigned int*>(pThis + 4) != 4)
        return;
    *reinterpret_cast<int*>(pThis + 0x14) = 3;
}

// retail 8258AD70 (no .pdata): state word +4 not 4 or 5 -> +0x14 = 4
void cHUDPromptProfile_SetStateUnlessActive_8258AD70(char* pThis)
{
    unsigned int nState = *reinterpret_cast<unsigned int*>(pThis + 4);
    if (nState == 4)
        return;
    if (nState == 5)
        return;
    *reinterpret_cast<int*>(pThis + 0x14) = 4;
}
