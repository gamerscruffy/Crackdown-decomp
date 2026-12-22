#pragma once
// PROVISIONAL helpers shared by the constrained-prop console commands: the local player's current target object.
#include "../../gameobjectmanager/cGameBase.h"

// virtual +0x20 (nSlot 0x20) or +0x40 of the object at entity+0x1420
__forceinline void* RetCommandTarget(char* pLocal, int nSlot)
{
    char* pLink = *(char**)(pLocal + 0x124);
    char* pEntity = pLink ? pLink - 0x20 : 0;
    void* pHolder = *(void**)(pEntity + 0x1420);
    return ((void* (*)(void*))(*(void***)pHolder)[nSlot / 4])(pHolder);
}

__forceinline bool IsKindOf(void* pObject, const void* pClass)
{
    void* pSub = (char*)pObject + 0x34;
    return ((char (*)(void*, const void*))(*(void***)pSub)[1])(pSub, pClass) != 0;
}
