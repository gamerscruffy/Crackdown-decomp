// z:\rtw\depts\prog\libraries\shared\gamemanager\rollit\cRollItGoalZone.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cRollItGoalZone.h"
#include "rws/attributes.h"

// retail 82B20758: static initialiser registering the class with the RWS class factory (object 830710F7).
RWS_REGISTERCLASS(cRollItGoalZone, 0xB0);

extern void sub_8238E390(void* pThis, const RWS::CAttributePacket& attr); // retail 8238E390 (zone base attribute handler, shared with cJammerZone)
extern char* sub_82AB6918(char* pDst, const void* pSrc, unsigned int nCount); // retail 82AB6918 (strncpy)

// retail 8238F100
void cRollItGoalZone::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cRollItGoalZone";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            *(unsigned int*)(p + 0x70) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        case 1:
            sub_82AB6918(p + 0x76, &cursor.m_pEntry->m_Data, 0x1F);
            *(char*)(p + 0x95) = 0;
            break;
        case 2:
            *(unsigned int*)(p + 0x98) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        case 3:
            *(unsigned int*)(p + 0x9C) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_8238E390(this, attr);
}
