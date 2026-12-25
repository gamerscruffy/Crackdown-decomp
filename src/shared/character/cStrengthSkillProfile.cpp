// z:\rtw\depts\prog\libraries\shared\character\cStrengthSkillProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cStrengthSkillProfile.h"
#include "fundamental/Memory.h"

// retail 8229AD80 (no .pdata)
const char* cStrengthSkillProfile::RetName() const
{
    return "cStrengthSkillProfile";
}

// retail 82B14708: static initialiser registering the class with the RWS class factory (object 82E5286A).
RWS_REGISTERCLASS(cStrengthSkillProfile, 0x380);

extern char Vtbl_8208AA90[]; // retail 8208AA90
extern char Vtbl_8208AB94[]; // retail 8208AB94
extern char Vtbl_8208ABAC[]; // retail 8208ABAC
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_8208ABC4[]; // retail 8208ABC4
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (std::string::_Tidy)
struct sRaw_8229ACB8 { char b[0x380]; };
extern void* sub_823988F0(void* pMem, const RWS::CAttributePacket& attr); // retail 823988F0 (cNonGameBase::cNonGameBase(attr))
RWS::CAttributeHandler* cStrengthSkillProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 8229ACB8
{
    char* pMem = (char*)new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\character\\cStrengthSkillProfile.h", 0x2e) sRaw_8229ACB8;
    if (pMem)
    {
        sub_823988F0(pMem, attr);
        *(int*)pMem = (int)Vtbl_8208AA90;
        *(int*)(pMem + 0x18) = (int)Vtbl_8208AB94;
        *(int*)(pMem + 0x20) = (int)Vtbl_8208ABAC;
        *(int*)(pMem + 0x34) = (int)Vtbl_820A15F4;
        *(int*)(pMem + 0x40) = (int)Vtbl_8208ABC4;
        sub_8213BFF8(pMem + 0x100, 0, 0);
        *(int*)(pMem + 0x11c) = 0;
        *(short*)(pMem + 0x120) = 0;
        *(short*)(pMem + 0x122) = 0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}

cStrengthSkillProfile::~cStrengthSkillProfile() // retail 822C6758
{
    UnLinkMsg(m_Msg11C);
}

extern float g_afUnknown82BAE734[]; // retail 82BAE734 (float table; [4] = 82BAE744, [5] = 82BAE748)
extern float g_fUnknown82BA8634;    // retail 82BA8634
extern int g_nRetOk_82E508B8;
extern float g_f82070428;    // retail 82070428 (0.0001f)       // retail 82E508B8

// retail 822C6820 - PROVISIONAL name: resets the profile's tunables to their defaults (r3 = result slot that receives 82E508B8, r4 = the profile). Fills the 0x150 / 0x2B8 float tables, the 0x318 / 0x330 / 0x348 columns and the packed flag bytes at +0x378 / +0x379.
void sub_822C6820(int* pResult, cStrengthSkillProfile* pThis)
{
    char* p = reinterpret_cast<char*>(pThis);
    unsigned char b379 = *reinterpret_cast<unsigned char*>(p + 0x379);
    unsigned char b378 = *reinterpret_cast<unsigned char*>(p + 0x378);
    float fZero = g_afUnknown82BAE734[4];
    *reinterpret_cast<float*>(p + 0x124) = fZero;
    *reinterpret_cast<float*>(p + 0x128) = fZero;
    *reinterpret_cast<float*>(p + 0x12C) = fZero;
    *reinterpret_cast<float*>(p + 0x130) = fZero;
    *reinterpret_cast<float*>(p + 0x134) = 2.0f;
    *reinterpret_cast<float*>(p + 0x138) = fZero;
    *reinterpret_cast<unsigned char*>(p + 0x379) = b379 & 0xDF;
    *reinterpret_cast<unsigned char*>(p + 0x379) = b379 & 0x9F;
    *reinterpret_cast<int*>(p + 0x13C) = *reinterpret_cast<int*>(&g_afUnknown82BAE734[0]);
    *reinterpret_cast<unsigned char*>(p + 0x379) = b379 & 0x1F;
    *reinterpret_cast<int*>(p + 0x140) = *reinterpret_cast<int*>(&g_afUnknown82BAE734[0]);
    *reinterpret_cast<unsigned char*>(p + 0x378) = b378 & 0xFE;
    *reinterpret_cast<int*>(p + 0x144) = *reinterpret_cast<int*>(&g_afUnknown82BAE734[0]);
    *reinterpret_cast<unsigned char*>(p + 0x378) = b378 & 0xFC;
    *reinterpret_cast<int*>(p + 0x148) = *reinterpret_cast<int*>(&g_afUnknown82BAE734[0]);
    *reinterpret_cast<float*>(p + 0x308) = 0.0f;
    *reinterpret_cast<float*>(p + 0x30C) = 0.0f;
    *reinterpret_cast<unsigned char*>(p + 0x378) = b378 & 0xF8;
    *reinterpret_cast<int*>(p + 0x14C) = *reinterpret_cast<int*>(&g_afUnknown82BAE734[0]);
    char* pTable = p + 0x150;
    char* pCol = p + 0x2CC;
    for (int i = 5; i != 0; --i)
    {
        float* f = reinterpret_cast<float*>(pTable);
        f[0x3C] = fZero; f[0] = fZero; f[0x1E] = fZero;
        f[0x3D] = fZero; f[1] = fZero; f[0x1F] = fZero;
        f[0x3E] = fZero; f[2] = fZero; f[0x20] = fZero;
        f[0x3F] = fZero; f[3] = fZero; f[0x21] = fZero;
        f[0x40] = fZero; f[4] = fZero; f[0x22] = fZero;
        f[0x41] = fZero; f[5] = fZero; f[0x23] = fZero;
        pTable += 0x18;
        float* c = reinterpret_cast<float*>(pCol);
        c[-5] = fZero; c[0] = fZero; c[5] = fZero; c[10] = fZero;
        pCol += 4;
    }
    *reinterpret_cast<float*>(p + 0x310) = g_afUnknown82BAE734[5];
    *reinterpret_cast<float*>(p + 0x314) = g_afUnknown82BAE734[5];
    float fScale = g_fUnknown82BA8634;
    char* pRow = p + 0x330;
    for (int i = 6; i != 0; --i)
    {
        float* r = reinterpret_cast<float*>(pRow);
        r[-6] = 5.0f;
        r[0] = fScale;
        r[6] = 100.0f;
        pRow += 4;
    }
    *reinterpret_cast<float*>(p + 0x360) = fZero;
    *reinterpret_cast<float*>(p + 0x364) = fZero;
    *reinterpret_cast<float*>(p + 0x368) = fZero;
    *reinterpret_cast<short*>(p + 0x370) = 300;
    *reinterpret_cast<short*>(p + 0x372) = 300;
    *reinterpret_cast<short*>(p + 0x374) = 0;
    *reinterpret_cast<unsigned char*>(p + 0x378) = *reinterpret_cast<unsigned char*>(p + 0x378) & 7;
    *reinterpret_cast<short*>(p + 0x376) = 100;
    *reinterpret_cast<int*>(p + 0x36C) = 0;
    *pResult = g_nRetOk_82E508B8;
}

void cStrengthSkillProfile::HandleAttributes(const RWS::CAttributePacket& attr) // retail 822C6A40
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cStrengthSkillProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            m_sUnknown100 = Fun_Runtime::cString((const char*)&cursor.m_pEntry->m_Data);
            RegisterAndLinkMsg((char*)this + 0x18, &m_Msg11C, (const char*)&cursor.m_pEntry->m_Data, "return cStrengthSkillProfile*");
            break;
        case 1: m_fUnknown124 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 2: m_fUnknown128 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 3: m_fUnknown130 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 4: m_fUnknown134 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 5: m_fUnknown138 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 6: m_bUnknown379_20 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 7: m_bUnknown379_40 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 8: m_nUnknown13C = g_83058EA8[SwapU32(&cursor.m_pEntry->m_Data)]; break;
        case 9: m_nUnknown140 = g_83058EA8[SwapU32(&cursor.m_pEntry->m_Data)]; break;
        case 10: m_bUnknown379_80 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 11: m_nUnknown144 = g_83058EA8[SwapU32(&cursor.m_pEntry->m_Data)]; break;
        case 12: m_bUnknown378_01 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 13: m_nUnknown148 = g_83058EA4[SwapU32(&cursor.m_pEntry->m_Data)]; break;
        case 14: m_bUnknown378_02 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 15: m_nUnknown14C = g_83058EA8[SwapU32(&cursor.m_pEntry->m_Data)]; break;
        case 16: m_bUnknown378_04 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 17: m_fUnknown308 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 18: m_fUnknown30C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 19: m_fUnknown150 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 20: m_fUnknown1C8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 21: m_fUnknown240 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 22: m_fUnknown154 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 23: m_fUnknown1CC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 24: m_fUnknown244 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 25: m_fUnknown158 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 26: m_fUnknown1D0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 27: m_fUnknown248 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 28: m_fUnknown15C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 29: m_fUnknown1D4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 30: m_fUnknown24C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 31: m_fUnknown160 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 32: m_fUnknown1D8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 33: m_fUnknown250 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 34: m_fUnknown164 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 35: m_fUnknown1DC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 36: m_fUnknown254 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 37: m_fUnknown2B8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 38: m_fUnknown2CC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 39: m_fUnknown2E0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 40: m_fUnknown2F4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 41: m_fUnknown168 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 42: m_fUnknown1E0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 43: m_fUnknown258 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 44: m_fUnknown16C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 45: m_fUnknown1E4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 46: m_fUnknown25C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 47: m_fUnknown170 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 48: m_fUnknown1E8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 49: m_fUnknown260 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 50: m_fUnknown174 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 51: m_fUnknown1EC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 52: m_fUnknown264 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 53: m_fUnknown178 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 54: m_fUnknown1F0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 55: m_fUnknown268 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 56: m_fUnknown17C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 57: m_fUnknown1F4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 58: m_fUnknown26C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 59: m_fUnknown2BC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 60: m_fUnknown2D0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 61: m_fUnknown2E4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 62: m_fUnknown2F8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 63: m_fUnknown180 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 64: m_fUnknown1F8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 65: m_fUnknown270 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 66: m_fUnknown184 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 67: m_fUnknown1FC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 68: m_fUnknown274 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 69: m_fUnknown188 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 70: m_fUnknown200 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 71: m_fUnknown278 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 72: m_fUnknown18C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 73: m_fUnknown204 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 74: m_fUnknown27C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 75: m_fUnknown190 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 76: m_fUnknown208 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 77: m_fUnknown280 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 78: m_fUnknown194 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 79: m_fUnknown20C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 80: m_fUnknown284 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 81: m_fUnknown2C0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 82: m_fUnknown2D4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 83: m_fUnknown2E8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 84: m_fUnknown2FC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 85: m_fUnknown198 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 86: m_fUnknown210 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 87: m_fUnknown288 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 88: m_fUnknown19C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 89: m_fUnknown214 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 90: m_fUnknown28C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 91: m_fUnknown1A0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 92: m_fUnknown218 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 93: m_fUnknown290 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 94: m_fUnknown1A4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 95: m_fUnknown21C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 96: m_fUnknown294 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 97: m_fUnknown1A8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 98: m_fUnknown220 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 99: m_fUnknown298 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 100: m_fUnknown1AC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 101: m_fUnknown224 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 102: m_fUnknown29C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 103: m_fUnknown2C4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 104: m_fUnknown2D8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 105: m_fUnknown2EC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 106: m_fUnknown300 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 107: m_fUnknown1B0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 108: m_fUnknown228 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 109: m_fUnknown2A0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 110: m_fUnknown1B4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 111: m_fUnknown22C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 112: m_fUnknown2A4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 113: m_fUnknown1B8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 114: m_fUnknown230 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 115: m_fUnknown2A8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 116: m_fUnknown1BC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 117: m_fUnknown234 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 118: m_fUnknown2AC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 119: m_fUnknown1C0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 120: m_fUnknown238 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 121: m_fUnknown2B0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 122: m_fUnknown1C4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 123: m_fUnknown23C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 124: m_fUnknown2B4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 125: m_fUnknown2C8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 126: m_fUnknown2DC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 127: m_fUnknown2F0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 128: m_fUnknown304 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 129: m_fUnknown310 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 130: m_fUnknown314 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 131: m_fUnknown318 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 132: m_fUnknown330 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 133: m_fUnknown348 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 134: m_fUnknown31C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 135: m_fUnknown334 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 136: m_fUnknown34C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 137: m_fUnknown320 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 138: m_fUnknown338 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 139: m_fUnknown350 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 140: m_fUnknown324 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 141: m_fUnknown33C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 142: m_fUnknown354 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 143: m_fUnknown328 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 144: m_fUnknown340 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 145: m_fUnknown358 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 146: m_fUnknown32C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 147: m_fUnknown344 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 148: m_fUnknown35C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 149: m_fUnknown368 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 150: m_fUnknown360 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 151: m_fUnknown364 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 152: m_nUnknown370 = (short)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 153: m_nUnknown372 = (short)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 154: m_nUnknown374 = (short)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 155: m_nUnknown376 = (short)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 156: m_bUnknown378_80 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 157: m_bUnknown378_40 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 158: m_bUnknown378_08 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 159: m_nUnknown36C = SwapU32(&cursor.m_pEntry->m_Data); break;
        case 160: m_bUnknown378_20 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 161: m_bUnknown378_10 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 822C8AD0: when the queried id equals the id stored at the primary +0x104, returns the primary object (this - 0x18).
void cStrengthSkillProfile::Unknown822C8AD0(char* pSubObject, unsigned* pQuery)
{
    if (pQuery[0] == *reinterpret_cast<unsigned*>(pSubObject + 0x104))
        pQuery[1] = reinterpret_cast<unsigned>(pSubObject - 0x18);
}

// retail 822C8AF0 PROVISIONAL name. Finds the first of 6 break points (row nRow+0x18) that fValue does not exceed and
// interpolates between the rows nRow+0xE and nRow+0x13 there; falls through to the 82BAE744 default.
float cStrengthSkillProfile::Unknown822C8AF0(const float* pTable, float fValue, int nUnused, int nRow)
{
    float fDefault = g_afUnknown82BAE734[4];
    const float* pKeys = pTable + (nRow + 0x18) * 6;
    float fPrevKey = fDefault;
    float fKey = fDefault;
    float fLo = fDefault;
    float fHi = fDefault;
    for (int i = 0; i < 6; ++i)
    {
        float fCur = pKeys[i];
        if (fValue <= fCur)
        {
            fHi = pTable[(nRow + 0x13) * 6 + i];
            fKey = fCur;
            fLo = pTable[(nRow + 0xE) * 6 + i];
            break;
        }
        fPrevKey = fCur;
    }
    float fSpan = fKey - fPrevKey;
    if (fSpan <= g_f82070428)
        return fKey;
    return (fValue - fPrevKey) / fSpan * (fHi - fLo) + fLo;
}

extern int* sub_82484D88(void* pBuf, void* pThis, void* pPrototype); // retail 82484D88 (cDynamicBody::Init, sret)
extern int g_nRetOk_82E508B8;                                         // retail 82E508B8
extern int g_nRetFailed_82BAE760;                                     // retail 82BAE760
extern void** g_pObj82DE3EE8;                                         // retail 82DE3EE8

// retail 822B7DE0 (PROVISIONAL name; vtable slot 24 of cStrengthSkillProfile table): runs the cDynamicBody init on pThis and, on success, calls virtual slot 0x107 and caches the id returned by the global object's slot 9 at pThis+0x1078.
int* cStrengthSkillProfile_Slot24_822B7DE0(int* pOut, char* pThis, void* pPrototype)
{
    int aBuf[2];
    if (*sub_82484D88(aBuf, pThis, pPrototype) != g_nRetOk_82E508B8)
    {
        *pOut = g_nRetFailed_82BAE760;
        return pOut;
    }
    typedef void (*tVoid)(void*);
    (*(tVoid**)pThis)[0x41C / 4](pThis);
    typedef short (*tShort)(void*);
    *(short*)(pThis + 0x1078) = (*(tShort**)g_pObj82DE3EE8)[0x24 / 4](g_pObj82DE3EE8);
    *pOut = g_nRetOk_82E508B8;
    return pOut;
}

extern void sub_822C6758(void* pThis, unsigned nFlags); // retail 822C6758 (cStrengthSkillProfile scalar deleting destructor)

// retail 82317308 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cStrengthSkillProfile_Slot0_82317308(char* pThis, unsigned nFlags)
{
    sub_822C6758(pThis - 0x18, nFlags);
}

// retail 82317378 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cStrengthSkillProfile_Slot0_82317378(char* pThis, unsigned nFlags)
{
    sub_822C6758(pThis - 0x20, nFlags);
}

// retail 82317390 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cStrengthSkillProfile_Slot0_82317390(char* pThis, unsigned nFlags)
{
    sub_822C6758(pThis - 0x40, nFlags);
}
