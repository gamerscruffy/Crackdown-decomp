// z:\rtw\depts\prog\libraries\shared\physics\cCarDamageProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cCarDamageProfile.h"

// retail 824B1810 (no .pdata)
const char* cCarDamageProfile::RetName() const
{
    return "cCarDamageProfile";
}

// retail 82B2B678: static initialiser registering the class with the RWS class factory (object 8309E1D6).
RWS_REGISTERCLASS(cCarDamageProfile, 0x210);

#include "rws/eventhandler.h"
#include "rws/message.h"

extern void sub_827101E0(void* pHandler, void* pMsg); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8270E458(void* pThis);                // retail 8270E458 (attribute handler base cleanup)
extern char Vtbl_820B5070[];                          // retail 820B5070 (cCarDamageProfile)
extern char Vtbl_820B50A4[];                          // retail 820B50A4 (cCarDamageProfile event handler sub-object)
extern char Vtbl_82080E3C[];                          // retail 82080E3C (RWS::CEventHandler)
extern char Vtbl_82075144[];                          // retail 82075144 (RWS::CAttributeHandler)

// retail 824B1820: constructor (called from cCarDamageProfile::MakeNew). Raw-offset body; the 0x18 base sub-object (event handler) and
// the eight-float-per-record layout from +0x30 are unmodelled. Constants are 82C626C0/C4/CC/E4 (read-only float globals).
extern char Vtbl_82080E3C[];
void* sub_824B1820(void* pThis, int /*p*/)
{
    unsigned int* w = (unsigned int*)pThis;
    unsigned int c0 = *(unsigned int*)0x82C626C0;
    unsigned int c4 = *(unsigned int*)0x82C626C4;
    unsigned int cc = *(unsigned int*)0x82C626CC;
    unsigned int e4 = *(unsigned int*)0x82C626E4;
    w[1] = 0; w[2] = 0; w[3] = 0; w[4] = 0; w[5] = 0;
    w[6] = (unsigned int)Vtbl_82080E3C;
    w[7] = 1;
    w[0] = (unsigned int)Vtbl_820B5070;
    w[6] = (unsigned int)Vtbl_820B50A4;
    w[8] = 0;
    *(unsigned short*)((char*)pThis + 0x24) = 0;
    *(unsigned short*)((char*)pThis + 0x26) = 0;
    w[0xC] = c0; w[0xD] = c4;
    for (int k = 0; k < 5; k++)
    {
        unsigned int* b = w + 0x10 + 0x14 * k;
        b[0] = 0; b[1] = 0; b[2] = 0; b[4] = 0; b[5] = 0; b[6] = 0;
        b[8] = 0x44160000; b[9] = c0; b[10] = e4;
        if (k < 4)
        {
            b[0xC] = 0x41A00000;
            b[0x10] = c0; b[0x11] = c4;
        }
        else
        {
            b[0xC] = c0; b[0xD] = c4;
        }
    }
    w[0x70] = 0; w[0x71] = 0; w[0x72] = 0; w[0x74] = 0; w[0x75] = 0; w[0x76] = 0;
    w[0x78] = 0x44160000; w[0x79] = c0; w[0x7A] = e4;
    w[0x7C] = c0; w[0x7D] = cc; w[0x7E] = c0; w[0x7F] = cc;
    w[0x80] = c0; w[0x81] = c0;
    return pThis;
}

// retail 824B1A38: scalar deleting destructor.
void* cCarDamageProfile_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820B5070;
    *(void**)(p + 0x18) = Vtbl_820B50A4;
    sub_827101E0(p + 0x18, p + 0x20);
    ((RWS::CEventId*)(p + 0x20))->~CEventId();
    *(void**)(p + 0x18) = Vtbl_82080E3C;
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

void cCarDamageProfile::HandleAttributes(const RWS::CAttributePacket& attr) // retail 824B1AD0
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cCarDamageProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: RegisterAndLinkMsg(m_Unknown18, &m_nUnknown20, (const char*)&cursor.m_pEntry->m_Data, "return cCarDamageProfile*"); break;
        case 1: m_bUnknown28 = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 2:
            m_fUnknown30 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown80 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 3:
            m_fUnknown34 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown84 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 4:
            m_fUnknownB0 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown60 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 5:
            m_fUnknownB4 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown64 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 6:
            m_fUnknownB8 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f;
            m_fUnknown68 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f;
            break;
        case 7:
            m_fUnknownC0 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown70 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 8:
            m_fUnknown120 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknownD0 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 9:
            m_fUnknown124 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknownD4 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 10:
            m_fUnknown150 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown100 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 11:
            m_fUnknown154 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown104 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 12:
            m_fUnknown158 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f;
            m_fUnknown108 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f;
            break;
        case 13:
            m_fUnknown160 = SwapFloat(&cursor.m_pEntry->m_Data);
            m_fUnknown110 = SwapFloat(&cursor.m_pEntry->m_Data);
            break;
        case 14: m_fUnknown1B0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 15: m_fUnknown1B4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 16: m_fUnknown1E0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 17: m_fUnknown1E4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 18: m_fUnknown1E8 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 19: m_fUnknown170 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 20: m_fUnknown174 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 21: m_fUnknown1A0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 22: m_fUnknown1A4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 23: m_fUnknown1A8 = SwapFloat(&cursor.m_pEntry->m_Data) * 0.0174532924f; break;
        case 24: m_fUnknown1F0 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 25: m_fUnknown1F4 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 26: m_fUnknown1F8 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 27: m_fUnknown1FC = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 28: m_fUnknown200 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 29: m_fUnknown204 = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 30: m_vUnknown40 = ReadEntryVector(*cursor.m_pEntry); break;
        case 31: m_vUnknown50 = ReadEntryVector(*cursor.m_pEntry); break;
        case 32: m_vUnknown90 = ReadEntryVector(*cursor.m_pEntry); break;
        case 33: m_vUnknownA0 = ReadEntryVector(*cursor.m_pEntry); break;
        case 34: m_vUnknownE0 = ReadEntryVector(*cursor.m_pEntry); break;
        case 35: m_vUnknownF0 = ReadEntryVector(*cursor.m_pEntry); break;
        case 36: m_vUnknown130 = ReadEntryVector(*cursor.m_pEntry); break;
        case 37: m_vUnknown140 = ReadEntryVector(*cursor.m_pEntry); break;
        case 38: m_vUnknown180 = ReadEntryVector(*cursor.m_pEntry); break;
        case 39: m_vUnknown190 = ReadEntryVector(*cursor.m_pEntry); break;
        case 40: m_vUnknown1C0 = ReadEntryVector(*cursor.m_pEntry); break;
        case 41: m_vUnknown1D0 = ReadEntryVector(*cursor.m_pEntry); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 824B2440 (no .pdata): if *pQuery equals the id at +0x8, stores the base object (this-0x18) into pQuery[1]
void cCarDamageProfile_MatchId_824B2440(char* pThis, int* pQuery)
{
    if (static_cast<unsigned int>(pQuery[0]) != *reinterpret_cast<unsigned int*>(pThis + 0x8))
        return;
    pQuery[1] = reinterpret_cast<int>(pThis - 0x18);
}

// retail 824F2198 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void* cCarDamageProfile_Slot0_824F2198(char* pThis, unsigned int nFlags)
{
    return cCarDamageProfile_DeletingDtor(pThis - 0x18, nFlags);
}
