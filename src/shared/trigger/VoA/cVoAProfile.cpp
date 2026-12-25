#include "fundamental/Memory.h"
// z:\rtw\depts\prog\libraries\shared\trigger\voa\cVoAProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cVoAProfile.h"
#include "fundamental/cString.h"

// retail 82582408 (no .pdata)
const char* cVoAProfile::RetName() const
{
    return "cVoAProfile";
}

// retail 82B3BAB8: static initialiser registering the class with the RWS class factory (object 830CC9D1).
RWS_REGISTERCLASS(cVoAProfile, 0x18);

// retail 82D9D210
unsigned int cVoAProfile::ms_aUnknown[270];

// PROVISIONAL names: six global words at 82DE4070..84 set by attribute types 0..5.
extern unsigned int g_aVoAGlobals[6];
void cVoAProfile_CreateProfile(unsigned int nIndex, unsigned int nType); // retail 82585D08 (defined below)
extern void sub_82586170(unsigned int idx, const Fun_Runtime::cString& str);
extern unsigned int sub_8258D7D0(const Fun_Runtime::cString& str);
extern Fun_Runtime::cString g_aVoANames_830CCAE0[0x111]; // retail 830CCAE0 (PROVISIONAL name)

// retail 8258D748 - PROVISIONAL name: index of a name in the VoA name table (0x110 when absent)
unsigned int sub_8258D748(const Fun_Runtime::cString& str)
{
    for (unsigned int i = 0; i < 0x111; ++i)
    {
        if (g_aVoANames_830CCAE0[i].compare(str) == 0)
            return i;
    }
    return 0x110;
}

static inline unsigned short SwapU16At(const void* p)
{
    unsigned short n = *(const unsigned short*)p;
    return (unsigned short)((n << 8) | (n >> 8));
}

#define VOA_REC(off, T) (*(T*)((char*)reinterpret_cast<void*>(cVoAProfile::ms_aUnknown[idx]) + (off)))

// retail 82585560: types 0..5 fill six globals; the rest are 26 attributes per record, the record pointer is
// ms_aUnknown[(type - 6) / 26] (82D9D210) and the field is picked by (type - 6) % 26.
void cVoAProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor; cursor.m_pEntry = &attr; cursor.m_pTag = "cVoAProfile"; cursor.Step(0);
    while (!cursor.IsFinished())
    {
        unsigned int type = cursor.m_pEntry->m_nType;
        const void* data = &cursor.m_pEntry->m_Data;
        if (type < 6)
        {
            g_aVoAGlobals[type] = SwapU16At(data);
        }
        else
        {
            unsigned int idx = (type - 6) / 0x1a;
            switch ((type - 6) % 0x1a)
            {
            case 0:
                cVoAProfile_CreateProfile(idx, SwapU32(data));
                VOA_REC(0x28, int) = (int)idx;
                break;
            case 1: { Fun_Runtime::cString s((const char*)data); sub_82586170(idx, s); break; }
            case 2: VOA_REC(0x30, unsigned int) = SwapU32(data); break;
            case 3: VOA_REC(0xc, unsigned short) = SwapU16At(data); break;
            case 4: VOA_REC(0x10, bool) = SwapU32(data) != 0; break;
            case 5: VOA_REC(0x38, bool) = SwapU32(data) != 0; break;
            case 6: VOA_REC(0x34, unsigned short) = SwapU16At(data); break;
            case 7: VOA_REC(0xe, unsigned short) = SwapU16At(data); break;
            case 8: { Fun_Runtime::cString s((const char*)data); VOA_REC(0x2c, unsigned int) = sub_8258D7D0(s); break; }
            case 9: { Fun_Runtime::cString s((const char*)data); VOA_REC(0x14, unsigned int) = sub_8258D748(s); break; }
            case 10: { Fun_Runtime::cString s((const char*)data); VOA_REC(0x18, unsigned int) = sub_8258D748(s); break; }
            case 11: { Fun_Runtime::cString s((const char*)data); VOA_REC(0x1c, unsigned int) = sub_8258D748(s); break; }
            case 12: { Fun_Runtime::cString s((const char*)data); VOA_REC(0x20, unsigned int) = sub_8258D748(s); break; }
            case 13: { Fun_Runtime::cString s((const char*)data); VOA_REC(0x24, unsigned int) = sub_8258D748(s); break; }
            case 14: VOA_REC(0x41, bool) = SwapU32(data) != 0; break;
            case 15: VOA_REC(0x42, bool) = SwapU32(data) != 0; break;
            case 16: VOA_REC(0x39, bool) = SwapU32(data) != 0; break;
            case 17: VOA_REC(0x3a, bool) = SwapU32(data) != 0; break;
            case 18: VOA_REC(0x3b, bool) = SwapU32(data) != 0; break;
            case 19: VOA_REC(0x3f, bool) = SwapU32(data) != 0; break;
            case 20: VOA_REC(0x3e, bool) = SwapU32(data) != 0; break;
            case 21: VOA_REC(0x40, bool) = SwapU32(data) != 0; break;
            case 22: VOA_REC(0x3c, bool) = SwapU32(data) != 0; break;
            case 23: VOA_REC(0x3d, bool) = SwapU32(data) != 0; break;
            case 24: VOA_REC(0x36, unsigned short) = SwapU16At(data); break;
            case 25: VOA_REC(0x44, unsigned short) = SwapU16At(data); break;
            }
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

extern char Vtbl_820D3410[]; // retail 820D3410
extern char Vtbl_82075144[]; // retail 82075144
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
void* g_apVoABuffers[0x10E]; // retail 82D9D210 (PROVISIONAL name): freed when the profile goes

// retail 825854E0: cVoAProfile scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cVoAProfile_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820D3410;
    for (unsigned int i = 0; i < 0x10E; ++i)
    {
        if (g_apVoABuffers[i])
        {
            operator delete(g_apVoABuffers[i]);
            g_apVoABuffers[i] = 0;
        }
    }
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern char Vtbl_82083EB0[];                                // retail 82083EB0 (profile base vtable)
extern void sub_8258EB80(void* pArray, int nCount, void* pInit);
extern char Vtbl_820D317C[];
extern char Vtbl_820D3184[];
extern char Vtbl_820D318C[];
extern void* g_pVoAProfiles_82D9D210[];                       // retail 82D9D210: one slot per profile index
static const char s_cVoAProfile_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\trigger\\VoA\\cVoAProfile.cpp";

// retail 82581CF8 - VoA profile base constructor (called by 82585D08); sets the default limits/flags.
void sub_82581CF8(void* pThis)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_82083EB0;
    *(int*)(p + 0x4) = 4;
    *(int*)(p + 0x8) = 0;
    *(short*)(p + 0xC) = 1;
    *(short*)(p + 0xE) = 1;
    *(p + 0x10) = 1;
    *(int*)(p + 0x14) = 0x110;
    *(int*)(p + 0x18) = 0x110;
    *(int*)(p + 0x1C) = 0x110;
    *(int*)(p + 0x20) = 0x110;
    *(int*)(p + 0x24) = 0x110;
    *(int*)(p + 0x28) = 0x10F;
    *(int*)(p + 0x2C) = 0x10F;
    *(int*)(p + 0x30) = 2;
    *(short*)(p + 0x34) = 0;
    *(short*)(p + 0x36) = 1;
    *(p + 0x39) = 1;
    *(p + 0x3A) = 1;
    *(p + 0x3C) = 0;
    *(p + 0x3D) = 0;
    *(p + 0x3E) = 0;
    *(p + 0x3F) = 0;
    *(p + 0x40) = 0;
    *(p + 0x41) = 0;
    *(p + 0x42) = 0;
    *(short*)(p + 0x44) = 0;
}

// retail 82585D08 (PROVISIONAL name): creates the profile object of the given type (0..2) for slot nIndex once.
void cVoAProfile_CreateProfile(unsigned int nIndex, unsigned int nType)
{
    if (g_pVoAProfiles_82D9D210[nIndex] != 0)
        return;
    if (nType == 0)
    {
        char* p = (char*)sub_82381650(0x4C, 0x22, s_cVoAProfile_File, 0x94);
        if (p)
        {
            sub_82581CF8(p);
            *(int*)(p + 4) = 0;
            *(void**)p = Vtbl_820D317C;
        }
        g_pVoAProfiles_82D9D210[nIndex] = p;
    }
    else if (nType == 1)
    {
        char* p = (char*)sub_82381650(0x5C, 0x22, s_cVoAProfile_File, 0x97);
        if (p)
        {
            int tmp[4];                   // ORIGINAL BUG: tmp[0] is passed uninitialised
            sub_82581CF8(p);
            *(void**)p = Vtbl_820D3184;
            *(short*)(p + 0x48) = 0;
            *(int*)(p + 0x50) = 0;
            *(int*)(p + 0x54) = 0;
            *(int*)(p + 0x58) = 0;
            tmp[1] = 0;
            tmp[2] = 0;
            tmp[3] = 0;
            *(int*)(p + 4) = 1;
            sub_8258EB80(p + 0x4C, 1, tmp);
        }
        g_pVoAProfiles_82D9D210[nIndex] = p;
    }
    else if (nType < 3)
    {
        char* p = (char*)sub_82381650(0x58, 0x22, s_cVoAProfile_File, 0x9A);
        if (p)
        {
            sub_82581CF8(p);
            *(void**)p = Vtbl_820D318C;
            *(int*)(p + 0x4C) = 0;
            *(int*)(p + 0x50) = 0;
            *(int*)(p + 0x54) = 0;
            *(int*)(p + 4) = 2;
        }
        g_pVoAProfiles_82D9D210[nIndex] = p;
    }
}

#include "hud/cHud.h"
extern char* ST_cInterface_Create();                                       // retail 8256F128 (ST_cInterface.cpp)
extern void* ST_cInterface_CreateEntryEx(char* pThis, void* pArg, void* pArg2); // retail 8256F2B0 (ST_cInterface.cpp)
extern cHud* g_pHud_82DE40A8;                                              // retail 82DE40A8 (PROVISIONAL name)

// retail 82584148 - PROVISIONAL name: starts the subtitle for the current VoA line (VoA\VoA_%03d) and posts HUD message 0x10D
void cVoA_StartSubtitle_82584148(char* pThis)
{
    *(int*)(pThis + 0x54D0) = 2;
    Fun_Runtime::Fun_snprintf(pThis + 0x54D7, 0x14, "VoA\\VoA_%03d", (int)*(short*)(pThis + 0x54CC));
    {
        Fun_Runtime::cString strName(pThis + 0x54D7);
        *(void**)(pThis + 0x54EC) = ST_cInterface_CreateEntryEx(ST_cInterface_Create(), &strName, (void*)1);
    }
    sHudMessage msg;
    msg.nID = 0x10D;
    msg.nParam = 0;
    g_pHud_82DE40A8->PostMessage(msg);
}
