// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cMessage.cpp (PROVISIONAL class, retail address names).
#include "fundamental/FunctorFactories.h"
#include "fundamental/cString.h"
#include "fundamental/Memory.h"
#include <string.h>

void HUDMessageShow_823DD870(const char* pText); // retail 823DD870 (script method "Show" target)
extern void* HUD_SingletonInstance_823DD660();
extern void sub_823DD778(void* pMessage, const Fun_Runtime::cString& sText);
extern void ListInsert_82563908(char* pList, int nPos, sFunctor3_82405B20** ppVal); // retail 82563908 (list node insert), declared only

extern void sub_8213BFF8(void* pStr, int, int); // retail 8213BFF8 (std::wstring::_Tidy)
extern void HUDObserver_Add_824074C8(char* pThis, unsigned pOwner, void (*pFunc)()); // HUD_cObserver.cpp
extern void sub_8213BF98(void* pStr, const wchar_t* pSrc);   // retail 8213BF98 (std::wstring ctor from a wide literal)
extern void* sub_823D8168(void* pConfig, const void* pFile); // retail 823D8168 (HUD_cConfig::GetFile)
extern void* HUD_SingletonInstance_823CF528();
extern void sub_823DDB70();                                  // retail 823DDB70 (observer callback)
extern char Vtbl_820A7FC8[];                                 // retail 820A7FC8 (message vtable, slot 3 = load-config hook)

// retail 823DD9A8 - PROVISIONAL name: message constructor. Zeroes the +4..+0x34 members (+0xC byte = 1, +0x10 = 1.0f), sets
// the 820A7FC8 vtable, calls virtual 0xC(config file for an empty name, empty string), then registers the 823DDB70 callback
// on the message singleton's observer list (+0x1C; inlined HUDObserver_Add_824074C8).
void* sub_823DD9A8(char* pThis)
{
    typedef void (*tLoad)(void*, void*, void*);
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(unsigned char*)(pThis + 0xC) = 1;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(unsigned int*)(pThis + 0x10) = 0x3F800000;
    *(int*)(pThis + 0x14) = 0;
    *(char**)pThis = Vtbl_820A7FC8;
    *(int*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    char sA[0x20];
    char sB[0x20];
    sub_8213BF98(sA, L"");
    sub_8213BF98(sB, L"");
    void* pFile = sub_823D8168(HUD_SingletonInstance_823CF528(), sB);
    (*(tLoad**)pThis)[0xC / 4](pThis, pFile, sA);
    sub_8213BFF8(sB, 1, 0);
    sub_8213BFF8(sA, 1, 0);
    char* pSingleton = (char*)HUD_SingletonInstance_823DD660();
    HUDObserver_Add_824074C8(pSingleton + 0x1C, (unsigned)pThis, sub_823DDB70);
    return pThis;
}

// retail 823DD588: exposes the "Show" method on the element's script method list (std::list at +0x18).
void HUDMessage_ExposeShow(char* pThis)
{
    sFunctor3_82405B20* pFunctor = MakeFunctor_82405B20(*(int*)(pThis + 4), (int)"Show", (int)(void*)HUDMessageShow_823DD870);
    ListInsert_82563908(pThis + 0x18, *(int*)(pThis + 0x1c), &pFunctor);
}

// retail 823DD870: widens the narrow text and hands it to the message singleton.
void HUDMessageShow_823DD870(const char* pText)
{
    Fun_Runtime::cString sNarrow(pText, pText + strlen(pText));
    Fun_Runtime::cString sText;
    sText.assign(sNarrow, 0, (size_t)-1);
    sub_823DD778(HUD_SingletonInstance_823DD660(), sText);
}

// retail 823DD7E0 (PROVISIONAL name): wide-string twin of 823DD870.
void HUDMessageShowW_823DD7E0(const wchar_t* pText)
{
    Fun_Runtime::cString sWide(pText);
    Fun_Runtime::cString sText;
    sText.assign(sWide, 0, (size_t)-1);
    sub_823DD778(HUD_SingletonInstance_823DD660(), sText);
}

// retail 823DE178 (PROVISIONAL name): calls vtable slot 2 on the member object at +0x48, then clears the flag byte at +0xC.
void HUDMessage_ResetMember_823DE178(char* pThis)
{
    char* pMember = *(char**)(pThis + 0x48);
    (*(void (***)(char*))pMember)[2](pMember);
    pThis[0xC] = 0;
}


// retail 82400C88 (PROVISIONAL name role): pops the last string of the message deque (map +4, size +8, start +0xC, count +0x10).
void sub_82400C88(void* pQueue)
{
    char* pThis = (char*)pQueue;
    if (*(int*)(pThis + 0x10) != 0) {
        unsigned nIndex = (*(int*)(pThis + 0xC) + *(int*)(pThis + 0x10)) - 1;
        if (*(unsigned*)(pThis + 8) <= nIndex)
            nIndex = nIndex - *(unsigned*)(pThis + 8);
        sub_8213BFF8(*(void**)(nIndex * 4 + *(int*)(pThis + 4)), 1, 0);
        unsigned nCount = *(unsigned*)(pThis + 0x10) - 1;
        *(unsigned*)(pThis + 0x10) = nCount;
        if (nCount == 0)
            *(int*)(pThis + 0xC) = 0;
    }
}
extern void sub_82400B78(void* pQueue, const Fun_Runtime::cString& sText);

// retail 823DD778 (PROVISIONAL name role): queues one message string in the deque at +0x30 (trimming it first when it holds more than 4),
// then notifies the sub-object at +0x1C through its vtable slot 1.
void sub_823DD778(void* pMessage, const Fun_Runtime::cString& sText)
{
    char* pThis = (char*)pMessage;
    if (*(unsigned*)(pThis + 0x40) > 4)
        sub_82400C88(pThis + 0x30);
    sub_82400B78(pThis + 0x30, sText);
    char* pSub = pThis + 0x1C;
    (*(void (***)(char*))pSub)[1](pSub);
}

// ---- message-list entries (0x3C bytes: wstring at +0, fields +0x1C..+0x38); retail 823DF560..823DF748 ----
extern void sub_8213C1C0(void* pStr, const void* pSrc, int nPos, int nCount); // retail 8213C1C0 (std::wstring::assign substr)
extern void sub_82401F00(void* pList, int nPos, void* pEntry);                // retail 82401F00 (list insert)

// retail 823DF748 (PROVISIONAL name): copies an entry; the +0x2C field is reset to 1.0f
char* HUDMessageEntry_Copy_823DF748(char* pDst, char* pSrc)
{
    sub_8213BFF8(pDst, 0, 0);
    sub_8213C1C0(pDst, pSrc, 0, -1);
    *(int*)(pDst + 0x1C) = *(int*)(pSrc + 0x1C);
    *(int*)(pDst + 0x20) = *(int*)(pSrc + 0x20);
    *(int*)(pDst + 0x24) = *(int*)(pSrc + 0x24);
    *(int*)(pDst + 0x28) = *(int*)(pSrc + 0x28);
    *(float*)(pDst + 0x2C) = 1.0f;
    *(int*)(pDst + 0x30) = *(int*)(pSrc + 0x30);
    *(int*)(pDst + 0x34) = *(int*)(pSrc + 0x34);
    *(int*)(pDst + 0x38) = *(int*)(pSrc + 0x38);
    return pDst;
}

// retail 823DF6A0 (PROVISIONAL name): appends a copy of pEntry to the list at +0x1C (max 4 entries); returns the running id
int HUDMessageList_Add_823DF6A0(char* pThis, char* pEntry)
{
    char aTemp[0x3C];
    int nId;
    if (*(unsigned*)(pThis + 0x24) < 5)
    {
        HUDMessageEntry_Copy_823DF748(aTemp, pEntry);
        sub_82401F00(pThis + 0x1C, *(int*)(pThis + 0x20), aTemp);
        nId = *(int*)(pThis + 0x3C);
        *(int*)(pThis + 0x3C) = nId + 1;
        if (*(int*)(pThis + 0x24) == 1)
        {
            char* pSub = *(char**)(pThis + 0x28);
            (*(void (**)(char*))(*(char**)pSub + 4))(pSub);
        }
        sub_8213BFF8(aTemp, 1, 0);
    }
    else
        nId = 0;
    return nId;
}

// retail 823DF560 (PROVISIONAL name): adds an entry that carries only the given text
int HUDMessageList_AddText_823DF560(char* pThis, const void* pText)
{
    char aTemp[0x3C];
    sub_8213BFF8(aTemp, 0, 0);
    sub_8213C1C0(aTemp, pText, 0, -1);
    int nId = HUDMessageList_Add_823DF6A0(pThis, aTemp);
    sub_8213BFF8(aTemp, 1, 0);
    return nId;
}

// retail 82400D10 (PROVISIONAL name): std::list<HUD message>::erase(it); node has a wstring at +0x10; returns via pOut the next iterator
void* HUDMessageList_Erase_82400D10(void* pOut, char* pList, int* pNode)
{
    int* pNext = (int*)pNode[0];
    if (pNode != *(int**)(pList + 4))
    {
        *(int*)pNode[1] = (int)pNode[0];
        *(int*)(pNode[0] + 4) = pNode[1];
        sub_8213BFF8(pNode + 4, 1, 0);
        Fun_Runtime::cMemoryBlock block(pNode, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        --*(int*)(pList + 8);
    }
    *(int**)pOut = pNext;
    return pOut;
}

// retail 823DF7F0 (PROVISIONAL name): removes the list entry whose id (node +0x48) matches; notifies the sub-object when the head was removed
void HUDMessageList_Remove_823DF7F0(char* pThis, unsigned nId)
{
    int* pHead = *(int**)(pThis + 0x20);
    int* pFirst = (int*)*pHead;
    int* pNode = pFirst;
    if (pHead != pFirst)
    {
        while ((unsigned)pNode[0x12] != nId)
        {
            pNode = (int*)*pNode;
            if (pHead == pNode)
                return;
        }
        char aOut[0x10];
        HUDMessageList_Erase_82400D10(aOut, pThis + 0x1C, pNode);
        if (pFirst == pNode)
        {
            char* pSub = *(char**)(pThis + 0x28);
            (*(void (**)(char*))(*(char**)pSub + 4))(pSub);
        }
    }
}

// ---- scalar deleting destructor (PROVISIONAL name; vtable slot 0 of 820A7FC8) ----
extern void sub_821FF1D0(void* pVector); // retail 821FF1D0 (cVector dtor)
extern char Vtbl_820A7B4C[];             // retail 820A7B4C (HUD element base vtable)

// retail 823DDAE0: releases the buffer held at +0x2C (member at +0x28), clears it, then runs the element base destructor.
char* HUD_cMessage_DeletingDtor_823DDAE0(char* pThis, unsigned nFlags)
{
    char* pMember = pThis + 0x28;
    if (*(void**)(pMember + 4))
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pMember + 4), (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
    }
    *(int*)(pMember + 4) = 0;
    *(int*)(pMember + 8) = 0;
    *(int*)(pMember + 0xC) = 0;
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
