// Deleting destructors of Live objects that embed a cUpdate (vtable 820AC9CC) at a fixed offset (PROVISIONAL names; owners unidentified).
#include <xtl.h>
#include <string>
#include "live/utility/XL_U_cUpdate.h"
#include "live/XL_cPlayer.h"

extern char Vtbl_820AC9CC[];
extern char Vtbl_820E5958[];
extern void ContainerClear_8244A6D8(void* pContainer);
extern char Vtbl_820ACFFC[];
extern char Vtbl_820AD000[];
extern char Vtbl_820ACE24[];
extern void sub_8245B9B8(void* pRefPtr); // releases the reference held at +4
extern void sub_8241EFD8(char* pThis);
extern void XL_cSession_StateDtor_8241F970(char* pThis);
extern void XL_cSessionSearch_Dtor_82420AC0(char* pThis);
extern void XL_cSessionSearch_SpecificDtor_82421450(char* pThis);
extern char Vtbl_820ACBC8[];
extern char Vtbl_820ACBCC[];
extern char Vtbl_820AC960[];
extern char Vtbl_820AC964[];

// retail 82434900: destructor of a class with a virtual base (vbtable pointer at +4), owning an event at +8
void LiveUpdateOwnerDtor_82434900(char* pThis)
{
    *(char**)pThis = Vtbl_820ACBC8;
    *(char**)(pThis + (*(int**)(pThis + 4))[1] + 4) = Vtbl_820ACBCC;
    int offset = (*(int**)(pThis + 4))[1];
    *(int*)(pThis + offset) = offset - 0x10;
    CloseHandle(*(HANDLE*)(pThis + 8));
    *(char**)pThis = Vtbl_820E5958;
}

// retail 82437FE0: as above; slot at +0x48 connected to the local player's sign-in signal, event at +0x60,
// signal at +0x64
void LiveUpdateOwnerDtor_82437FE0(char* pThis)
{
    *(char**)pThis = Vtbl_820AC960;
    *(char**)(pThis + (*(int**)(pThis + 4))[1] + 4) = Vtbl_820AC964;
    int offset = (*(int**)(pThis + 4))[1];
    *(int*)(pThis + offset) = offset - 0x90;
    Live::cSlot* pSlot = (Live::cSlot*)(pThis + 0x48);
    Live::cLocalPlayer::Instance().m_SignInChanged.Disconnect(pSlot);
    if (*(HANDLE*)(pThis + 0x60))
    {
        CloseHandle(*(HANDLE*)(pThis + 0x60));
    }
    ((Live::cSignal*)(pThis + 0x64))->Live::cSignal::~cSignal();
    pSlot->Live::cSlot::~cSlot();
    *(char**)pThis = Vtbl_820E5958;
}

// retail 8241F760
char* LiveUpdateDeletingDtor_8241F760(char* pThis, unsigned flags)
{
    sub_8241EFD8(pThis);
    char* pUpdate = pThis + 0xc4;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8241F900
char* LiveUpdateDeletingDtor_8241F900(char* pThis, unsigned flags)
{
    XL_cSession_StateDtor_8241F970(pThis);
    char* pUpdate = pThis + 0x6c;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82420A50
char* LiveUpdateDeletingDtor_82420A50(char* pThis, unsigned flags)
{
    XL_cSessionSearch_Dtor_82420AC0(pThis);
    char* pUpdate = pThis + 0x6c;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82421340
char* LiveUpdateDeletingDtor_82421340(char* pThis, unsigned flags)
{
    XL_cSessionSearch_SpecificDtor_82421450(pThis);
    char* pUpdate = pThis + 0x6c;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82434890
char* LiveUpdateDeletingDtor_82434890(char* pThis, unsigned flags)
{
    LiveUpdateOwnerDtor_82434900(pThis);
    char* pUpdate = pThis + 0x14;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82437F70
char* LiveUpdateDeletingDtor_82437F70(char* pThis, unsigned flags)
{
    LiveUpdateOwnerDtor_82437FE0(pThis);
    char* pUpdate = pThis + 0x94;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8241E820: ref-counted base at +0, cUpdate at +4, container at +8
char* LiveUpdateDeletingDtor_8241E820(char* pThis, unsigned flags)
{
    ContainerClear_8244A6D8(pThis + 8);
    char* pUpdate = pThis ? pThis + 4 : 0;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82420658: ref-counted base at +0, cUpdate at +8, ref pointer at +0x4C
char* LiveUpdateDeletingDtor_82420658(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820ACFFC;
    char* pUpdate = pThis + 8;
    *(char**)pUpdate = Vtbl_820AD000;
    *(char**)(pThis + 0x4c) = Vtbl_820ACE24;
    sub_8245B9B8(pThis + 0x4c);
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82434AF8: deleting destructor entered through the secondary base at +0x10
char* SecondaryBaseDeletingDtor_82434AF8(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if ((flags & 1) && pThis - 0x10)
    {
        Fun_Runtime::cMemoryBlock block(pThis - 0x10, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis - 0x10;
}

// retail 82436F20: as above with the secondary base at +0xA8
char* SecondaryBaseDeletingDtor_82436F20(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if ((flags & 1) && pThis - 0xa8)
    {
        Fun_Runtime::cMemoryBlock block(pThis - 0xa8, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis - 0xa8;
}

extern void sub_8243EE28(void* pUpdate);
extern char Vtbl_820AC9E0[];

// retail 8243EDB8: deleting destructor entered through the cUpdate base at +0x40
char* LiveUpdateAdjustorDtor_8243EDB8(char* pUpdate, unsigned flags)
{
    char* pThis = pUpdate - 0x40;
    sub_8243EE28(pThis + 0x40);
    *(char**)(pThis + 0x40) = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)(pThis + 0x40));
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8243ACD0: PROVISIONAL name; deleting destructor of the class with vtable 820AC9E0
char* DeletingDtor_8243ACD0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820AC9E0;
    if (pThis[4])
    {
        pThis[4] = 0;
    }
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

extern char Vtbl_820A1B44[];
extern void ContainerClear_82415D00(void* pContainer);
extern void ContainerClear_8244A670(void* pContainer);
extern int Linear_82418200(int p0);

// PROVISIONAL name: destructor body called by DeletingDtor_82427690 (six {vtable, two containers} members)
void LiveUpdateDtor_824276F8(char* pThis)
{
    ContainerClear_82415D00(pThis + 0x184);
    ContainerClear_82415D00(pThis + 0x178);
    ContainerClear_8244A670(pThis + 0x15C);
    ContainerClear_8244A670(pThis + 0x150);
    *(char**)(pThis + 0x13C) = Vtbl_820E5958;
    ContainerClear_8244A670(pThis + 0x130);
    ContainerClear_8244A670(pThis + 0x124);
    *(char**)(pThis + 0x110) = Vtbl_820E5958;
    ContainerClear_8244A670(pThis + 0x104);
    ContainerClear_8244A670(pThis + 0xF8);
    *(char**)(pThis + 0xE4) = Vtbl_820E5958;
    ContainerClear_8244A670(pThis + 0xD8);
    ContainerClear_8244A670(pThis + 0xCC);
    *(char**)(pThis + 0xB8) = Vtbl_820E5958;
    ContainerClear_8244A670(pThis + 0xAC);
    ContainerClear_8244A670(pThis + 0xA0);
    *(char**)(pThis + 0x8C) = Vtbl_820E5958;
    ContainerClear_8244A670(pThis + 0x80);
    ContainerClear_8244A670(pThis + 0x74);
    *(char**)(pThis + 0x60) = Vtbl_820E5958;
    *(char**)(pThis ? pThis + 0x40 : 0) = Vtbl_820A1B44;
    *(char**)(pThis ? pThis + 0x3C : 0) = Vtbl_820E5958;
    Linear_82418200((int)pThis);
}

extern void ContainerClear_82449238(void* pContainer);

// retail 82434420: deleting destructor of a class with an update slot at +4 and a container at +8
char* LiveUpdateDeletingDtor_82434420(char* pThis, unsigned flags)
{
    ContainerClear_82449238(pThis + 8);
    char* pUpdate = pThis ? pThis + 4 : 0;
    *(char**)pUpdate = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pUpdate);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 824356F0: deleting destructor entered through the base at +0x20; owns a std::wstring at +4
char* LiveUpdateAdjustorDtor_824356F0(char* pBase, unsigned flags)
{
    char* pThis = pBase - 0x20;
    ((std::wstring*)(pThis + 4))->~basic_string();
    *(char**)(pThis + 0x20) = Vtbl_820E5958;
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

extern bool g_bUnknown82DE2941;
extern int g_nUnknown82DE3F90;
extern unsigned char g_bUnknown82DE2445;
extern unsigned char sub_8225DEF0();

static __forceinline bool IsState82DE3F90(int a, int b)
{
    return g_nUnknown82DE3F90 == a || g_nUnknown82DE3F90 == b;
}

// PROVISIONAL name: drains the system UI notifications (XN_SYS_UI) into the flag at -8; entered through a
// secondary base
void LiveUpdate_PollSystemUI_82434970(char* pBase)
{
    if (!g_bUnknown82DE2941 && !IsState82DE3F90(1, 3) && !IsState82DE3F90(2, 4))
    {
        bool* pShowing = (bool*)(pBase - 8);
        if (*pShowing)
            g_bUnknown82DE2445 = sub_8225DEF0();
        DWORD id;
        ULONG_PTR param;
        while (XNotifyGetNext(*(HANDLE*)(pBase - 0xC), XN_SYS_UI, &id, &param))
        {
            if ((int)param != 0)
            {
                if (!*pShowing)
                    *pShowing = true;
            }
            else if (*pShowing)
            {
                *pShowing = false;
            }
        }
    }
}

extern void ContainerClear_824511D0(void* pContainer);
extern void ContainerClear_82447028(void* pContainer);
extern void VectorTidy_8267E1E0(void* pVector);
extern int LinearHelper_821FF1D0(int pVector);
extern void Dtor_824450F0(void* pThis);
extern char Vtbl_820E6A88[];

// retail 82438B70
void LiveUpdateDtor_82438B70(char* pThis)
{
    ContainerClear_824511D0(pThis + 0x28);
    ContainerClear_824511D0(pThis + 0x1C);
    VectorTidy_8267E1E0(pThis + 8);
    *(char**)(pThis ? pThis + 4 : 0) = Vtbl_820E5958;
    *(char**)pThis = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pThis);
}

// retail 8243AAB8
char* LiveUpdateDeletingDtor_8243AAB8(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pThis);
    ContainerClear_82447028(pThis + 4);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8243FFB0
char* LiveUpdateDeletingDtor_8243FFB0(char* pThis, unsigned flags)
{
    LinearHelper_821FF1D0((int)(pThis + 0x8C));
    LinearHelper_821FF1D0((int)(pThis + 0x7C));
    *(char**)(pThis + 0x78) = Vtbl_820E6A88;
    Dtor_824450F0(pThis);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

extern char Vtbl_820ACBF0[];
extern void cPlayer_ClearList(void* pList);   // vector clear (folded name)
extern void sub_82450988(void* pDeque);       // std::deque _Tidy

static __forceinline void FreeBlock(void* pBlock)
{
    Fun_Runtime::cMemoryBlock block(pBlock, (Fun_Runtime::eMemCtorType)0);
    block.Deallocate();
}

// PROVISIONAL name: releases every queued buffer in the pointer vector at +0x44
void LiveReadQueue_Clear_82440CA0(char* pThis)
{
    char* pVector = pThis + 0x44;
    char* pFirst = *(char**)(pVector + 4);
    int count = pFirst ? (int)(*(char**)(pVector + 8) - pFirst) >> 2 : 0;
    for (int i = 0; i < count; ++i)
    {
        void** pItems = *(void***)(pThis + 0x48);
        if (pItems[i])
            FreeBlock(pItems[i]);
        (*(void***)(pThis + 0x48))[i] = 0;
    }
    cPlayer_ClearList(pVector);
}

// PROVISIONAL name: destructor body called by 82440040
void LiveReadQueue_Dtor_824400A8(char* pThis)
{
    *(char**)pThis = Vtbl_820ACBF0;
    if (*(void**)(pThis + 0x1C))
    {
        FreeBlock(*(void**)(pThis + 0x1C));
        *(void**)(pThis + 0x1C) = 0;
    }
    LiveReadQueue_Clear_82440CA0(pThis);
    if (*(void**)(pThis + 0x48))
        FreeBlock(*(void**)(pThis + 0x48));
    *(void**)(pThis + 0x48) = 0;
    *(void**)(pThis + 0x4C) = 0;
    *(void**)(pThis + 0x50) = 0;
    sub_82450988(pThis + 4);
    *(char**)pThis = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pThis);
}

struct sStringListNode
{
    sStringListNode* m_pNext;
    sStringListNode* m_pPrev;
    char m_Unknown08[8];
    std::wstring m_Text; // +0x10
};
struct sStringList
{
    int m_Unknown00;
    sStringListNode* m_pHead;
    int m_nSize;
};

// PROVISIONAL name: std::list::pop_back of a list whose values hold a std::wstring
void LiveStringList_PopBack_82446DE8(sStringList* pList)
{
    sStringListNode* pNode = pList->m_pHead->m_pPrev;
    if (pNode != pList->m_pHead)
    {
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        pNode->m_Text.~basic_string();
        FreeBlock(pNode);
        --pList->m_nSize;
    }
}

extern void Dtor_82439D68(void* pThis);

// PROVISIONAL name: std::list::pop_back of a list whose values are destroyed by 82439D68
void LiveList_PopBack_82446E78(sStringList* pList)
{
    sStringListNode* pNode = pList->m_pHead->m_pPrev;
    if (pNode != pList->m_pHead)
    {
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        Dtor_82439D68(pNode->m_Unknown08);
        FreeBlock(pNode);
        --pList->m_nSize;
    }
}

extern void Dtor_824592B0(void* pThis);

struct sLiveTreeNode
{
    sLiveTreeNode* m_pLeft;
    sLiveTreeNode* m_pParent;
    sLiveTreeNode* m_pRight;
    char m_Value[9];  // +0xC
    bool m_bIsNil;    // +0x15
};

// PROVISIONAL name: std::map subtree erase for values destroyed by 824592B0
void LiveTree_Erase_82457880(void* pTree, sLiveTreeNode* pRoot)
{
    for (sLiveTreeNode* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)
    {
        LiveTree_Erase_82457880(pTree, pNode->m_pRight);
        pNode = pNode->m_pLeft;
        Dtor_824592B0(pRoot->m_Value);
        if (pRoot)
            FreeBlock(pRoot);
    }
}
