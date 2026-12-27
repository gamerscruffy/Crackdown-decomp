#include <xtl.h>
#include "live/XL_cLive.h"
// cAchievementReadQueue.cpp (partial)
#include "live/achievements/cAchievementReadQueue.h"

namespace Live
{

template class cSingleton<cAchievementReadQueue>; // retail 82211A68

} // namespace Live

extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance, user index at +0x10

// retail 82440518: PROVISIONAL name; starts the size query for the newest request.
// The request deque sits at +4 (map +4, map size +8, first +0xC, count +0x10), one XUID-led element per block.
void cAchievementReadQueue_BeginSizeRead_82440518(char* pThis)
{
    DWORD nUserIndex = *(DWORD*)(sub_823C65A0() + 0x10);
    char* pDeque = pThis + 4;
    unsigned int nBack = *(unsigned int*)(pDeque + 0x10) + *(unsigned int*)(pDeque + 0xC) - 1;
    unsigned int nMapSize = *(unsigned int*)(pDeque + 8);
    if (nMapSize <= nBack)
        nBack -= nMapSize;
    XUID xuid = *(XUID*)(*(XUID***)(pDeque + 4))[nBack];
    Live::Log(L"Begin reading achievement data size - player 0x%x", xuid);
    *(DWORD*)(pThis + 0x18) = 0;
    DWORD dwResult = XUserCreateAchievementEnumerator(0, nUserIndex, xuid, (DWORD)-1, 0, 0x400,
        (DWORD*)(pThis + 0x18), (HANDLE*)(pThis + 0x20));
    if (dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING)
    {
        *(int*)(pThis + 0x54) = 2;
        return;
    }
    if (pThis[0x58])
    {
        unsigned int nSize = *(unsigned int*)(pDeque + 0x10);
        if (nSize != 0)
        {
            *(unsigned int*)(pDeque + 0x10) = nSize - 1;
            if (nSize == 1)
                *(unsigned int*)(pDeque + 0xC) = 0;
        }
    }
    *(int*)(pThis + 0x54) = 0;
}

extern void sub_8244A0F8(void* pVector, void* pValue); // retail 8244A0F8: vector<void*>::push_back

// retail 82440770: PROVISIONAL name; starts reading the achievement picture for the newest request into a fresh 0x4000-byte block.
void cAchievementReadQueue_BeginImageRead_82440770(char* pThis)
{
    char* pDeque = pThis + 4;
    unsigned int nBack = *(unsigned int*)(pDeque + 0x10) + *(unsigned int*)(pDeque + 0xC) - 1;
    unsigned int nMapSize = *(unsigned int*)(pDeque + 8);
    if (nMapSize <= nBack)
        nBack -= nMapSize;
    XUID xuid = *(XUID*)(*(XUID***)(pDeque + 4))[nBack];
    Live::Log(L"Begin reading achievement image - player 0x%x", xuid);
    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(0x4000, 0x10, (eMemType)0x40, 0x53));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    void* pBuffer = (char*)block.MemoryUser() + 0x18;
    sub_8244A0F8(pThis + 0x44, &pBuffer);
    for (int i = 0; i < 7; ++i)
        *(int*)(pThis + 0x24 + i * 4) = 0;
    int nIndex;
    if (*(int*)(pThis + 0x48) == 0)
        nIndex = 0;
    else
        nIndex = (*(int*)(pThis + 0x4C) - *(int*)(pThis + 0x48)) >> 2;
    DWORD dwResult = XUserReadAchievementPicture(*(DWORD*)(sub_823C65A0() + 0x10), 0,
        *(DWORD*)(*(int*)(pThis + 0x1C) + nIndex * 0x24 - 0x14), (PBYTE)pBuffer, 0x100, 0x40, (PXOVERLAPPED)(pThis + 0x24));
    if (dwResult == 0)
    {
        *(int*)(pThis + 0x54) = 8;
    }
    else if (dwResult == 0x3E4 || dwResult == 0x3E5)
    {
        *(int*)(pThis + 0x54) = 7;
    }
    else
    {
        if (pThis[0x58] && *(unsigned int*)(pDeque + 0x10) != 0)
        {
            unsigned int nSize = *(unsigned int*)(pDeque + 0x10) - 1;
            *(unsigned int*)(pDeque + 0x10) = nSize;
            if (nSize == 0)
                *(unsigned int*)(pDeque + 0xC) = 0;
        }
        *(int*)(pThis + 0x54) = 0;
    }
}

extern int sub_82744D40(int hEnum, void* pBuffer, unsigned nSize, int nUnused); // retail 82744D40 (enumerator read)

// retail 824405F8: PROVISIONAL name; allocates the (zeroed) result buffer sized by the earlier size query and starts the enumeration.
void cAchievementReadQueue_BeginDataRead_824405F8(char* pThis)
{
    if (*(int*)(pThis + 0x1C) != 0)
    {
        Fun_Runtime::cMemoryBlock freeBlock((void*)*(int*)(pThis + 0x1C), (Fun_Runtime::eMemCtorType)0);
        freeBlock.Deallocate();
        *(int*)(pThis + 0x1C) = 0;
    }
    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(*(unsigned*)(pThis + 0x18), 0x10, (eMemType)0x40, 0x53));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    *(int*)(pThis + 0x1C) = (int)((char*)block.MemoryUser() + 0x18);
    memset((void*)*(int*)(pThis + 0x1C), 0, *(unsigned*)(pThis + 0x18));
    for (int i = 0; i < 7; ++i)
        *(int*)(pThis + 0x24 + i * 4) = 0;
    int nResult = sub_82744D40(*(int*)(pThis + 0x20), *(void**)(pThis + 0x1C), *(unsigned*)(pThis + 0x18), 0);
    if (nResult == 0)
    {
        *(int*)(pThis + 0x54) = 4;
    }
    else if (nResult == 0x3E5)
    {
        *(int*)(pThis + 0x54) = 3;
    }
    else
    {
        if (pThis[0x58] && *(unsigned int*)(pThis + 0x14) != 0)
        {
            unsigned int nSize = *(unsigned int*)(pThis + 0x14) - 1;
            *(unsigned int*)(pThis + 0x14) = nSize;
            if (nSize == 0)
                *(unsigned int*)(pThis + 0x10) = 0;
        }
        *(int*)(pThis + 0x54) = 0;
    }
}

extern unsigned char g_b82DE294F;                      // retail 82DE294F: disables achievement reads
extern int sub_82418938(void* pThis);                  // sign-in state
extern int sub_82744CA8(void* pOverlapped, int a, int b); // retail 82744CA8 (overlapped result)
extern void sub_82440CA0(char* pThis);                 // retail 82440CA0 (LiveReadQueue_Clear)
extern void sub_824533A0(void* pVector, int nCount);   // retail 824533A0 (vector reserve)
extern void sub_82440940(char* pThis);                 // retail 82440940

// retail 82440150: PROVISIONAL name; per-frame state machine of the achievement read queue (state at +0x54).
void cAchievementReadQueue_Update_82440150(char* pThis)
{
    if (g_b82DE294F != 0)
        return;
    if (sub_82418938(sub_823C65A0()) == 0)
        return;
    char* pDeque = pThis + 4;
    switch (*(int*)(pThis + 0x54))
    {
    case 0:
        if (*(int*)(pThis + 0x14) != 0)
            *(int*)(pThis + 0x54) = 1;
        return;
    case 1:
        cAchievementReadQueue_BeginSizeRead_82440518(pThis);
        return;
    case 2:
        cAchievementReadQueue_BeginDataRead_824405F8(pThis);
        return;
    case 3:
    {
        int nResult = sub_82744CA8(pThis + 0x24, 0, 0);
        if (nResult != 0x3E4 && nResult != 0x3E5)
        {
            if (nResult == 0)
            {
                unsigned int nBack = *(unsigned int*)(pDeque + 0x10) + *(unsigned int*)(pDeque + 0xC) - 1;
                if (*(unsigned int*)(pDeque + 8) <= nBack)
                    nBack -= *(unsigned int*)(pDeque + 8);
                XUID xuid = *(XUID*)(*(XUID***)(pDeque + 4))[nBack];
                Live::Log(L"End reading achievement data - player 0x%x", xuid);
                *(int*)(pThis + 0x54) = 4;
                return;
            }
            if (pThis[0x58] && *(unsigned int*)(pThis + 0x14) != 0)
            {
                unsigned int nSize = *(unsigned int*)(pThis + 0x14) - 1;
                *(unsigned int*)(pThis + 0x14) = nSize;
                if (nSize == 0)
                    *(unsigned int*)(pThis + 0x10) = 0;
            }
            *(int*)(pThis + 0x54) = 0;
        }
        return;
    }
    case 4:
    {
        *(unsigned int*)(pThis + 0x40) = 0;
        unsigned int nIndex;
        do
        {
            nIndex = *(unsigned int*)(pThis + 0x40);
            if (*(int*)(nIndex * 0x24 + *(int*)(pThis + 0x1C)) == 0)
                break;
            *(unsigned int*)(pThis + 0x40) = nIndex + 1;
        } while ((nIndex + 1) * 0x24 <= *(unsigned int*)(pThis + 0x18));
        *(int*)(pThis + 0x54) = 5;
        return;
    }
    case 5:
        sub_82440CA0(pThis);
        sub_824533A0(pThis + 0x44, *(int*)(pThis + 0x40));
        *(int*)(pThis + 0x54) = 6;
        return;
    case 6:
        cAchievementReadQueue_BeginImageRead_82440770(pThis);
        return;
    case 7:
    {
        int nResult = sub_82744CA8(pThis + 0x24, 0, 0);
        if (nResult != 0x3E4 && nResult != 0x3E5)
        {
            if (nResult != 0)
            {
                if (pThis[0x58] && *(unsigned int*)(pThis + 0x14) != 0)
                {
                    unsigned int nSize = *(unsigned int*)(pThis + 0x14) - 1;
                    *(unsigned int*)(pThis + 0x14) = nSize;
                    if (nSize == 0)
                        *(unsigned int*)(pThis + 0x10) = 0;
                }
                *(int*)(pThis + 0x54) = 0;
            }
            *(int*)(pThis + 0x54) = 8; // ORIGINAL BUG: overwrites the reset to 0 after a failed picture read
        }
        return;
    }
    case 8:
    {
        unsigned int nBack = *(unsigned int*)(pDeque + 0x10) + *(unsigned int*)(pDeque + 0xC) - 1;
        if (*(unsigned int*)(pDeque + 8) <= nBack)
            nBack -= *(unsigned int*)(pDeque + 8);
        XUID xuid = *(XUID*)(*(XUID***)(pDeque + 4))[nBack];
        Live::Log(L"End reading achievement image - player 0x%x", xuid);
        *(int*)(pThis + 0x54) = 9;
        return;
    }
    case 9:
    {
        unsigned int nCount = 0;
        if (*(int*)(pThis + 0x48) != 0)
            nCount = (unsigned int)((*(int*)(pThis + 0x4C) - *(int*)(pThis + 0x48)) >> 2);
        *(int*)(pThis + 0x54) = (nCount < *(unsigned int*)(pThis + 0x40)) ? 6 : 10;
        return;
    }
    case 10:
        *(int*)(pThis + 0x54) = 0xB;
        return;
    case 0xB:
        sub_82440940(pThis);
        return;
    }
}
