// z:\rtw\depts\prog\libraries\shared\damage\cHingedComponent.cpp (PARTIAL; class not modeled, members are touched through raw offsets)
#include "fundamental/Memory.h"
#include <math.h>

extern void sub_8234BDC0(char* pGlass);                       // retail 8234BDC0 (vehicle glass break), declared only
extern char* VehicleDamageManager_Build_8234A188(char* pThis, unsigned char nKind, int nParam); // retail 8234A188
extern void HingedComponent_Detach_8234CE98(char* pThis);    // retail 8234CE98
char* HingedComponent_Open_8234D000(char* pThis);
extern char Vtbl_8207B734[];                                  // retail 8207B734 (temporary link reference)
extern char Vtbl_820E5958[];                                  // retail 820E5958
extern float g_f820727DC;                                     // retail 820727DC (impulse scale)

// retail 8234BD40 - PROVISIONAL name (owner inferred: it passes `this` on to the cHingedComponent.cpp function 8234D000): once the component is unflagged (+0x12) and its trigger time (+0x24) has been reached, breaks the glass child (+0x88) if present, then runs 8234D000.
void HingedComponent_Update_8234BD40(char* pThis, float fTime)
{
    if (pThis[0x12] == 0 && *reinterpret_cast<float*>(pThis + 0x24) <= fTime && *reinterpret_cast<int*>(pThis + 0x88) != 0)
        sub_8234BDC0(*reinterpret_cast<char**>(pThis + 0x88));
    if (pThis[0x12] == 0 && *reinterpret_cast<float*>(pThis + 0x24) <= fTime)
        HingedComponent_Open_8234D000(pThis);
}

extern void sub_8234C918(char* pThis);                        // retail 8234C918
extern char* sub_8298AB28(char* pThis, char* pEntityA, char* pEntityB, void* pData, int nPriority, int nUnk); // retail 8298AB28 (hkpConstraintInstance ctor)
extern void hkEntity_AddListener_8298B508(char* pEntity, void* pListener); // retail 8298B508
extern void sub_82980818(char* pWorld, char* pConstraint);     // retail 82980818 (hkpWorld add constraint)
extern void sub_82399B58(char* pThis, char* pOwner);           // cNonGameBase::SetOwner, retail 82399B58
extern void** g_pUnknown82D1AEE8;                              // retail 82D1AEE8: the Havok allocator
extern char* g_pUnknown_82DE3EEC;                              // retail 82DE3EEC: the Havok world

// retail 8234CE98 - PROVISIONAL name (owner: only called by 8234D000): releases the linked entry (+0x38) from the vehicle and
// joins the two rigid bodies with a new constraint built from the data at +0x40.
void HingedComponent_Detach_8234CE98(char* pThis)
{
    typedef char* (*BodyFn)(char*);
    typedef void (*ReleaseFn)(char*, void*, int, int);
    char* pLink = *reinterpret_cast<char**>(pThis + 0x38);
    char* pEntry = pLink ? pLink - 0x20 : 0;
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x18);
    char* pBody = (*reinterpret_cast<BodyFn*>(*reinterpret_cast<char**>(pVehicle) + 0x260))(pVehicle);
    (*reinterpret_cast<ReleaseFn*>(*reinterpret_cast<char**>(pEntry) + 0x28C))(pEntry, *reinterpret_cast<void**>(pBody + 0x30), 1, 1);
    sub_8234C918(pThis);

    char* pMem = reinterpret_cast<char* (*)(void*, int, int)>((*reinterpret_cast<void***>(g_pUnknown82D1AEE8))[0x10 / 4])(g_pUnknown82D1AEE8, 0x28, 0x29);
    *reinterpret_cast<unsigned short*>(pMem + 4) = 0x28;
    pLink = *reinterpret_cast<char**>(pThis + 0x38);
    pEntry = pLink ? pLink - 0x20 : 0;
    pVehicle = *reinterpret_cast<char**>(pThis + 0x18);
    void* pData = *reinterpret_cast<void**>(pThis + 0x40);
    char* pEntryBody = (*reinterpret_cast<BodyFn*>(*reinterpret_cast<char**>(pEntry) + 0x260))(pEntry);
    char* pVehicleBody = (*reinterpret_cast<BodyFn*>(*reinterpret_cast<char**>(pVehicle) + 0x260))(pVehicle);
    char* pConstraint = sub_8298AB28(pMem, pVehicleBody, pEntryBody, pData, 1, 1);
    *reinterpret_cast<char**>(pThis + 0x44) = pConstraint;
    pConstraint[0x19] = 1;
    pThis[0x29] = 0;
    pLink = *reinterpret_cast<char**>(pThis + 0x38);
    pEntry = pLink ? pLink - 0x20 : 0;
    hkEntity_AddListener_8298B508((*reinterpret_cast<BodyFn*>(*reinterpret_cast<char**>(pEntry) + 0x260))(pEntry), pThis + 0x20);
    sub_82980818(g_pUnknown_82DE3EEC, *reinterpret_cast<char**>(pThis + 0x44));
    pLink = *reinterpret_cast<char**>(pThis + 0x38);
    sub_82399B58(pLink ? pLink - 0x20 : 0, *reinterpret_cast<char**>(pThis + 0x18));
}

// retail 8234D000 - PROVISIONAL name (the console command opencarcomponent [hood | boot] calls it): re-links the component to its
// vehicle-damage entry (+0x2C link, entry at link-0x20), marks it unflagged (+0x12), and while the component is active and the
// vehicle (+0x18) is flagged either runs 8234CE98 or pushes the linked entry along the vehicle->entry direction (vslot 0x18C).
// Returns the linked entry or 0.
char* HingedComponent_Open_8234D000(char* pThis)
{
    typedef char* (*GetManagerFn)(char*);
    typedef char (*BoolFn)(char*);
    typedef float* (*GetPosFn)(float*, char*);
    typedef void (*PushFn)(char*, float*);
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x18);
    char* pManager = (*reinterpret_cast<GetManagerFn*>(*reinterpret_cast<char**>(pVehicle) + 0x4D8))(pVehicle);
    char* pBuilt = VehicleDamageManager_Build_8234A188(pManager, *reinterpret_cast<unsigned char*>(pThis + 0x14), 1);
    char* pTarget = pBuilt ? pBuilt + 0x20 : 0;

    // Temporary link reference on the stack (vtable 8207B734): +4/+8 list neighbours, +0xC target.
    int aTemp[4];
    aTemp[0] = reinterpret_cast<int>(Vtbl_8207B734);
    aTemp[3] = reinterpret_cast<int>(pTarget);
    if (pTarget)
    {
        int* pT4 = reinterpret_cast<int*>(pTarget + 4);
        aTemp[2] = reinterpret_cast<int>(pT4);
        aTemp[1] = pT4[1];
        pT4[1] = reinterpret_cast<int>(aTemp);
        *reinterpret_cast<int*>(aTemp[1] + 8) = reinterpret_cast<int>(aTemp);
    }

    // Assign it to the member link at +0x2C (detach from the old target first).
    int* pLink = reinterpret_cast<int*>(pThis + 0x2C);
    if (pLink[3] != 0)
    {
        *reinterpret_cast<int*>(pLink[2] + 4) = pLink[1];
        *reinterpret_cast<int*>(pLink[1] + 8) = pLink[2];
    }
    pLink[3] = aTemp[3];
    if (aTemp[3] != 0)
    {
        int* pT4 = reinterpret_cast<int*>(aTemp[3] + 4);
        pLink[2] = reinterpret_cast<int>(pT4);
        pLink[1] = pT4[1];
        pT4[1] = reinterpret_cast<int>(pLink);
        *reinterpret_cast<int*>(pLink[1] + 8) = reinterpret_cast<int>(pLink);
        if (aTemp[3] != 0)
        {
            *reinterpret_cast<int*>(aTemp[2] + 4) = aTemp[1];
            *reinterpret_cast<int*>(aTemp[1] + 8) = aTemp[2];
        }
    }
    pThis[0x12] = 1;
    aTemp[0] = reinterpret_cast<int>(Vtbl_820E5958);

    if (pLink[3] != 0 && pLink[3] - 0x20 != 0 && pThis[0x28] != 0)
    {
        pVehicle = *reinterpret_cast<char**>(pThis + 0x18);
        if (pVehicle[0xBB] & 1)
        {
            if ((*reinterpret_cast<BoolFn*>(*reinterpret_cast<char**>(pVehicle) + 0xF0))(pVehicle) == 0)
            {
                HingedComponent_Detach_8234CE98(pThis);
            }
            else
            {
                char* pEntry = reinterpret_cast<char*>(pLink[3] - 0x20);
                float vA[4];
                float vB[4];
                (*reinterpret_cast<GetPosFn*>(*reinterpret_cast<char**>(pVehicle) + 0xB8))(vA, pVehicle);
                (*reinterpret_cast<GetPosFn*>(*reinterpret_cast<char**>(pEntry) + 0xB8))(vB, pEntry);
                float d[4];
                d[0] = vB[0] - vA[0];
                d[1] = vB[1] - vA[1];
                d[2] = vB[2] - vA[2];
                d[3] = 1.0f;
                float fLenSq = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
                if (fLenSq != 0.0f)
                {
                    float fInv = 1.0f / sqrtf(fLenSq);
                    d[0] *= fInv;
                    d[1] *= fInv;
                    d[2] *= fInv;
                }
                d[0] *= g_f820727DC;
                d[1] *= g_f820727DC;
                d[2] *= g_f820727DC;
                (*reinterpret_cast<PushFn*>(*reinterpret_cast<char**>(pEntry) + 0x18C))(pEntry, d);
            }
        }
    }
    return pLink[3] != 0 ? reinterpret_cast<char*>(pLink[3] - 0x20) : 0;
}

// retail 8234D420 - PROVISIONAL name (owner: it only calls the cHingedComponent.cpp function 8234D000): opens the component once
// it is unflagged (+0x12) and its trigger time (+0x24) has been reached.
void HingedComponent_UpdateOpen_8234D420(char* pThis, float fTime)
{
    if (pThis[0x12] != 0)
        return;
    if (fTime < *reinterpret_cast<float*>(pThis + 0x24))
        return;
    HingedComponent_Open_8234D000(pThis);
}
