#include "fundamental/Memory.h"
// z:\rtw\depts\prog\libraries\shared\trigger\voa\cVoAProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cVoAProfile.h"
#include "fundamental/cString.h"

// retail 82B3BAB8: static initialiser registering the class with the RWS class factory (object 830CC9D1).
RWS_REGISTERCLASS(cVoAProfile, 0x18);

// retail 82D9D210
unsigned int cVoAProfile::ms_aUnknown[270];

// PROVISIONAL names: six global words at 82DE4070..84 set by attribute types 0..5.
extern unsigned int g_aVoAGlobals[6];
extern void sub_82585D08(unsigned int idx, unsigned int value);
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
                sub_82585D08(idx, SwapU32(data));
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
