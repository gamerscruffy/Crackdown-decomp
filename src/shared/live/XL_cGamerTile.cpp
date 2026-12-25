// XL_cGamerTile.cpp (partial)
#include "live/XL_cGamerTile.h"

namespace Live
{

// retail 8243A0A8
cGamerTile::cGamerTile()
{
    m_Unknown08 = 0;
    m_Unknown30 = 0;
    m_Unknown34 = 0x100;
}

template class cSingleton<cGamerTile>; // retail 82458DF8

} // namespace Live

extern char Vtbl_820ACB44[]; // retail 820ACB44
extern char Vtbl_820ACB48[]; // retail 820ACB48
extern char Vtbl_820AC9CC[]; // retail 820AC9CC (cUpdate)
extern char Vtbl_820E5958[]; // retail 820E5958
extern void RefList_Destroy_824474C0(void* pList);   // retail 824474C0
extern void ContainerClear_82447028(void* pContainer); // retail 82447028

// retail 8243A230: cGamerTile destructor body (PROVISIONAL free-function form; symbol name kept so DeletingDtor_8243A1C8 links).
// Frees the result buffer at +0x30, clears the ref list at +0x20 and unregisters the two embedded cUpdate objects (+0x0C, +0x04).
void Dtor_8243A230(void* pThis)
{
    char* p = (char*)pThis;
    *(char**)p = Vtbl_820ACB44;
    *(char**)(p + 4) = Vtbl_820ACB48;
    if (*(void**)(p + 0x30) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(p + 0x30), (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(int*)(p + 0x30) = 0;
    }
    RefList_Destroy_824474C0(p + 0x20);
    *(char**)(p + 0xC) = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)(p + 0xC));
    ContainerClear_82447028(p + 0x10);
    *(char**)(p + 4) = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)(p + 4));
    *(char**)p = Vtbl_820E5958;
}

#include "fundamental/Memory.h"
extern void* XL_SingletonInstance_82458CB8();
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
extern void* sub_82380E50(unsigned int nSize, int nAlign, int nMemType, int bZero, int nCtor, const char* pFile, int nLine);
extern char* sub_823C65A0();                                                   // Live::cSingleton<...>::Instance
extern int ForwardUnlessSet_8292A900(int nId, int nCtx, int a, int b, int c, void* pReq, void* pSize, void* pBuf, void* pExtra);
extern void RefList_Erase_82447568(void* pOut, void* pList, int nValue);

// retail 8243A5D8 (PROVISIONAL name): issues the "get game tile id" request (0x4D5307DC). The result buffer (+0x30,
// size +0x34) grows on ERROR_INSUFFICIENT_BUFFER (0x7A); state +8 becomes 2 when the request is pending/done.
void cGamerTile_BeginGetGameTileId(char* pThis)
{
    XL_SingletonInstance_82458CB8();
    sub_82299000(L"Begin get game tile id");
    if (*(void**)(pThis + 0x30) != 0)
    {
        Fun_Runtime::cMemoryBlock blk(*(void**)(pThis + 0x30), (Fun_Runtime::eMemCtorType)0);
        blk.Deallocate();
        *(void**)(pThis + 0x30) = 0;
    }
    unsigned int* pSize = (unsigned int*)(pThis + 0x34);
    *(void**)(pThis + 0x30) = sub_82380E50(*pSize, 0, 0x40, 0, 0, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cGamerTile.cpp", 0x95);
    unsigned int nOldSize = *pSize;
    *(unsigned int*)(pThis + 0x2C) = 0x4064000F;
    for (int i = 0; i < 7; ++i)
        *(unsigned int*)(pThis + 0x3C + i * 4) = 0;
    int nPlayer = *(int*)(*(char**)(pThis + 0x24) + 4);
    int nRet = ForwardUnlessSet_8292A900(0x4D5307DC, *(int*)(sub_823C65A0() + 0x10), 1, nPlayer + 8, 1,
                                         pThis + 0x2C, pSize, *(void**)(pThis + 0x30), pThis + 0x3C);
    if (nRet == 0 || nRet == 0x3E5)
    {
        *(int*)(pThis + 8) = 2;
        return;
    }
    if (nRet == 0x7A)
    {
        if (*pSize > nOldSize)
            *pSize = nOldSize;
        else
            *pSize = *pSize << 1;
        XL_SingletonInstance_82458CB8();
        return;
    }
    char tmp[0x10];
    RefList_Erase_82447568(tmp, pThis + 0x20, *(int*)(*(char**)(pThis + 0x24) + 4));
    XL_SingletonInstance_82458CB8();
    *(int*)(pThis + 8) = 0;
}

extern int sub_82744570();
extern void sub_82459B70(void* pDst, void* pSrc);                 // copy a ref-counted smart pointer
extern int sub_827438A0(long long* pCounter); // retail 827438A0: stores timebase, returns 1
extern char* sub_82446F00(void* pMap, void* pKey);                 // map operator[]
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void RefPtr_Release_8245B9B8(void* pRef);
extern char Vtbl_820ACB38[];
extern char Vtbl_820ACE24[];

struct sGamerTileRef { void* m_pVTable; char* m_pObj; };

// retail 8243A860 (PROVISIONAL name): completes the "get game tile id" request. On success a ref-counted result
// object (vtable 820ACB38) is stored in the tile map under the player id and its listener is notified (slot 1).
void cGamerTile_EndGetGameTileId(char* pThis)
{
    if (*(int*)(pThis + 0x3C) == 0x3E5)
        return;
    if (sub_82744570() != 0)
    {
        char tmp[0x10];
        RefList_Erase_82447568(tmp, pThis + 0x20, *(int*)(*(char**)(pThis + 0x24) + 4));
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 8) = 0;
        return;
    }
    char* pPlayer = *(char**)(*(char**)(pThis + 0x24) + 4);
    char* pRes = (char*)sub_82381650(0x18, 0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cGamerTile.cpp", 0x119);
    if (pRes)
    {
        *(int*)(pRes + 4) = 0;
        *(void**)pRes = Vtbl_820ACB38;
        *(int*)(pRes + 0x10) = *(int*)(pThis + 0x38);
        *(long long*)(pRes + 8) = *(long long*)(pPlayer + 8);
    }
    sGamerTileRef ref1 = { Vtbl_820ACE24, pRes };
    if (pRes)
        *(int*)(pRes + 4) += 1;
    sGamerTileRef ref2 = { Vtbl_820ACE24, 0 };
    sub_82459B70(&ref2, &ref1);
    long long nTime;
    sub_827438A0(&nTime);
    char* pEntry = sub_82446F00(pThis + 0x10, pPlayer + 8);
    sub_82459B70(pEntry, &ref2);
    *(long long*)(pEntry + 8) = nTime;
    pPlayer = *(char**)(*(char**)(pThis + 0x24) + 4);
    if (*(void**)(pPlayer + 0x14) != 0)
    {
        void* pListener = *(void**)(pPlayer + 0x14);
        ((void (*)(void*, void*))(*(void***)pListener)[4 / 4])(pListener, &ref1);
    }
    char tmp2[0x10];
    RefList_Erase_82447568(tmp2, pThis + 0x20, *(int*)(*(char**)(pThis + 0x24) + 4));
    XL_SingletonInstance_82458CB8();
    ref2.m_pVTable = Vtbl_820ACE24;
    *(int*)(pThis + 8) = 0;
    RefPtr_Release_8245B9B8(&ref2);
    ref1.m_pVTable = Vtbl_820ACE24;
    RefPtr_Release_8245B9B8(&ref1);
}

extern int sub_82418938(void* pThis);     // sign-in state
extern unsigned char g_bUnknown82DE294E;
extern void cGamerTile_ServiceQueue_8243A470(char* pThis);
extern void sub_8243A738(char* pThis);

// retail 8243A2D8 (PROVISIONAL name): per-frame tick of the game-tile-id request, secondary-base this (+4).
void cGamerTile_Tick_8243A2D8(char* pSecondary)
{
    if (g_bUnknown82DE294E)
        return;
    if (sub_82418938(sub_823C65A0()) != 2)
        return;
    char* pThis = pSecondary - 4;
    unsigned int nState = *(unsigned int*)(pThis + 8);
    if (nState > 4)
        return;
    switch (nState)
    {
    case 0:
        cGamerTile_ServiceQueue_8243A470(pThis);
        return;
    case 1:
        cGamerTile_BeginGetGameTileId(pThis);
        return;
    case 2:
    {
        if (*(int*)(pThis + 0x3C) == 0x3E5)
            return;
        int nErr = sub_82744570();
        if (nErr == 0 || nErr == 0x7A)
        {
            if (nErr == 0x7A)
            {
                *(int*)(pThis + 8) = 1;
                *(int*)(pThis + 0x34) <<= 1;
            }
            sub_82299000(L"End get game tile id");
            int* pReq = *(int**)(pThis + 0x30);
            if (pReq[0] == 1 && (unsigned int)(**(int**)(pReq + 1) - 1) <= 1)
            {
                *(int*)(pThis + 8) = 3;
                return;
            }
        }
        char tmp[0x10];
        RefList_Erase_82447568(tmp, pThis + 0x20, *(int*)(*(char**)(pThis + 0x24) + 4));
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 8) = 0;
        return;
    }
    case 3:
        sub_8243A738(pThis);
        return;
    case 4:
        cGamerTile_EndGetGameTileId(pThis);
        return;
    }
}

// retail 8243A470 (PROVISIONAL name): state 0 of the tick. Drains the pending request list (+0x20): each request's key
// (64-bit at +8) is looked up in the key map (+0x10, head node +0x14); an entry found is stamped with the current
// counter (+0x20), notified through vslot 1 of its owner (+0x14) and the request erased. A request without an entry
// ends the drain with state 1.
void cGamerTile_ServiceQueue_8243A470(char* pThis)
{
    while (*(int*)(pThis + 0x28) != 0)
    {
        char* pHead = *(char**)(pThis + 0x14);
        char* pReq = *(char**)(*(char**)(pThis + 0x24) + 4);
        unsigned long long nKey = *(unsigned long long*)(pReq + 8);
        char* pFound = pHead;
        char* pNode = *(char**)(pHead + 4);
        while (*(unsigned char*)(pNode + 0x29) == 0)
        {
            if (*(unsigned long long*)(pNode + 0x10) < nKey)
            {
                pNode = *(char**)(pNode + 8);
            }
            else
            {
                pFound = pNode;
                pNode = *(char**)pNode;
            }
        }
        if (pHead == pFound || nKey < *(unsigned long long*)(pFound + 0x10))
            pFound = pHead;
        if (*(char**)(pThis + 0x14) == pFound)
        {
            *(int*)(pThis + 8) = 1;
            return;
        }
        long long nNow;
        sub_827438A0(&nNow);
        *(long long*)(pFound + 0x20) = nNow;
        char* pOwner = *(char**)(*(char**)(*(char**)(pThis + 0x24) + 4) + 0x14);
        (*(void (**)(char*, char*))(*(char**)pOwner + 4))(pOwner, pFound + 0x18);
        char tmp[8];
        RefList_Erase_82447568(tmp, pThis + 0x20, *(int*)(*(char**)(pThis + 0x24) + 4));
    }
}

extern unsigned long XUserReadGamerPictureByKey(const void* pKey, int bSmall, void* pBuf, unsigned long nPitch, unsigned long nHeight, void* pOverlapped);

// retail 8243A738 (PROVISIONAL name): allocates the 0x4000-byte picture buffer (+0x38) and starts reading the
// gamer picture for the request's player key (+0x18 into the player record).
void cGamerTile_BeginReadGamerPicture_8243A738(char* pThis)
{
    *(void**)(pThis + 0x38) = Fun_Runtime::AllocateNormal(0x4000, 0x10, (eMemType)0x40);
    for (int i = 0; i < 7; ++i)
        *(int*)(pThis + 0x3C + i * 4) = 0;
    char* pPlayer = *(char**)(*(char**)(pThis + 0x30) + 4);
    unsigned long nRet = XUserReadGamerPictureByKey(pPlayer + 0x18, 0, *(void**)(pThis + 0x38), 0x100, 0x40, pThis + 0x3C);
    if (nRet != 0 && nRet != 0x3E5)
    {
        char tmp[0x10];
        RefList_Erase_82447568(tmp, pThis + 0x20, *(int*)(*(char**)(pThis + 0x24) + 4));
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 8) = 0;
    }
    else
        *(int*)(pThis + 8) = 4;
}

extern void* sub_826AEC58(int nWidth, int nHeight, int nLevels, int nUsage, int nFormat, int nPool, int a, int b); // D3DDevice_CreateTexture
extern void sub_826AE1C0(void* pTexture, int nLevel, int a, int b, void** ppBits, int* pPitch, int* pWidth, int* pHeight); // D3D::LockSurface
extern void sub_826ACB80(void* pTexture, unsigned int nBase, unsigned int nMip);   // finishes the surface set-up

// retail 8243AC28 (PROVISIONAL name): creates a 64x64 texture and fills it with the 0x4000 bytes of gamer picture held at +0x10.
void* cGamerTile_CreateTexture_8243AC28(char* pPicture)
{
    char* pTexture = (char*)sub_826AEC58(0x40, 0x40, 1, 1, 0, 0x18280086, 0, 3);
    void* pBits;
    int nPitch, nWidth, nHeight;
    sub_826AE1C0(pTexture, 0, 0, 0, &pBits, &nPitch, &nWidth, &nHeight);
    memcpy(pBits, *(void**)(pPicture + 0x10), 0x4000);
    sub_826ACB80(pTexture, *(unsigned int*)(pTexture + 0x20) & 0xFFFFF000, *(unsigned int*)(pTexture + 0x30) & 0xFFFFF000);
    return pTexture;
}
