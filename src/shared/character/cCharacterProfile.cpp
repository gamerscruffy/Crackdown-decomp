// z:\rtw\depts\prog\libraries\shared\character\cCharacterProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cCharacterProfile.h"

// retail 822980F8 (no .pdata)
const char* cCharacterProfile::RetName() const
{
    return "cCharacterProfile";
}

// retail 82B14588: static initialiser registering the class with the RWS class factory (object 82E52862).
RWS_REGISTERCLASS(cCharacterProfile, 0x2A0);

void cCharacterProfile::HandleAttributes(const RWS::CAttributePacket& attr) // retail 822C1AC0
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cCharacterProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            m_sUnknown270 = Fun_Runtime::cString((const char*)&cursor.m_pEntry->m_Data);
            RegisterAndLinkMsg(m_Unknown18, &m_nUnknown28C, (const char*)&cursor.m_pEntry->m_Data, "return cCharacterProfile*");
            break;
        case 1: m_fUnknown148 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 2: m_fUnknown14C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 3: m_fUnknown150 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 4: m_fUnknown154 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 5: m_fUnknown158 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 6: m_fUnknown15C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 7: m_fUnknown100 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 8: m_fUnknown104 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 9: m_fUnknown108 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 10: m_fUnknown10C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 11: m_fUnknown140 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 12: m_fUnknown110 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 13: m_fUnknown114 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 14: m_fUnknown118 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 15: m_fUnknown11C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 16: m_fUnknown120 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 17: m_fUnknown124 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 18: m_fUnknown128 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 19: m_fUnknown12C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 20: m_fUnknown130 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 21: m_fUnknown134 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 22: m_fUnknown138 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 23: m_fUnknown13C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 27: m_fUnknown160 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 28: m_fUnknown164 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 29: m_fUnknown168 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 30: m_fUnknown16C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 33: m_fUnknown170 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 34: m_fUnknown174 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 35: m_fUnknown178 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 36: m_fUnknown17C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 37: m_fUnknown180 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 38: m_fUnknown184 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 39: m_fUnknown188 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 40: m_fUnknown18C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 41: m_fUnknown190 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 42: m_fUnknown194 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 43: m_fUnknown198 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 44: m_fUnknown19C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 45: m_fUnknown1A0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 46: m_fUnknown1A4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 47: m_fUnknown1A8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 48: m_fUnknown1AC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 49: m_fUnknown1B0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 50: m_fUnknown1B4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 51: m_fUnknown1C8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 52: m_fUnknown1CC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 53: m_fUnknown1D0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 54: m_fUnknown1D4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 55: m_fUnknown1D8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 56: m_fUnknown1B8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 57: m_fUnknown1BC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 58: m_fUnknown1C0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 59: m_fUnknown1C4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 60: m_fUnknown1E8 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 61: m_fUnknown1EC = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 62: m_fUnknown1F0 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 63: m_fUnknown1F4 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 64: m_fUnknown1F8 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        case 65: m_fUnknown1FC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 66: m_fUnknown200 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 67: m_fUnknown1E4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 68: m_fUnknown1E0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 70: m_fUnknown208 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 71: m_fUnknown20C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 72: m_fUnknown210 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 73: m_fUnknown214 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 74: m_fUnknown218 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 75: m_fUnknown21C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 76: m_fUnknown220 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 77: m_fUnknown224 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 78: m_fUnknown228 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 79: m_fUnknown22C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 80: m_fUnknown234 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 81: m_fUnknown238 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 82: m_fUnknown23C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 83: m_fUnknown240 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 84: m_nUnknown244 = SwapU32(&cursor.m_pEntry->m_Data); break;
        case 85: m_nUnknown248 = SwapU32(&cursor.m_pEntry->m_Data); break;
        case 86: m_nUnknown230 = SwapU32(&cursor.m_pEntry->m_Data); break;
        case 87: m_vUnknown260 = ReadEntryVector(*cursor.m_pEntry); break;
        case 88: m_fUnknown24C = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 89: m_fUnknown250 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 90: m_fUnknown254 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 91: m_nUnknown258 = SwapU32(&cursor.m_pEntry->m_Data); break;
        case 92: m_fUnknown25C = SwapFloat(&cursor.m_pEntry->m_Data) * 0.447039992f; break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

extern char Vtbl_8208A940[]; extern char Vtbl_8208AA44[]; extern char Vtbl_8208AA5C[]; extern char Vtbl_820A15F4[]; extern char Vtbl_8208AA74[];
extern void* sub_827101E0(void* p, const void* pArg); // retail 827101E0
extern void sub_82710028(void* pId); // retail 82710028 (releases an event id)
extern void sub_8213BFF8(void* pStr, int, int); // retail 8213BFF8 (std::wstring::_Tidy)
extern void sub_823988F0(void* pThis, const RWS::CAttributePacket& attr); // retail 823988F0 (cNonGameBase::cNonGameBase)
extern char g_Vtbl8208AA44[], g_Vtbl8208AA5C[], g_Vtbl820A15F4[], g_Vtbl8208AA74[]; // secondary vtables (PROVISIONAL names)
extern unsigned int g_nUnknown82BAE734[8]; // retail 82BAE734..52 (float constants read as words; [4]=82BAE744, [5]=82BAE748)
extern unsigned int g_nUnknown8306F480[4]; // retail 8306F480..8C (vector constant)

// retail 822C1690: raw-offset constructor. Runs the cNonGameBase constructor body, then sets the secondary vtables and defaults every
// profile word (the retail code reads the float constants at 82BAE734/44/48 as words).
cCharacterProfile::cCharacterProfile(const RWS::CAttributePacket& attr)
{
    unsigned int* p = reinterpret_cast<unsigned int*>(this);
    unsigned int c = g_nUnknown82BAE734[0];
    unsigned int a = g_nUnknown82BAE734[4];
    unsigned int b = g_nUnknown82BAE734[5];
    sub_823988F0(this, attr);
    p[6] = (unsigned int)g_Vtbl8208AA44;
    p[8] = (unsigned int)g_Vtbl8208AA5C;
    p[0xd] = (unsigned int)g_Vtbl820A15F4;
    p[0x10] = (unsigned int)g_Vtbl8208AA74;
    p[0x98] = 0;
    p[0x99] = 0;
    p[0x9a] = 0;
    sub_8213BFF8(p + 0x9c, 0, 0);
    p[0xa3] = 0;
    *(unsigned short*)(p + 0xa4) = 0;
    *(unsigned short*)((char*)p + 0x292) = 0;
    p[0x40] = b;
    p[0x41] = a;
    p[0x42] = b;
    p[0x43] = a;
    p[0x44] = b;
    p[0x45] = b;
    p[0x46] = b;
    p[0x47] = b;
    p[0x48] = b;
    p[0x49] = b;
    p[0x4a] = b;
    p[0x4b] = b;
    p[0x4c] = b;
    p[0x4d] = b;
    p[0x4e] = b;
    p[0x4f] = b;
    p[0x50] = b;
    p[0x51] = 0x400f0d84;
    p[0x52] = b;
    p[0x53] = b;
    p[0x54] = b;
    p[0x55] = b;
    p[0x56] = b;
    p[0x57] = b;
    p[0x58] = a;
    p[0x59] = a;
    p[0x5a] = a;
    p[0x5b] = a;
    p[0x5c] = b;
    p[0x5d] = b;
    p[0x5e] = 0x4041fbe7;
    p[0x5f] = b;
    p[0x61] = 0x4041fbe7;
    p[0x60] = b;
    p[0x62] = b;
    p[0x64] = 0x4041fbe7;
    p[0x63] = b;
    p[0x65] = b;
    p[0x67] = 0x4041fbe7;
    p[0x66] = b;
    p[0x68] = b;
    p[0x6a] = 0x4041fbe7;
    p[0x69] = b;
    p[0x6b] = b;
    p[0x6d] = 0x4041fbe7;
    p[0x6c] = b;
    p[0x6e] = b;
    p[0x6f] = b;
    p[0x70] = b;
    *(unsigned char*)(p + 0x77) = 0;
    p[0x71] = a;
    p[0x74] = 0x40400000;
    p[0x72] = 0x41c80000;
    p[0x73] = 0x41f00000;
    p[0x76] = 0;
    p[0x78] = a;
    p[0x79] = 0x3d4ccccd;
    p[0x7a] = 0x3f800000;
    p[0x7c] = 0x41700000;
    p[0x7b] = 0x41200000;
    p[0x7d] = 0x41200000;
    p[0x7e] = 0x41200000;
    p[0x7f] = 0x40000000;
    p[0x80] = 0x40a00000;
    p[0x81] = 0x3eae147b;
    p[0x82] = a;
    p[0x83] = a;
    p[0x84] = a;
    p[0x85] = a;
    p[0x86] = a;
    p[0x87] = a;
    p[0x8d] = a;
    p[0x88] = b;
    p[0x89] = 0x41f00000;
    p[0x8a] = a;
    p[0x8c] = 0;
    p[0x8b] = a;
    p[0x8e] = a;
    p[0x91] = 2;
    p[0x8f] = b;
    p[0x92] = 6;
    p[0x90] = 0x40a00000;
    p[0x93] = a;
    p[0x94] = b;
    p[0x95] = a;
    p[0x96] = c;
    p[0x97] = a;
    p[0x98] = g_nUnknown8306F480[0];
    p[0x99] = g_nUnknown8306F480[1];
    p[0x9a] = g_nUnknown8306F480[2];
    p[0x9b] = g_nUnknown8306F480[3];
}

extern void sub_82398E60(void* p); // retail 82398E60 (cNonGameBase::~cNonGameBase)

// retail 822C19F8: cCharacterProfile scalar deleting destructor (owner: slot 0 of vtable 8208A940, slot 11 is cCharacterProfile::RetName).
// Re-points the vtables, unlinks the handler at +0x18 from the event id at +0x28C, releases the id, frees the string at +0x270,
// runs the cNonGameBase destructor and frees the object when bit 0 of nFlags is set.
void* DeletingDtor_822C19F8(void* pThis, unsigned int nFlags)
{
    char* p = reinterpret_cast<char*>(pThis);
    *reinterpret_cast<char**>(p + 0x00) = Vtbl_8208A940;
    *reinterpret_cast<char**>(p + 0x18) = Vtbl_8208AA44;
    *reinterpret_cast<char**>(p + 0x20) = Vtbl_8208AA5C;
    *reinterpret_cast<char**>(p + 0x34) = Vtbl_820A15F4;
    *reinterpret_cast<char**>(p + 0x40) = Vtbl_8208AA74;
    sub_827101E0(p + 0x18, p + 0x28C);
    sub_82710028(p + 0x28C);
    sub_8213BFF8(p + 0x270, 1, 0);
    sub_82398E60(pThis);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 822C3040 (no .pdata): if *pQuery equals the id at +0x274, stores the base object (this-0x18) into pQuery[1]
void cCharacterProfile_MatchId_822C3040(char* pThis, int* pQuery)
{
    if (static_cast<unsigned int>(pQuery[0]) != *reinterpret_cast<unsigned int*>(pThis + 0x274))
        return;
    pQuery[1] = reinterpret_cast<int>(pThis - 0x18);
}


// retail 823173B8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void* cCharacterProfile_Slot0_823173B8(char* pThis, unsigned nFlags)
{
    return DeletingDtor_822C19F8(pThis - 0x18, nFlags);
}

// retail 82317430 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void* cCharacterProfile_Slot0_82317430(char* pThis, unsigned nFlags)
{
    return DeletingDtor_822C19F8(pThis - 0x20, nFlags);
}

// retail 82317438 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void* cCharacterProfile_Slot0_82317438(char* pThis, unsigned nFlags)
{
    return DeletingDtor_822C19F8(pThis - 0x40, nFlags);
}
