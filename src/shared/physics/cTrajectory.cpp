#include <math.h>
#include <string.h>
// cTrajectory.cpp - owner of the trajectory constructor at 82498170 (not yet modeled)

extern int* g_pAllocator_82D1AEE8;
extern void sub_82498170(char* pThis, int nArg, char* pSrc);
extern char g_Vtbl_82096E80[]; // base vtable (written then overwritten at +0x1C)
extern char g_Vtbl_820B804C[]; // cTrajectory primary vtable
extern char g_Vtbl_820B8068[]; // cTrajectory secondary vtable (+0x1C)
extern float g_f82C626C0;
extern void sub_8298C6C8(char* pThis, int nArg, int nZero);
extern void sub_8298B688(char* pObj);
extern void sub_8298B220(char* pObj);
extern void sub_8298C730(char* pThis);
void cTrajectory_Release_82498390(char* pThis);

// PROVISIONAL name: allocates a 0xC0-byte cTrajectory and constructs it from a source at +0x30
void cTrajectory_Create_82498DB0(char* pSrc, int** ppArg)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0xC0, 0x26);
    *(short*)(pBlock + 4) = 0xC0;
    sub_82498170(pBlock, **ppArg, pSrc + 0x30);
}

// retail 82498170: cTrajectory constructor. pObj is an optional owner (its +0x50 block supplies the start vector).
void sub_82498170(char* pThis, int nArg, char* pSrc)
{
    char* pObj = (char*)nArg;
    unsigned int* p = (unsigned int*)pThis;
    sub_8298C6C8(pThis, nArg, 0);
    p[7] = (unsigned int)g_Vtbl_82096E80;
    p[0] = (unsigned int)g_Vtbl_820B804C;
    p[7] = (unsigned int)g_Vtbl_820B8068;
    *(float*)&p[8] = g_f82C626C0;
    *(float*)&p[9] = g_f82C626C0;
    p[0xC] = ((unsigned int*)pSrc)[0];
    p[0xD] = ((unsigned int*)pSrc)[1];
    p[0xE] = ((unsigned int*)pSrc)[2];
    p[0xF] = 0x3F800000;
    p[0x10] = 0; p[0x11] = 0; p[0x12] = 0;
    p[0x14] = 0; p[0x15] = 0; p[0x16] = 0;
    p[0x18] = 0; p[0x19] = 0; p[0x1A] = 0;
    p[0x1C] = 0;
    p[0x20] = 0x3F800000; p[0x21] = 0; p[0x22] = 0;
    p[0x24] = 0; p[0x25] = 0x3F800000; p[0x26] = 0;
    p[0x28] = 0; p[0x29] = 0; p[0x2A] = 0x3F800000;
    p[0x2C] = 0; p[0x2D] = 0; p[0x2E] = 0;
    p[5] = (unsigned int)"cTrajectory";
    if (pObj)
    {
        sub_8298B688(pObj);
        sub_8298B220(pObj);
        char* pBlk = *(char**)(pObj + 0x50);
        unsigned int z = *(unsigned int*)(pBlk + 0x48);
        unsigned int y = *(unsigned int*)(pBlk + 0x44);
        unsigned int x = *(unsigned int*)(pBlk + 0x40);
        p[0x10] = x; p[0x12] = z; p[0x11] = y;
        p[0x2C] = x; p[0x2E] = z; p[0x2D] = y;
    }
}

// retail 82498328: cTrajectory destructor body (called from PoolDeletingDtor_824982B8).
void sub_82498328(char* pThis)
{
    unsigned int* p = (unsigned int*)pThis;
    p[0] = (unsigned int)g_Vtbl_820B804C;
    p[7] = (unsigned int)g_Vtbl_820B8068;
    if (p[6] != 0)
        cTrajectory_Release_82498390(pThis);
    p[7] = (unsigned int)g_Vtbl_82096E80;
    sub_8298C730(pThis);
}


// retail 82498E20: vtable 820B8068 slot 0 - when the field at this-0x14 is non-zero, forwards the sub-object at this-0x1C to 82498390 (PROVISIONAL name)
void cTrajectory_Slot0_82498E20(char* pThis)
{
    if (*(int*)(pThis - 0x14) == 0)
        return;
    cTrajectory_Release_82498390(pThis - 0x1C);
}

extern float g_f8207047C;     // retail 8207047C (0.5)
extern float g_f82071FE0;
extern float g_f820704AC;
extern float g_f82072F40;
extern float g_f820722DC;     // 0.0
extern float g_af820722CC[];  // [0] = 1.0
extern float g_af830987E0[];  // [5] = gravity
extern float g_af82C626B0[];  // [4] = 0.0

// retail 82498E38 - PROVISIONAL name: ballistic position at time t: pOut = pFrom + pVel * t + (0, g * t^2 * 0.5, 0)
void cTrajectory_PositionAtTime_82498E38(float* pOut, const float* pFrom, const float* pVel, float fT)
{
    float tmp[4];   // ORIGINAL BUG: tmp[3] is never initialised; it feeds lane w of the result
    tmp[0] = g_af82C626B0[4];
    tmp[2] = g_af82C626B0[4];
    tmp[1] = fT * fT * g_af830987E0[5] * g_f8207047C;
    for (int k = 0; k < 4; ++k)
        pOut[k] = pVel[k] * fT + tmp[k];
    for (int k = 0; k < 4; ++k)
        pOut[k] = pOut[k] + pFrom[k];
}

// retail 82498ED8 - PROVISIONAL name: true if a projectile of speed fSpeed launched from pFrom can reach pTo (the ballistic quadratic has a positive root)
bool cTrajectory_CanReach_82498ED8(const float* pFrom, const float* pTo, float fSpeed)
{
    float dx = pTo[0] - pFrom[0];
    float dy = pTo[1] - pFrom[1];
    float dz = pTo[2] - pFrom[2];
    if (dx == g_f820722DC && dy == g_f820722DC && dz == g_f820722DC)
        return false;
    float fG = g_af830987E0[5];
    float fL = dx * dx + dy * dy + dz * dz;
    float fA = fG * fG * g_f82071FE0;
    float fC = -(fG * dy) - fSpeed * fSpeed;
    float fDisc = fC * fC - fL * fA * g_f820704AC;
    if (fDisc < g_af82C626B0[4])
        return false;
    float fSq = sqrtf(fDisc);
    float fD = fA * g_f82072F40;
    if ((fSq - fC) / fD > g_af82C626B0[4])
        return true;
    if ((-fC - fSq) / fD > g_af82C626B0[4])
        return true;
    return false;
}

static void TrajNormalize3(float* p)
{
    float fLen = p[0] * p[0] + p[1] * p[1] + p[2] * p[2];
    if (fLen == 0.0f)
    {
        p[0] = p[1] = p[2] = p[3] = 0.0f;
        return;
    }
    float fInv = 1.0f / sqrtf(fLen);
    for (int k = 0; k < 4; ++k)
        p[k] = p[k] * fInv;
}

// retail 82498FB0 - PROVISIONAL name: solves the launch velocity (pOutVel) and flight time (*pOutTime) to hit pTo from pFrom at speed fSpeed;
// when no solution exists falls back to a flat/up-tilted direction scaled by fSpeed and time 0.
void cTrajectory_SolveLaunch_82498FB0(float* pOutVel, int nUnused, const float* pFrom, const float* pTo, float* pOutTime, float fSpeed)
{
    float d[4];
    for (int k = 0; k < 4; ++k)
        d[k] = pTo[k] - pFrom[k];
    float fZero = g_f820722DC;
    pOutVel[0] = fZero;
    pOutVel[1] = fZero;
    pOutVel[2] = fZero;
    bool bNonZero = false;
    bool bFound = false;
    float fBest = 0.0f;   // ORIGINAL BUG: left uninitialised when neither root is positive
    if (!(d[0] == fZero && d[1] == fZero && d[2] == fZero))
    {
        bNonZero = true;
        float fG = g_af830987E0[5];
        float fL = d[0] * d[0] + d[2] * d[2] + d[1] * d[1];
        float fA = fG * fG * g_f82071FE0;
        float fC = -(fG * d[1]) - fSpeed * fSpeed;
        float fDisc = fC * fC - fL * fA * g_f820704AC;
        if (!(fDisc < g_af82C626B0[4]))
        {
            float fSq = sqrtf(fDisc);
            float fD = fA * g_f82072F40;
            float t1 = (fSq - fC) / fD;
            float t2 = (-fC - fSq) / fD;
            if (t1 > g_af82C626B0[4])
            {
                bFound = true;
                fBest = t1;
                if (t2 > g_af82C626B0[4] && !(t1 < t2))
                    fBest = t2;
            }
            else if (t2 > g_af82C626B0[4])
            {
                bFound = true;
                fBest = t2;
            }
        }
    }
    if (bFound)
    {
        float fT = sqrtf(fBest);
        *pOutTime = fT;
        float fInv = g_af820722CC[0] / fT;
        float fHalfG = fT * g_af830987E0[5] * g_f8207047C;
        pOutVel[0] = fInv * d[0];
        pOutVel[2] = fInv * d[2];
        pOutVel[1] = fInv * d[1] - fHalfG;
        return;
    }
    pOutVel[0] = d[0];
    pOutVel[1] = d[1];
    pOutVel[2] = d[2];
    pOutVel[3] = d[3];
    pOutVel[1] = fZero;
    if (bNonZero)
    {
        TrajNormalize3(pOutVel);
        pOutVel[1] = g_af820722CC[0];
        TrajNormalize3(pOutVel);
    }
    else
        pOutVel[1] = g_af820722CC[0];
    *pOutTime = fZero;
    for (int k = 0; k < 4; ++k)
        pOutVel[k] = pOutVel[k] * fSpeed;
}

extern int g_n8309820C;
extern int g_n82E523F0;
extern int g_n8306BBFC;
extern int g_n830A33AC;
extern int g_n82DE3EEC;
extern long long* sub_8213BD00(long long* pOut, void* pObj, int nArg);
extern void sub_8298B348(char* pOwner, char* pItem);
extern void sub_82986278(int nWorld, char* pObj);

static bool TrajIsA(char* pObj, int nType)
{
    char* p = pObj + 0x34;
    return (*(unsigned char(**)(char*, int))(*(char**)p + 4))(p, nType) != 0;
}

static char* TrajVcall23C(char* pObj)
{
    return (*(char*(**)(char*))(*(char**)pObj + 0x23C))(pObj);
}

// retail 82498390 - PROVISIONAL name: detaches the trajectory from its owner (called from the destructor body and vtable slot 0)
void cTrajectory_Release_82498390(char* pThis)
{
    long long nId;
    char* pObj = (char*)(int)*sub_8213BD00(&nId, *(char**)(pThis + 0x18), 0);
    if (pObj != 0 && !TrajIsA(pObj, g_n8309820C))
        pObj = 0;
    bool bSkip = false;
    if (*(int*)(pThis + 8) != 0)
    {
        if (pObj == 0)
            bSkip = true;
        else if (!TrajIsA(pObj, g_n82E523F0))
        {
            int n = (*(int(**)(char*))(*(char**)pObj + 0x2C0))(pObj);
            int m = (*(int(**)(char*))(*(char**)pObj + 0x2BC))(pObj);
            (*(void(**)(char*, int, int, int))(*(char**)pObj + 0x28C))(pObj, (m & 0xFF) | (n << 16), 1, 1);
        }
    }
    if (!bSkip && pObj != 0 && !TrajIsA(pObj, g_n8306BBFC))
    {
        char* pA = TrajVcall23C(pObj);
        if (pA != 0)
        {
            char* pB = TrajVcall23C(pObj);
            if (TrajIsA(pB, g_n830A33AC))
            {
                char* pC = TrajVcall23C(pObj);
                if (pC != 0)
                {
                    float vPos[4];
                    cTrajectory_PositionAtTime_82498E38(vPos, (float*)(pThis + 0x40), (float*)(pThis + 0x30), g_f820722DC);
                    float vTmp[4];
                    char* pSub = pObj + 0x20;
                    float* pRet = (*(float*(**)(float*, char*))(*(char**)pSub + 0xC))(vTmp, pSub);
                    float dx = pRet[0] - vPos[0];
                    float dy = pRet[1] - vPos[1];
                    float dz = pRet[2] - vPos[2];
                    float fDist = sqrtf(dx * dx + dy * dy + dz * dz);
                    float* pMax = (float*)(pC + 0xB20 + 0x624);
                    if (fDist > *pMax)
                        *pMax = fDist;
                }
            }
        }
    }
    char* pOwner = *(char**)(pThis + 0x18);
    char* pArr = pOwner + 0x94;
    for (int i = 0; i < *(int*)(pArr + 4); ++i)
    {
        if (*(char**)(*(char**)pArr + i * 4) == pThis + 0x1C)
            sub_8298B348(pOwner, pThis + 0x1C);
    }
    if (*(int*)(pThis + 8) != 0)
        sub_82986278(g_n82DE3EEC, pThis);
}

extern float g_f82072204;
void cTrajectory_ContactResponse_824993F0(char* pRes, char* pHitRes, float* pPos, float* pNormal);
void cTrajectory_BuildImpact_824991B8(char* pObj, char* pHitObj, float* pPos);
extern float g_af82BAE734[];
extern void sub_82989CC8(char* pItem, float* pPos);
extern int TtcRayCast_CastSegment_82494600(const float* pFrom, const float* pTo, int nIgnore, int* pOut, int nOwner, int nUnused, int nArg9);

static void TrajCopy4(float* d, const float* s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; }

// retail 82498600 - PROVISIONAL name: per-frame step. Advances the flight time by pArg[2], moves the owner object (this+0x18 handle) along the ballistic
// path and handles the collision with the first thing the segment hits.
void cTrajectory_Update_82498600(char* pThis, float* pArg)
{
    long long nId;
    char* pObj = (char*)(int)*sub_8213BD00(&nId, *(char**)(pThis + 0x18), 0);
    if (pObj == 0)
        return;
    float fZero = g_f820722DC;
    *(float*)(pThis + 0x20) = pArg[2] + *(float*)(pThis + 0x20);
    float vPos[4];
    cTrajectory_PositionAtTime_82498E38(vPos, (float*)(pThis + 0x40), (float*)(pThis + 0x30), *(float*)(pThis + 0x20));
    char* pSub = pObj + 0x20;
    if (TrajIsA(pObj, g_n82E523F0))
    {
        float vTmp[4];
        float* pCur = (*(float*(**)(float*, char*))(*(char**)pSub + 0xC))(vTmp, pSub);
        char* pOwner = *(char**)(pObj + 0x934);
        float vDelta[4];
        for (int k = 0; k < 4; ++k)
            vDelta[k] = vPos[k] - pCur[k];
        float v90[4] = { vPos[0], vPos[1], vPos[2], fZero };
        int nSlot = (*(int(**)(char*))(*(char**)pObj + 0x2DC))(pObj);
        if (nSlot > 0)
        {
            cTrajectory_Release_82498390(pThis);
            return;
        }
        char* pList = *(char**)(pOwner + 0x18);
        sub_82989CC8(pList ? *(char**)*(char**)(pList + 8) : 0, v90);
        float dx = vDelta[0], dy = vDelta[1], dz = vDelta[2];
        for (unsigned short i = 1; i < 0xD; ++i)
        {
            char* pItem = 0;
            pList = *(char**)(pOwner + 0x18);
            if (pList != 0 && i < 0xD)
                pItem = *(char**)(*(char**)(pList + 8) + i * 4);
            float vA[4], vB[4], vHit[4];
            vB[0] = vB[1] = vB[2] = fZero;
            char* pItemPos = *(char**)(pItem + 0x50);
            vA[0] = *(float*)(pItemPos + 0x40);
            vA[1] = *(float*)(pItemPos + 0x44);
            vA[2] = *(float*)(pItemPos + 0x48);
            vA[3] = fZero;
            for (int k = 0; k < 4; ++k)
                vDelta[k] = vA[k] + vDelta[k];
            TrajCopy4(vB, vDelta);
            char* pQ = (*(char*(**)(char*))(*(char**)pObj + 0x218))(pObj);
            int nOwnerId = 0;
            if (pQ != 0)
                nOwnerId = (int)(*(char*(**)(char*))(*(char**)pQ + 0x1A0))(pQ);
            int hit[16];
            if (TtcRayCast_CastSegment_82494600(vA, vB, 0x217EFF57, hit, nOwnerId, (int)pObj, 0))
            {
                cTrajectory_Release_82498390(pThis);
                return;
            }
            float* pP = (float*)(*(char**)(pItem + 0x50) + 0x40);
            vHit[0] = pP[0] + dx;
            vHit[1] = pP[1] + dy;
            vHit[2] = pP[2] + dz;
            vHit[3] = pP[3];
            sub_82989CC8(pItem, vHit);
        }
        return;
    }
    float vTmp[4];
    char* pQ = (*(char*(**)(char*))(*(char**)pObj + 0x218))(pObj);
    int nOwnerId = 0;
    if (pQ != 0)
        nOwnerId = (int)(*(char*(**)(char*))(*(char**)pQ + 0x1A0))(pQ);
    float* pFromP = (*(float*(**)(float*, char*))(*(char**)pObj + 0xB8))(vTmp, pObj);
    int hit[16];
    memset(hit, 0, sizeof(hit));
    if (!TtcRayCast_CastSegment_82494600(pFromP, vPos, 0x2178F857, hit, nOwnerId, (int)pObj, 0))
    {
        float* pCur = (*(float*(**)(float*, char*))(*(char**)pObj + 0xB8))(vTmp, pObj);
        float vVel[4];
        for (int k = 0; k < 4; ++k)
            vVel[k] = (vPos[k] - pCur[k]) * pArg[3];
        (*(void(**)(char*, float*))(*(char**)pObj + 0x174))(pObj, vVel);
        (*(void(**)(char*, char*))(*(char**)pObj + 0x17C))(pObj, pThis + 0x60);
        return;
    }
    char* pHitObj = (char*)hit[0];
    bool bSkip = false;
    if (TrajIsA(pHitObj, g_n82E523F0) && (*(unsigned char*)(pHitObj + 0x234D) & 0x80) == 0)
        bSkip = true;
    float* pCur = (*(float*(**)(float*, char*))(*(char**)pObj + 0xB8))(vTmp, pObj);
    float vD[4];
    for (int k = 0; k < 4; ++k)
        vD[k] = (vPos[k] - pCur[k]) * pArg[3];
    float* pN = (float*)(hit + 4);
    float fDot = pN[0] * vD[0] + pN[1] * vD[1] + pN[2] * vD[2];
    float fK = -fDot * g_f82072204;
    float vNew[4];
    for (int k = 0; k < 4; ++k)
        vNew[k] = pN[k] * fK + vD[k];
    if (!bSkip)
    {
        (*(void(**)(char*, float*))(*(char**)pObj + 0x174))(pObj, vNew);
        (*(void(**)(char*, char*))(*(char**)pObj + 0x17C))(pObj, pThis + 0x60);
    }
    float fFrac = *(float*)(hit + 8);
    pCur = (*(float*(**)(float*, char*))(*(char**)pObj + 0xB8))(vTmp, pObj);
    float vLerp[4];
    for (int k = 0; k < 4; ++k)
        vLerp[k] = vPos[k] * fFrac + pCur[k] * (g_af82BAE734[5] - fFrac);
    float vB0[4] = { fZero, fZero, fZero, fZero };
    float vC0[4] = { fZero, fZero, fZero, fZero };
    if (TrajIsA(pHitObj, g_n82E523F0))
    {
        if (!bSkip)
        {
            vC0[0] = pN[0]; vC0[1] = pN[1]; vC0[2] = pN[2]; vC0[3] = fZero;
            vB0[0] = vLerp[0]; vB0[1] = vLerp[1]; vB0[2] = vLerp[2]; vB0[3] = fZero;
            if ((*(char*(**)(char*))(*(char**)pObj + 0x260))(pObj) != 0)
                cTrajectory_BuildImpact_824991B8(pObj, pHitObj, vB0);
        }
    }
    else
    {
        vC0[0] = pN[0]; vC0[1] = pN[1]; vC0[2] = pN[2]; vC0[3] = fZero;
        vB0[0] = vLerp[0]; vB0[1] = vLerp[1]; vB0[2] = vLerp[2]; vB0[3] = fZero;
        char* pHitRes = (*(char*(**)(char*))(*(char**)pHitObj + 0x260))(pHitObj);
        char* pRes = (*(char*(**)(char*))(*(char**)pObj + 0x260))(pObj);
        if (pRes != 0)
            cTrajectory_ContactResponse_824993F0(pRes, pHitRes, vB0, vC0);
    }
    cTrajectory_Release_82498390(pThis);
    float vE0[4], vD0[4];
    TrajCopy4(vE0, vC0);
    TrajCopy4(vD0, vB0);
    vE0[3] = fFrac;
    (*(void(**)(char*, char*, float*))(*(char**)pObj + 0x22C))(pObj, pHitObj, vD0);
}

extern float g_f820722CC_m16C0;
extern float g_f820722CC_m1EA4;
extern float sub_822ACE90(char* p);
extern void sub_82317E18(char* pOut, int a4, int a5, int a6, float* pC, float* pB, float* pA, int a10, int s0, int s1, int s2, int s3, int s4, unsigned char b5, signed char b6, float f1, float f2);

// retail 824991B8 - PROVISIONAL name: builds an impact descriptor for pObj hitting pHitObj at pPos and hands it to pHitObj vslot 0x114
void cTrajectory_BuildImpact_824991B8(char* pObj, char* pHitObj, float* pPos)
{
    char** pVt = *(char***)pObj;
    bool bFlag = ((unsigned char(*)(char*))pVt[0x250 / 4])(pObj) != 0;
    int nRes0;
    int nRes1;
    if (bFlag)
    {
        nRes0 = ((int(*)(char*))(*(char***)pObj)[0x244 / 4])(pObj);
        nRes1 = ((int(*)(char*))(*(char***)pObj)[0x240 / 4])(pObj);
    }
    else
    {
        nRes0 = ((int(*)(char*))pVt[0x248 / 4])(pObj);
        nRes1 = ((int(*)(char*))(*(char***)pObj)[0x23C / 4])(pObj);
    }
    unsigned char bVal = (unsigned char)nRes0;
    int nOwner = nRes1;
    char* pSub = ((char*(*)(char*))(*(char***)pObj)[0x260 / 4])(pObj);
    float* pV = (float*)(*(char**)(pSub + 0x50) + 0xD0);
    float fLen = sqrtf(pV[0] * pV[0] + pV[1] * pV[1] + pV[2] * pV[2]);
    ((void(*)(char*))(*(char***)pObj)[0x16C / 4])(pObj);
    float fMass = sub_822ACE90(pHitObj + 0x540);
    float vC0[4] = { pPos[0], pPos[1], pPos[2], 0 };
    float fScaled = fLen * (fMass * g_f820722CC_m16C0);
    float fOne = g_af820722CC[0];
    float fZero = g_f820722DC;
    float vB0[4] = { fZero, fOne, fZero, 0 };
    float fSpeed = ((float(*)(char*))(*(char***)pObj)[0x2A4 / 4])(pObj);
    if (fSpeed > g_f820722CC_m1EA4)
    {
        float* pDir = ((float*(*)(char*))(*(char***)pObj)[0xBC / 4])(pObj);
        float fInv = fOne / fSpeed;
        for (int k = 0; k < 4; ++k)
            vB0[k] = pDir[k] * fInv;
    }
    float vA0[4] = { fZero, fZero, fZero, 0 };
    char Desc[0x40];
    sub_82317E18(Desc, 3, nOwner, (int)pObj, vC0, vB0, vA0, 1, 3, 2, -1, 0, bVal, 1, -1, fScaled, fSpeed);
    ((void(*)(char*, char*))(*(char***)pHitObj)[0x114 / 4])(pHitObj, Desc);
}

extern float g_f820ED650;
extern float g_f820722DC_m1E6C;
extern float g_f82BAA0E4;
extern float sub_823476D0(char* p);

// retail 824993F0 - PROVISIONAL name: contact response between two objects; applies an impulse along pNormal and sends each object an impact descriptor
void cTrajectory_ContactResponse_824993F0(char* pRes, char* pHitRes, float* pPos, float* pNormal)
{
    if (pHitRes == 0)
        return;
    float fAbs = fabsf(sub_823476D0(pRes));
    float fZ = g_f820ED650;
    float vImp[4];
    float fNeg = -fAbs;
    vImp[0] = pNormal[0] * fNeg;
    vImp[1] = pNormal[1] * fNeg;
    vImp[2] = pNormal[2] * fNeg;
    vImp[3] = pNormal[3] * fNeg;
    sub_8298B220(pHitRes);
    char* pBody = *(char**)(pHitRes + 0x50);
    ((void(*)(char*, float*, float*))(*(char***)pBody)[0x60 / 4])(pBody, vImp, pPos);
    if (fAbs < g_f820722DC_m1E6C)
        return;
    fAbs = fAbs * g_f82BAA0E4;
    long long nA, nB;
    char* pObjA = (char*)(int)*sub_8213BD00(&nA, pRes, 0);
    char* pObjB = (char*)(int)*sub_8213BD00(&nB, pHitRes, 0);
    float vP[4] = { pPos[0], pPos[1], pPos[2], 0 };
    float vN[4] = { pNormal[0], pNormal[1], pNormal[2], 0 };
    float fZero = g_f820722DC;
    char Desc[0x80];
    sub_82317E18(Desc, 0, 0, (int)pObjB, vP, vN, vN, 0, 3, 0, -1, 0, 0, 1, -1, fAbs, fZero);
    ((void(*)(char*, char*))(*(char***)pObjA)[0x114 / 4])(pObjA, Desc);
    sub_82317E18(Desc, 0, 0, (int)pObjA, vP, vN, vN, 0, 3, 0, -1, 0, 0, 1, -1, fAbs, fZero);
    ((void(*)(char*, char*))(*(char***)pObjB)[0x114 / 4])(pObjB, Desc);
}
