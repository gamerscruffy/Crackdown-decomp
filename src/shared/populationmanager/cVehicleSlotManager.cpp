// cVehicleSlotManager.cpp - z:\rtw\depts\prog\libraries\shared\populationmanager\cVehicleSlotManager.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"

static const char s_cVehicleSlotManager_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\populationmanager\\cVehicleSlotManager.cpp";

// 82516690 - PROVISIONAL name: (re)sizes the slot array: +0 slots, +4 capacity, +5 count, +6 half capacity, +7 limit.
void cVehicleSlotManager_SetCapacity_82516690(char* pThis, unsigned char nCapacity)
{
    void*& pSlots = *(void**)pThis;
    if (pSlots)
    {
        // ORIGINAL BUG: reallocates nCapacity bytes, not nCapacity 4-byte slots.
        void* pNew = Fun_Runtime::FunRealloc(pSlots, nCapacity, 0, (Fun_Runtime::eMemCtorType)0, s_cVehicleSlotManager_File, 0x2b);
        if (pNew)
        {
            unsigned char nCount = pThis[5];
            pSlots = pNew;
            pThis[4] = nCapacity;
            pThis[5] = nCount < nCapacity ? nCount : nCapacity;
        }
    }
    else
    {
        pSlots = Fun_Runtime::FunMalloc(nCapacity * 4, 0, (eMemType)3, false, (Fun_Runtime::eMemCtorType)0, s_cVehicleSlotManager_File, 0x37);
        if (pSlots)
        {
            pThis[4] = nCapacity;
            pThis[5] = 0;
        }
    }
    unsigned char n = pThis[4];
    pThis[7] = n;
    pThis[6] = (unsigned char)(n >= 1.0f ? (double)(unsigned __int64)(n >> 1) : 1.0);
}

// 82516970 - PROVISIONAL name: moves slots whose id matches an entry of pSrc (nCount entries, stride 0x28, entry[0] -> object with id at +0) to the front of the
// slot array, then updates the limit byte (+7) from the matched count and the half capacity (+6).
void cVehicleSlotManager_Unknown82516970(int* pThis, unsigned int* pSrc, unsigned int nCount)
{
    unsigned int nMatched = 0;
    int* pCur = (int*)*pThis;
    int* pEnd = pCur + *(unsigned char*)((char*)pThis + 5);
    if (pCur != pEnd)
    {
        do
        {
            unsigned int* pEntry = pSrc;
            if (pSrc != pSrc + ((nCount & 0xff) + (nCount & 0xff) * 4) * 2)
            {
                do
                {
                    if (*(int*)*pEntry == *pCur)
                    {
                        int nOff = nMatched * 4;
                        nMatched = (nMatched + 1) & 0xff;
                        int nOld = *(int*)(nOff + *pThis);
                        *(int*)(nOff + *pThis) = *pCur;
                        *pCur = nOld;
                        break;
                    }
                    pEntry += 10;
                } while (pEntry != pSrc + ((nCount & 0xff) + (nCount & 0xff) * 4) * 2);
            }
            pCur++;
        } while (pCur != pEnd);
    }
    unsigned int nHalf = *(unsigned char*)((char*)pThis + 6);
    unsigned int nMax = nMatched;
    if (nMatched <= nHalf)
        nMax = nHalf;
    if (*(unsigned char*)((char*)pThis + 5) <= nMax)
    {
        *((char*)pThis + 7) = *((char*)pThis + 5);
        return;
    }
    if (nHalf < nMatched)
    {
        *((char*)pThis + 7) = (char)nMatched;
        return;
    }
    *((char*)pThis + 7) = *((char*)pThis + 6);
}

// retail 82516790 - PROVISIONAL name: adds nObj to the slot list (+0 array, +4 capacity, +5 count, +7 locked
// prefix). When full, it takes the place of the first entry whose ref count (+0x268) is zero. True if held.
char cVehicleSlotManager_Add_82516790(void* pSlotList, void* pObj)
{
    int* pArray = *(int**)pSlotList;
    unsigned char* pBytes = (unsigned char*)pSlotList;
    int nObj = (int)pObj;
    int* pLocked = pArray + pBytes[7];
    for (int* p = pArray; p != pLocked; ++p)
        if (*p == nObj)
            return 1;
    unsigned int nCount = pBytes[5];
    if (nCount < pBytes[4])
    {
        for (int* q = pArray + pBytes[7]; q < pArray + nCount; ++q)
            if (*q == nObj)
                return 1;
        pArray[nCount] = nObj;
        ++pBytes[5];
        return 1;
    }
    int* pFree = pArray;
    while (true)
    {
        if (pFree == pArray + nCount)
            return 0;
        if (*(short*)(*pFree + 0x268) == 0)
            break;
        ++pFree;
    }
    for (int* r = pArray; r < pArray + nCount; ++r)
        if (*r == nObj)
        {
            *r = *pFree;
            break;
        }
    *pFree = nObj;
    return 1;
}
