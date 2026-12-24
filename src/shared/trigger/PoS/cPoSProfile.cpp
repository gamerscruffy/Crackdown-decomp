// z:\rtw\depts\prog\libraries\shared\trigger\pos\cPoSProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cPoSProfile.h"
#include "rwlegacy/src/plcore/bastream.h"

// retail 825864A0 (no .pdata)
const char* cPoSProfile::RetName() const
{
    return "cPoSProfile";
}

// retail 82B3BBD8: static initialiser registering the class with the RWS class factory (object 830CC9D2).
RWS_REGISTERCLASS(cPoSProfile, 0x18);

// PROVISIONAL names: the three values the profile sets.
unsigned short g_nPoSValue_82DE4088; // retail 82DE4088
unsigned short g_nPoSValue_82DE408C; // retail 82DE408C
unsigned short g_nPoSValue_82DE4090; // retail 82DE4090

// retail 825878C8
void cPoSProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cPoSProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const RWS::CAttributePacket* pEntry = cursor.m_pEntry;
        switch (pEntry->m_nType)
        {
        case 0:
        {
            unsigned short nValue = *reinterpret_cast<const unsigned short*>(pEntry->m_Data);
            RwMemNative16(&nValue, 2);
            g_nPoSValue_82DE4088 = nValue;
            break;
        }
        case 1:
        {
            unsigned short nValue = *reinterpret_cast<const unsigned short*>(pEntry->m_Data);
            RwMemNative16(&nValue, 2);
            g_nPoSValue_82DE408C = nValue;
            break;
        }
        case 2:
        {
            unsigned short nValue = *reinterpret_cast<const unsigned short*>(pEntry->m_Data);
            RwMemNative16(&nValue, 2);
            g_nPoSValue_82DE4090 = nValue;
            break;
        }
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) +
                                                                         pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
