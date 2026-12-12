// z:\rtw\depts\prog\libraries\shared\gamemanager\jammergame\cJammerZone.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cJammerZone.h"
#include "rws/attributes.h"

// retail 82B205D0: static initialiser registering the class with the RWS class factory (object 830710EF).
RWS_REGISTERCLASS(cJammerZone, 0xC0);

extern void sub_8238E390(void* pThis, const RWS::CAttributePacket& attr); // retail 8238E390 (zone base attribute handler, shared with cRollItGoalZone)
extern char* sub_82AB6918(char* pDst, const void* pSrc, unsigned int nCount); // retail 82AB6918 (strncpy)

// retail 8238E230
void cJammerZone::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cJammerZone";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            *(unsigned int*)(p + 0x90) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        case 1:
            sub_82AB6918(p + 0x70, &cursor.m_pEntry->m_Data, 0x1F);
            *(char*)(p + 0x8F) = 0;
            break;
        case 2:
            *(unsigned int*)(p + 0x94) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        case 3:
            *(unsigned int*)(p + 0x98) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_8238E390(this, attr);
}
