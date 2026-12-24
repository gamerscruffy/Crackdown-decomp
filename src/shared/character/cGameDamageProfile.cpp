// z:\rtw\depts\prog\libraries\shared\character\cGameDamageProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "cGameDamageProfile.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"
#include "rwlegacy/src/plcore/bastream.h"

bool g_bRegisterGameDamageProfiles;
cGameDamageProfileList* g_pGameDamageProfileList;

// retail 82298DE8 (no .pdata)
const char* cGameDamageProfile::RetName() const
{
    return "cGameDamageProfile";
}

// retail 82B151E8: static initialiser registering the class with the RWS class factory (object 82E52AB0).
RWS_REGISTERCLASS(cGameDamageProfile, 0x88);

__forceinline cGameDamageProfile::cGameDamageProfile()
    : m_bUnknown80(false), m_nUnknown84(0)
{
    const float fDefault = 0.0f; // retail 820722DC
    m_fUnknown70 = fDefault;
    m_fUnknown74 = fDefault;
    m_fUnknown78 = fDefault;
    m_fUnknown7C = fDefault;
}

RWS::CAttributeHandler* cGameDamageProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 82298D38
{
    return new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\character\\cGameDamageProfile.h", 0x1b) cGameDamageProfile;
}

void cGameDamageProfile::HandleAttributes(const RWS::CAttributePacket& attr) // retail 823160C0
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cGameDamageProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            {
                int nValue = cursor.m_pEntry->m_Data[0];
                RwMemNative32(&nValue, 4);
                m_nUnknown84 = nValue;
            }
            break;
        case 1:
            {
                int nValue = cursor.m_pEntry->m_Data[0];
                RwMemNative32(&nValue, 4);
                m_bUnknown80 = nValue != 0;
            }
            break;
        case 2:
            {
                float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
                RwMemNative32(&fValue, 4);
                m_fUnknown70 = fValue * 0.01f; // retail 82070478
            }
            break;
        case 3:
            {
                float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
                RwMemNative32(&fValue, 4);
                m_fUnknown74 = fValue * 0.01f;
            }
            break;
        case 4:
            {
                float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
                RwMemNative32(&fValue, 4);
                m_fUnknown78 = fValue * 0.01f;
            }
            break;
        case 5:
            {
                float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
                RwMemNative32(&fValue, 4);
                m_fUnknown7C = fValue * 0.01f;
            }
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    if (g_bRegisterGameDamageProfiles)
    {
        g_pGameDamageProfileList->m_apProfiles[g_pGameDamageProfileList->m_nNumProfiles] = this;
        ++g_pGameDamageProfileList->m_nNumProfiles;
    }
}
