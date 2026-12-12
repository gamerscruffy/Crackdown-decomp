// Z:\RTW\Depts\Prog\Libraries\Shared\VFX/cVFXPriorityTable.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cVFXPriorityTable.h"

// retail 82B41058: static initialiser registering the class with the RWS class factory (object 831982FC).
RWS_REGISTERCLASS(cVFXPriorityTable, 0x18);

// PROVISIONAL name: the 51 priority floats at 83198300, stride 8 (one per attribute type 0..0x32).
struct VFXPrioritySlot { float m_fValue; float m_fPad; };
extern VFXPrioritySlot g_aVFXPriority[51];

// retail 825DA358: copies each of the 51 byte-swapped float attributes into its global slot.
void cVFXPriorityTable::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor; cursor.m_pEntry = &attr; cursor.m_pTag = "cVFXPriorityTable"; cursor.Step(0);
    while (!cursor.IsFinished())
    {
        unsigned int type = cursor.m_pEntry->m_nType;
        if (type <= 0x32)
            g_aVFXPriority[type].m_fValue = SwapFloat(&cursor.m_pEntry->m_Data);
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
