// z:\rtw\depts\prog\libraries\shared\gamemanager\cPlayerStart.cpp
#include "rws/classfactory.h"
#include "cPlayerStart.h"
#include "cGameManager.h"
#include "fundamental/Memory.h"

Fun_Runtime::cClass* cPlayerStart::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 25) Fun_Runtime::cClass(1593, "cPlayerStart", 0x90);
    return s_pClass;
}

// retail 82B1FFE0: static initialiser caching the class descriptor in 830710B8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cPlayerStart = cPlayerStart::StaticCreateClass();

// retail 82B20070: static initialiser registering the class with the RWS class factory (object 830710B6).
RWS_REGISTERCLASS(cPlayerStart, 0x90);

class cGameBase
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 82394B70
};

// retail 82B20008: cPlayerStart inherits cGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cPlayerStart_cGameBase(*cPlayerStart::StaticCreateClass(), *cGameBase::StaticCreateClass());

// retail 823874C8 (no .pdata)
const Fun_Runtime::cClass& cPlayerStart::RetClass() const
{
    return *g_pClass_cPlayerStart;
}

// retail 823874D8 (no .pdata)
bool cPlayerStart::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cPlayerStart->IsA(testClass);
}

// retail 823875B0 (no .pdata)
const char* cPlayerStart::RetName() const
{
    return "cPlayerStart";
}

cPlayerStart::cPlayerStart(const RWS::CAttributePacket& attr)
{
    m_fUnknown24 = 0.0f;
    m_nStartType = 0;
    m_bUnknown8E = false;
    m_nUnknown28 = 0;
    m_bUnknown8C = false;
    m_nTeam = 0;
    LinkMsg(iMsgBeginPlay, 0x8000);
}

// Local mirror of the matrix returned by sub_8213BB60.
struct sStartMtx
{
    Fun_Runtime::Vec3 r[4];
};
extern sStartMtx sub_8213BB60(const RWS::CAttributePacket& entry); // retail 8213BB60 (the entry's payload as a matrix)

// retail 8238C728 (vtable 8209FE04, slot 1)
void cPlayerStart::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 1:
            *(sStartMtx*)&m_Transform = sub_8213BB60(*cursor.m_pEntry);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cPlayerStart";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: *(unsigned char*)&m_bUnknown8C = (unsigned char)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 1: m_sString = Fun_Runtime::cString((const char*)&cursor.m_pEntry->m_Data); break;
        case 2: *(unsigned char*)&m_bUnknown8E = (unsigned char)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 3: m_nStartType = (char)SwapU32(&cursor.m_pEntry->m_Data); break;
        case 4: m_nTeam = (char)SwapU32(&cursor.m_pEntry->m_Data); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

void cPlayerStart::HandleEvents(RWS::CMsg& msg)
{
    if (msg.Id == iMsgBeginPlay.pEventId && cGameManager::ms_pInstance)
    {
        if (cGameManager::ms_pInstance->Virtual_170() != -1)
        {
            if (cGameManager::ms_pInstance->Virtual_170() == m_nTeam && m_nStartType == 2)
            {
                cGameManager::ms_pInstance->AddPlayerStart(this);
            }
        }
        else if ((m_nStartType == 1 && g_bNewStartPoints) || (!g_bNewStartPoints && m_nStartType == 0))
        {
            cGameManager::ms_pInstance->AddPlayerStart(this);
        }
    }
}

extern void sub_827101E0(void* pHandler, void* pMsg); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (string _Tidy)
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
extern int g_nUnknown8307100C; // retail 8307100C
extern char Vtbl_8209FE04[]; // retail 8209FE04
extern char Vtbl_8209FE40[]; // retail 8209FE40
extern char Vtbl_82080E3C[]; // retail 82080E3C (RWS::CEventHandler)
extern char Vtbl_82075144[]; // retail 82075144 (RWS::CAttributeHandler)

// retail 8238C598: scalar deleting destructor.
void* cPlayerStart_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_8209FE04;
    *(void**)(p + 0x18) = Vtbl_8209FE40;
    sub_827101E0(p + 0x18, &g_nUnknown8307100C);
    sub_8213BFF8(p + 0x70, 1, 0);
    *(void**)(p + 0x18) = Vtbl_82080E3C;
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

extern void sub_8238C598(void* pThis, unsigned nFlags); // retail 8238C598 (cPlayerStart scalar deleting destructor)

// retail 82390B30 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cPlayerStart_Slot0_82390B30(char* pThis, unsigned nFlags)
{
    sub_8238C598(pThis - 0x18, nFlags);
}
