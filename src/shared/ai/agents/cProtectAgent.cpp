// cProtectAgent (evidenced by the RetName string "ProtectAgent"; agent base unmodelled)

#include <xtl.h>
#include <xboxmath.h>
#include <ppcintrinsics.h>

namespace Fun_Runtime { struct Vec3; }

extern char* AI_cMoveAgentSub2_Hash_821924A0(char* pThis);
extern bool AI_cMoveAgent_IsWithinRadius_82191BF8(char* pThis, const Fun_Runtime::Vec3* pPos);
extern void sub_82192660(char* pThis);                                        // retail 82192660
extern void* sub_82A13D68();                                                  // retail 82A13D68 (singleton accessor)
extern bool sub_82178CA8(void* pMgr, int nKey, int nId);                      // retail 82178CA8
extern void sub_82A13468(void* pMgr, int nKey, int nId);                      // retail 82A13468
extern __vector4* sub_82199FB8(__vector4* pOut, char* pThis);                 // retail 82199FB8
extern float* sub_821C4E78(void* pMgr, const __vector4* pPos, float fRadius); // retail 821C4E78
extern char* g_pUnknown82DE2368;

// retail 82199D90 (no .pdata): RetName virtual of cProtectAgent (PROVISIONAL free-function form)
const char* cProtectAgent_RetName_82199D90(void* pThis)
{
    return "ProtectAgent";
}

// retail 82199E88: vtable 8207E000 slot 3 - state hash: the base accumulate, then the floats at +0xF0/+0x100/+0x104/+0x108
// and the target's checksum (or the next sequence number at +0x48) (PROVISIONAL name)
void cProtectAgent_Slot3_82199E88(char* pThis)
{
    AI_cMoveAgentSub2_Hash_821924A0(pThis);
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    *pSum = *(float*)(pThis + 0xF0) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x100) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x104) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x108) + *pSum;
    *pCount = *pCount + 1;

    char* pRef = *(char**)(pThis + 0x11C);
    if (pRef != 0 && pRef - 0x20 != 0)
    {
        char* pTarget = *(char**)(pThis + 0x11C);
        char* pSub = (pTarget != 0 ? pTarget - 0x20 : 0) + 0x18;
        typedef int (*tFn)(void*);
        int nValue = (*(tFn**)pSub)[1](pSub);
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)nValue + *pSum;
    }
    else
    {
        *pCount = *pCount + 1;
        short nNext = (short)(*(unsigned short*)(pThis + 0x48) - 1);
        *(short*)(pThis + 0x48) = nNext;
        *pSum = (double)(__int64)nNext + *pSum;
    }
}

// retail 82199FB8: the point +0xF0 away from this+0x100 towards the last listed entity (PROVISIONAL name)
__vector4* sub_82199FB8(__vector4* pOut, char* pThis)
{
    char* pList = *(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x994;
    void* pEntity = 0;
    int* pBegin = *(int**)(pList + 0x18);
    if (pBegin != 0)
    {
        int* pEnd = *(int**)(pList + 0x1C);
        if ((pEnd - pBegin) != 0)
        {
            pEntity = (void*)pEnd[-1];
        }
    }

    // ORIGINAL BUG: an empty list leaves pEntity null and it is dereferenced anyway
    typedef __vector4* (*tPos)(__vector4*, void*);
    __vector4 vBuf;
    XMVECTOR vTarget = *(*(tPos**)pEntity)[12](&vBuf, pEntity);
    XMVECTOR vHome = *(XMVECTOR*)(pThis + 0x100);
    XMVECTOR vDir = XMVector3Normalize(XMVectorSubtract(vTarget, vHome));
    XMVECTOR vResult = XMVectorAdd(vHome, XMVectorMultiply(vDir, XMVectorReplicate(*(float*)(pThis + 0xF0))));
    *(XMVECTOR*)pOut = vResult;
    return pOut;
}

// retail 8219A0D0: vtable 8207E000 slot 7 (PROVISIONAL name)
void cProtectAgent_Slot7_8219A0D0(char* pThis)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);

    char* pRef = *(char**)(pThis + 0x11C);
    if (pRef != 0 && pRef - 0x20 != 0)
    {
        char* pTarget = *(char**)(pThis + 0x11C);
        char* pObj = pTarget != 0 ? pTarget - 0x20 : 0;
        typedef __vector4* (*tPos)(__vector4*, void*);
        __vector4 vBuf;
        *(__vector4*)(pThis + 0x100) = *(*(tPos**)pObj)[46](&vBuf, pObj);
    }

    char* pList = pBrain + 0x994;
    int* pBegin = *(int**)(pList + 0x18);
    if (pBegin != 0)
    {
        int* pEnd = *(int**)(pList + 0x1C);
        if ((pEnd - pBegin) != 0 && pEnd[-1] != 0)
        {
            void* pMgr = sub_82A13D68();
            if (sub_82178CA8(pMgr, *(int*)(g_pUnknown82DE2368 + 0x220), *(int*)(pBrain + 0x9D4)))
            {
                __declspec(align(16)) float vPos[4];
                __declspec(align(16)) float vFound[4];
                bool bHave;
                vPos[0] = 0.0f;
                vPos[1] = 0.0f;
                vPos[2] = 0.0f;
                char* pRef2 = *(char**)(pThis + 0x11C);
                if (pRef2 != 0 && pRef2 - 0x20 != 0)
                {
                    __vector4 vTmp;
                    *(__vector4*)vPos = *sub_82199FB8(&vTmp, pThis);
                    float* p = sub_821C4E78(*(void**)(g_pUnknown82DE2368 + 0x158), (__vector4*)vPos,
                                            *(float*)(*(char**)(pThis + 0x68) + 0x40));
                    if (p != 0)
                    {
                        vFound[0] = p[1];
                        vFound[1] = p[2];
                        vFound[2] = p[3];
                        *(__vector4*)vPos = *(__vector4*)vFound;
                        bHave = true;
                    }
                    else
                    {
                        bHave = false;
                    }
                }
                else
                {
                    *(__vector4*)vPos = *(__vector4*)(pThis + 0x100);
                    bHave = true;
                }
                if (bHave)
                {
                    if (AI_cMoveAgent_IsWithinRadius_82191BF8(pThis, (const Fun_Runtime::Vec3*)vPos))
                    {
                        pThis[0xEC] = 1;
                    }
                    else
                    {
                        pThis[0xEC] = 0;
                        typedef void (*tMove)(char*, const float*, int, int);
                        (*(tMove**)pThis)[16](pThis, vPos, 0, 0);
                    }
                }
            }
            sub_82A13468(pMgr, *(int*)(g_pUnknown82DE2368 + 0x220), *(int*)(pBrain + 0x9D4));
        }
    }

    sub_82192660(pThis);
}
