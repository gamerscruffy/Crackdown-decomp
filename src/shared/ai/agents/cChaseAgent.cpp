// cChaseAgent (evidenced by the RetName string "ChaseAgent"; agent base unmodelled)

// retail 8218A060 (no .pdata): RetName virtual of cChaseAgent (PROVISIONAL free-function form)
const char* cChaseAgent_RetName_8218A060(void* pThis)
{
    return "ChaseAgent";
}

#include "fundamental/Vector.h"
#include "fundamental/Memory.h"
extern char* AI_cMoveAgent_Construct_821901D0(char* pThis, int nOwner);
extern char Vtbl_8207D550[];
extern char Vtbl_8207B734[];
extern float Glob_820722CC;
extern float g_f82BAB360;

// retail 8218A070 - PROVISIONAL name: cChaseAgent constructor (vtable 8207D550, cMoveAgent base; embedded 8207B734 object at +0xD4, zero vector at +0xF0, 1.0 at +0xFC).
char* AI_cChaseAgent_Construct_8218A070(char* pThis, int nOwner)
{
    AI_cMoveAgent_Construct_821901D0(pThis, nOwner);
    float fOne = Glob_820722CC;
    pThis[0xD0] = 0;
    *(void**)pThis = Vtbl_8207D550;
    *(int*)(pThis + 0xE0) = 0;
    *(void**)(pThis + 0xD4) = Vtbl_8207B734;
    *(float*)(pThis + 0xF0) = g_vZero8306F480.X();
    *(float*)(pThis + 0xF4) = g_vZero8306F480.Y();
    *(float*)(pThis + 0xF8) = g_vZero8306F480.Z();
    *(float*)(pThis + 0xFC) = fOne;
    *(float*)(pThis + 0x100) = g_f82BAB360;
    return pThis;
}

// retail 82190E58: vtable 8207D550 slot 17 - copies the int at +0x134 of the object at +0x68 into the +0xAA0 slot of the structure at +0xC0 of the object at +0x58, sets the flag at +0x9A, then continues through virtual slot 0x12 (PROVISIONAL name)
void cChaseAgent_Slot17_82190E58(char* pThis)
{
    int nValue = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = nValue;
    pThis[0x9A] = 1;
    typedef void (*tFn)(void*);
    (*(tFn**)pThis)[0x48 / 4](pThis);
}

// retail 82191098: vtable 8207D550 slot 14 - tail-forwards to virtual slot 0xC (PROVISIONAL name)
void cChaseAgent_Slot14_82191098(char* pThis)
{
    typedef void (*tFn)(void*);
    (*(tFn**)pThis)[0x30 / 4](pThis);
}

// retail 821903C0: vtable 8207D550 slot 3 - folds a set of members (floats at +0x70/74/78/80/84/88/90, bytes +0x98..0x9B, int +0xC4) into the running double sum at +0x38 and advances the u16 counter at +0x4A by 12 (PROVISIONAL name; looks like a state checksum)
void cChaseAgent_Slot3_821903C0(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    double dFlags = (double)(__int64)pThis[0x98 + 3] + (double)(__int64)pThis[0x98 + 2];
    double dByte1 = (double)(__int64)pThis[0x99];
    double dByte0 = (double)(__int64)pThis[0x98];
    *pSum = *(float*)(pThis + 0x70) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x74) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x78) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x80) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x84) + *pSum;
    *pCount = *pCount + 8; // 1 + 7 more steps folded below
    double dRest = dFlags + dByte1 + dByte0 + (double)(__int64)*(int*)(pThis + 0xC4) + *(float*)(pThis + 0x90);
    *pSum = (dRest + *(float*)(pThis + 0x88)) + *pSum;
}

extern void sub_82190328(void* pThis); // retail 82190328 (cMoveAgent destructor body)
// retail 8218A6E8 (PROVISIONAL name): cChaseAgent scalar deleting destructor
void* cChaseAgent_DeletingDtor_8218A6E8(char* pThis, unsigned nFlags)
{
    char* pNode = pThis + 0xD4;
    *(int*)pNode = (int)Vtbl_8207B734;
    if (*(int*)(pNode + 0xC))
    {
        *(int*)(*(char**)(pNode + 8) + 4) = *(int*)(pNode + 4);
        *(int*)(*(char**)(pNode + 4) + 8) = *(int*)(pNode + 8);
    }
    *(int*)pNode = 0x820E5958;
    sub_82190328(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// retail 82191848: vtable 8207D550 slot 20 (PROVISIONAL name): picks the move settings for the target's state
// (+0x234B), with hysteresis within each band, and passes them to the sub-object at +0x68.
void cChaseAgent_Slot20_82191848(char* pThis)
{
    char* pData = *(char**)(pThis + 0x58);
    char* pRef = *(char**)(*(char**)(pData + 0xC0) + 0x124);
    char* pTarget = pRef ? pRef - 0x20 : 0;
    int nState = 5;
    if (pTarget)
    {
        int nCurrent = *(int*)(pThis + 0xC4);
        nState = *(unsigned char*)(pTarget + 0x234B);
        if (nCurrent != 0)
        {
            if (nState <= 2 && nCurrent <= 2)
                return;
            if (nState >= 3 && nCurrent >= 3 && nState <= 4 && nCurrent <= 4)
                return;
            if (nState == 5 && nCurrent == 5)
                return;
        }
    }
    *(int*)(pThis + 0xC4) = nState;

    switch (nState)
    {
    case 0:
    case 1:
    case 2:
        *(int*)(*(char**)(pThis + 0x68) + 0xA4) = *(int*)(pData + 0x9C);
        *(int*)(*(char**)(pThis + 0x68) + 0xB0) = *(int*)(*(char**)(pThis + 0x58) + 0xB4);
        *(int*)(*(char**)(pThis + 0x68) + 0x98) = *(int*)(*(char**)(pThis + 0x58) + 0xBC);
        break;
    case 3:
    case 4:
        *(int*)(*(char**)(pThis + 0x68) + 0xA4) = *(int*)(pData + 0x98);
        *(int*)(*(char**)(pThis + 0x68) + 0xB0) = *(int*)(*(char**)(pThis + 0x58) + 0xB0);
        *(int*)(*(char**)(pThis + 0x68) + 0x98) = *(int*)(*(char**)(pThis + 0x58) + 0xB8);
        break;
    case 5:
        *(int*)(*(char**)(pThis + 0x68) + 0xA4) = *(int*)(pData + 0x98);
        *(int*)(*(char**)(pThis + 0x68) + 0xB0) = *(int*)(*(char**)(pThis + 0x58) + 0xAC);
        *(int*)(*(char**)(pThis + 0x68) + 0x98) = *(int*)(*(char**)(pThis + 0x58) + 0xB8);
        break;
    }
    *(unsigned char*)(*(char**)(pThis + 0x68) + 0x65) = 0;
    *(int*)(*(char**)(pThis + 0x68) + 0xAC) = *(int*)(*(char**)(pThis + 0x58) + 0xA0);
    *(int*)(*(char**)(pThis + 0x68) + 0xA0) = *(int*)(*(char**)(pThis + 0x58) + 0xA8);
    char* pSub = *(char**)(pThis + 0x68);
    typedef void (*tApply)(void*, void*);
    ((tApply)(*(void***)pSub)[0x60 / 4])(pSub, pThis + 0x5C);
}

extern void SetTargetAndNotify(char* p, char* q);       // retail 8215FDE8
extern int sub_8215FEA0(char* pAgent, void* pTarget, void* pArg);  // retail 8215FEA0

// retail 821913E8 - PROVISIONAL name: when the agent's virtual 0x34 reports a new kind-4 candidate whose object passes
// 8215FEA0 for both pA and pB, retargets to it
int cChaseAgent_TrySwitchTarget_821913E8(char* pThis, void* pA, void* pB)
{
    char* pAgent = *(char**)(pThis + 0x58);
    char* pFound = ((char*(*)(void*))(*(void***)pAgent)[0x34 / 4])(pAgent);
    if (pFound != 0 && *(int*)(pFound + 0x14) == 4) {
        char* pOwner = *(char**)(pThis + 0x58);
        if (pFound != *(char**)(pOwner + 0x84)) {
            void* pObject = *(void**)(pFound + 8);
            if (pObject != 0 && sub_8215FEA0(pOwner, pObject, pA) != 0 && sub_8215FEA0(pOwner, pObject, pB) != 0) {
                SetTargetAndNotify(*(char**)(pThis + 0x58), pFound);
                return 1;
            }
        }
    }
    return 0;
}
