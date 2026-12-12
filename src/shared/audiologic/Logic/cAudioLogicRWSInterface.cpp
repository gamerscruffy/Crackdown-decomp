// z:\rtw\depts\prog\libraries\shared\audiologic\logic\cAudioLogicRWSInterface.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cAudioLogicRWSInterface.h"

// retail 82B116F0: static initialiser registering the class with the RWS class factory (object 82E4E31C).
RWS_REGISTERCLASS(cAudioLogicRWSScriptObjectInterface, 0x18);

extern void sub_8224DE40(const void* pData, void* pA, void* pB, void* pC); // retail 8224DE40 (AudioInterface.cpp)
extern float g_aafScriptVectors[10][3]; // retail 82E4E320 PROVISIONAL name
extern unsigned int g_anScriptValues[10]; // retail 82D7A630 PROVISIONAL name

// retail 82274FA8. Even types fill a vector slot, odd types the matching value slot.
void cAudioLogicRWSScriptObjectInterface::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cAudioLogicRWSScriptObjectInterface";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        unsigned int nType = cursor.m_pEntry->m_nType;
        if (nType < 0x14)
        {
            if ((nType & 1) == 0)
                sub_8224DE40(&cursor.m_pEntry->m_Data, &g_aafScriptVectors[nType >> 1][0], &g_aafScriptVectors[nType >> 1][1], &g_aafScriptVectors[nType >> 1][2]);
            else
                g_anScriptValues[nType >> 1] = SwapU32(&cursor.m_pEntry->m_Data);
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
