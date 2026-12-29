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

extern void AI_cMoveAgent_Init_82190688(char* pThis);

// retail 8218A100 (vtable slot 8) - PROVISIONAL name: cChaseAgent init; tail-calls the cMoveAgent init.
void cChaseAgent_Slot8_8218A100(char* pThis)
{
    AI_cMoveAgent_Init_82190688(pThis);
}

extern float g_f82BAB360;
extern float g_f82072038;
void* sub_8215C6F8(void* pGraph, const Fun_Runtime::Vec3* pPosition, float fUnknownA, int nFlags, float fUnknownB);

// retail 821914C0 - PROVISIONAL name: cChaseAgent: as TrySwitchTarget, but only while the brain already has a live target.
bool cChaseAgent_TryRetarget_821914C0(char* pThis, void* pA, void* pB)
{
    char* pTarget = *(char**)(*(char**)(pThis + 0x58) + 0x84);
    if (pTarget && *(int*)(pTarget + 0xC))
    {
        char* pAgent = *(char**)(pThis + 0x58);
        char* pFound = ((char*(*)(void*))(*(void***)pAgent)[0x3C / 4])(pAgent);
        if (pFound && *(int*)(pFound + 0x14) == 4)
        {
            void* pObject = *(void**)(pFound + 8);
            if (pObject)
            {
                char* pOwner = *(char**)(pThis + 0x58);
                if (sub_8215FEA0(pOwner, pObject, pA) && sub_8215FEA0(pOwner, pObject, pB))
                {
                    SetTargetAndNotify(*(char**)(pThis + 0x58), pFound);
                    return true;
                }
            }
        }
    }
    return false;
}

// retail 82191750 - PROVISIONAL name: cChaseAgent: retargets from the graph node nearest the owner and moves to that node.
bool cChaseAgent_RetargetFromGraph_82191750(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    typedef Fun_Runtime::Vec3 (*tGetPos)(char*);
    Fun_Runtime::Vec3 vPos = (*(tGetPos**)pEntity)[0xB8 / 4](pEntity);
    float* pNode = (float*)sub_8215C6F8(*(void**)(pThis + 0xA4), &vPos, g_f82BAB360, 2, g_f82072038);
    if (pNode)
    {
        __declspec(align(16)) float afNode[4];
        afNode[0] = pNode[1];
        afNode[1] = pNode[2];
        afNode[2] = pNode[3];
        if (cChaseAgent_TryRetarget_821914C0(pThis, &vPos, afNode))
        {
            __declspec(align(16)) float afMove[4];
            afMove[0] = pNode[1];
            afMove[1] = pNode[2];
            afMove[2] = pNode[3];
            typedef void (*tMoveTo)(void*, float*, int, int);
            (*(tMoveTo**)pThis)[0x40 / 4](pThis, afMove, 1, 1);
            return true;
        }
    }
    return false;
}

extern char* sub_82A26720(void* pGraph, float* pPosition, int nA, int nB);  // retail 82A26720
extern void sub_8215FD00(int nObj, int nArg);  // retail 8215FD00

// retail 821915A8 - PROVISIONAL name: cChaseAgent: when the target node stops being usable, picks the graph node
// near the last known position (+0x70) and moves there; then records the target node on the brain.
bool cChaseAgent_UpdateNode_821915A8(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    typedef Fun_Runtime::Vec3 (*tGetPos)(char*);
    Fun_Runtime::Vec3 vPos = (*(tGetPos**)pEntity)[0xB8 / 4](pEntity);
    if (!sub_8215FEA0(*(char**)(pThis + 0x58), *(void**)(pThis + 0xA4), &vPos))
        return cChaseAgent_RetargetFromGraph_82191750(pThis);

    char* pBrain = *(char**)(pThis + 0x58);
    void* pObject = *(void**)(pThis + 0xA4);
    if (!(sub_8215FEA0(pBrain, pObject, &vPos) && sub_8215FEA0(pBrain, pObject, pThis + 0x70)))
    {
        __declspec(align(16)) float afLast[4];
        afLast[0] = *(float*)(pThis + 0x70);
        afLast[1] = *(float*)(pThis + 0x74);
        afLast[2] = *(float*)(pThis + 0x78);
        char* pNode = sub_82A26720(*(void**)(pThis + 0xA0), afLast, 0, 0);
        if (!pNode)
            return false;
        __declspec(align(16)) float afPos[4];
        afPos[0] = *(float*)(pNode + 4);
        afPos[1] = *(float*)(pNode + 8);
        afPos[2] = *(float*)(pNode + 0xC);
        pBrain = *(char**)(pThis + 0x58);
        pObject = *(void**)(pThis + 0xA4);
        if (!(sub_8215FEA0(pBrain, pObject, &vPos) && sub_8215FEA0(pBrain, pObject, afPos)))
            return false;
        if (pNode == *(char**)(pThis + 0xBC))
            return false;
        *(char**)(pThis + 0xBC) = pNode;
        __declspec(align(16)) float afMove[4];
        afMove[0] = *(float*)(pNode + 4);
        afMove[1] = *(float*)(pNode + 8);
        afMove[2] = *(float*)(pNode + 0xC);
        typedef void (*tMoveTo)(void*, float*, int, int);
        (*(tMoveTo**)pThis)[0x40 / 4](pThis, afMove, 1, 1);
    }
    sub_8215FD00(*(int*)(pThis + 0x58), *(int*)(pThis + 0xA0));
    return true;
}


// retail 82191230 - PROVISIONAL name: cChaseAgent: looks for a better target (current candidate, configured object, scored candidates, graph).
bool cChaseAgent_UpdateTarget_82191230(char* pThis)
{
    if (!pThis[0x9B] || !pThis[0xA8])
        return false;
    char* pAgent = *(char**)(pThis + 0x58);
    char* pFound = ((char*(*)(void*))(*(void***)pAgent)[0x34 / 4])(pAgent);
    if (pFound && *(int*)(pFound + 0x14) != 4)
    {
        char* pHandler = *(char**)(pThis + 0xC0);
        if (!((bool(*)(void*))(*(void***)pHandler)[0x10 / 4])(pHandler))
        {
            pHandler = *(char**)(pThis + 0xC0);
            ((void(*)(void*, void*))(*(void***)pHandler)[0x8 / 4])(pHandler, pFound);
        }
        return true;
    }
    pAgent = *(char**)(pThis + 0x58);
    float* pSource = (float*)(*(char**)(pAgent + 0x14) + 0x30);
    __declspec(align(16)) float afPos[4];
    afPos[0] = pSource[0];
    afPos[1] = pSource[1];
    afPos[2] = pSource[2];
    unsigned int nTries = *(unsigned int*)(pThis + 0xC8) + 1;
    *(unsigned int*)(pThis + 0xC8) = nTries;
    if (nTries >= 10)
    {
        *(unsigned int*)(pThis + 0xC8) = 0;
        return false;
    }
    void* pObject = *(void**)(*(char**)(pThis + 0x68) + 0x174);
    if (pObject && sub_8215FEA0(pAgent, pObject, afPos) && sub_8215FEA0(pAgent, pObject, pThis + 0x70))
        return true;
    if (cChaseAgent_TrySwitchTarget_821913E8(pThis, afPos, pThis + 0x70))
        return true;
    if (cChaseAgent_TryRetarget_821914C0(pThis, afPos, pThis + 0x70))
        return true;
    if (*(void**)(pThis + 0xA0) && *(void**)(pThis + 0xA4) && cChaseAgent_UpdateNode_821915A8(pThis))
        return true;
    return false;
}
