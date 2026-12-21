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
