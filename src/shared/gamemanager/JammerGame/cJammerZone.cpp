#include "fundamental/Memory.h"
// z:\rtw\depts\prog\libraries\shared\gamemanager\jammergame\cJammerZone.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cJammerZone.h"
#include "rws/attributes.h"
#include "fundamental/Matrix.h"

// retail 8238D838 (no .pdata)
const char* cJammerZone::RetName() const
{
    return "cJammerZone";
}

// retail 82B205D0: static initialiser registering the class with the RWS class factory (object 830710EF).
RWS_REGISTERCLASS(cJammerZone, 0xC0);

struct sZoneMtx
{
    __vector4 v[4];
};
extern sZoneMtx sub_8213BB60(const RWS::CAttributePacket& entry); // retail 8213BB60 (the entry's payload as a matrix)

// retail 8238E390: zone base attribute handler, shared with cRollItGoalZone.
void sub_8238E390(void* pThis, const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        if (cursor.m_pEntry->m_nType == 1)
            *(sZoneMtx*)((char*)pThis + 0x30) = sub_8213BB60(*cursor.m_pEntry);
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
extern char* sub_82AB6918(char* pDst, const void* pSrc, unsigned int nCount); // retail 82AB6918 (strncpy)

extern char Vtbl_82080E3C[]; // retail 82080E3C (CEventHandler)
extern char Vtbl_820A0A08[]; // retail 820A0A08
extern char Vtbl_820A0A3C[]; // retail 820A0A3C
extern int g_831A4680; // retail 831A4680 (message id)
extern float g_f82C3E4D4; // retail 82C3E4D4
extern int g_831A4BD8; // retail 831A4BD8 (ERROR_NOT_A_VALID_MESSAGE_ID)
extern void sub_827102D0(void* pHandler, void* pId, unsigned short priority); // retail 827102D0 (CEventHandler::LinkMsgToEventHandler)

// retail 8238E078
cJammerZone::cJammerZone(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    int* h = (int*)(p + 0x18);
    *(int*)(p + 0x4) = 0;
    *(int*)(p + 0x8) = 0;
    *(int*)(p + 0xc) = 0;
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0;
    *(char**)h = Vtbl_82080E3C;
    h[1] = 1;
    *(char**)p = Vtbl_820A0A08;
    *(char**)h = Vtbl_820A0A3C;
    ((Fun_Runtime::Mtx*)(p + 0x30))->Set(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    *(bool*)(p + 0x70) = false;
    *(int*)(p + 0x9c) = 0;
    *(bool*)(p + 0xb0) = false;
    *(int*)(p + 0xb4) = 0;
    *(int*)(p + 0xa0) = 0;
    *(int*)(p + 0xa4) = 0;
    *(float*)(p + 0xa8) = g_f82C3E4D4;
    *(float*)(p + 0xac) = g_f82C3E4D4;
    if (g_831A4680 != g_831A4BD8)
        sub_827102D0(h, &g_831A4680, 0x8000);
}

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

extern char Vtbl_82075144[]; // retail 82075144
extern void sub_827101E0(void* pHandler, void* pMsg); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
extern int g_nUnknown831A4680; // retail 831A4680: the message id the handler at +0x18 listens for

// retail 8238E188: cJammerZone scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cJammerZone_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820A0A08;
    *(void**)(p + 0x18) = Vtbl_820A0A3C;
    sub_827101E0(p + 0x18, &g_nUnknown831A4680);
    *(void**)(p + 0x18) = Vtbl_82080E3C;
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

extern char* g_p82DE27E4; // retail 82DE27E4 (game manager; +0x304 is the game mode)
extern void sub_8238E4A8(void* pSub); // retail 8238E4A8 (tail-called with the +0x18 sub-object adjusted to the zone)
// retail 8238E470 (PROVISIONAL name): slot 5 of the +0x18 handler vtable 820A0A3C - when the game mode is 6 and the
// message id matches, forwards to the zone's handler 8238E4A8 with the sub-object adjusted by -0x18.
void cJammerZone_Slot5_8238E470(char* pSub, int* pMsgId)
{
    if (*(int*)(g_p82DE27E4 + 0x304) != 6)
        return;
    if ((unsigned)*pMsgId != (unsigned)g_831A4680)
        return;
    sub_8238E4A8(pSub - 0x18);
}

extern void sub_8238E188(void* pThis, unsigned nFlags); // retail 8238E188 (cJammerZone scalar deleting destructor)

// retail 82390B10 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cJammerZone_Slot0_82390B10(char* pThis, unsigned nFlags)
{
    sub_8238E188(pThis - 0x18, nFlags);
}
