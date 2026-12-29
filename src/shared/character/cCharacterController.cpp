// z:\rtw\depts\prog\libraries\shared\character\ccharactercontroller.cpp (path from the string at retail 822A8FA0)
// The class is not modelled yet: members are reached by raw offset (PROVISIONAL names).
#include <xtl.h>
#include <xboxmath.h>
#include <string.h>
#include <math.h>
#include "fundamental/Vector.h"
#include "character/cCharacterController.h"

extern Fun_Runtime::Vec3 g_vUnknown8306F4A0; // retail 8306F4A0 PROVISIONAL name

extern void sub_822A7970(char* pDst, char* pSrc);  // retail 822A7970
extern void sub_82297D10(void* pSub);  // retail 82297D10

extern void sub_822A8BC8(void* pThis, int nFlag); // retail 822A8BC8 (base dtor body)
extern void sub_82987B38(void* pObj);             // retail 82987B38 (releases a member object)
extern char g_vtbl_8207B734[];                    // retail 8207B734 (empty list-node vtable)
extern char g_vtbl_820E5958[];                    // retail 820E5958 (pooled-object vtable)

// retail 822A7810 (PROVISIONAL name): controller dtor body - base dtor, releases the +0x3E0/+0x3E4 members, unlinks the +0x1C0 list node.
void sub_822A7810(char* p)
{
    sub_822A8BC8(p, 1);
    sub_82987B38(*(void**)(p + 0x3E0));
    sub_82987B38(*(void**)(p + 0x3E4));
    *(void**)(p + 0x1C0) = g_vtbl_8207B734;
    if (*(int*)(p + 0x1CC) != 0)
    {
        *(int*)(*(int*)(p + 0x1C8) + 4) = *(int*)(p + 0x1C4);
        *(int*)(*(int*)(p + 0x1C4) + 8) = *(int*)(p + 0x1C8);
    }
    *(void**)(p + 0x1C0) = g_vtbl_820E5958;
}

// retail 822A7890 (PROVISIONAL name): resets the controller state, storing the two arguments at +0x200/+0x204.
void sub_822A7890(char* p, int nUnused, int nA, int nB)
{
    sub_822A7970(p + 0x150, (char*)nUnused); // r4 passes straight through as the copy source
    *(int*)(p + 0x200) = nA;
    *(int*)(p + 0x204) = nB;
    sub_82297D10(p + 0x150);
    *(unsigned char*)(p + 0x3EA) |= 6;
    *(unsigned char*)(p + 0x3EB) &= 0xE7;
    *(Fun_Runtime::Vec3*)((int)(p + 0x2B0) & ~0xF) = g_vUnknown8306F4A0;
    *(Fun_Runtime::Vec3*)((int)(p + 0x2C0) & ~0xF) = g_vUnknown8306F4A0;
    *(Fun_Runtime::Vec3*)((int)(p + 0x2D0) & ~0xF) = g_vUnknown8306F4A0;
    *(int*)(p + 0x2E0) = 0;
    *(int*)(p + 0x2E4) = 0;
    *(int*)(p + 0x2E8) = 0;
    *(int*)(p + 0x208) = 0;
    *(int*)(p + 0x20C) = 0;
    *(int*)(p + 0x2EC) = 0;
    *(unsigned char*)(p + 0x3E8) = 0;
    *(unsigned char*)(p + 0x71) = 1;
    *(unsigned char*)(p + 0x3EA) = (*(unsigned char*)(p + 0x3EA) & 6) | 8;
    *(unsigned char*)(p + 0x3EB) &= 0x1F;
    *(unsigned char*)(p + 0x70) = 0;
    *(unsigned char*)(p + 0x2F0) = 0;
    *(unsigned char*)(p + 0x3E9) &= 0x50;
}

// retail 822A9DA8 (PROVISIONAL name): initialises the controller's vector members to zero / the zero vector.
void sub_822A9DA8(char* p)
{
    const Fun_Runtime::Vec3 vZero = g_vZero8306F480;
    *(Fun_Runtime::Vec3*)((int)(p + 0x210) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x220) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x240) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x230) & ~0xF) = vZero;
    *(Fun_Runtime::Vec3*)((int)(p + 0x250) & ~0xF) = vZero;
    float* pZ = (float*)((int)(p + 0x160) & ~0xF);
    pZ[0] = pZ[1] = pZ[2] = pZ[3] = 0.0f;
    *(int*)(p + 0x260) = 0;
    *(Fun_Runtime::Vec3*)((int)(p + 0x270) & ~0xF) = vZero;
    *(int*)(p + 0x264) = 0;
    *(unsigned char*)(p + 0x82) = 0;
    *(unsigned char*)(p + 0x81) = 0;
    pZ = (float*)((int)(p + 0x90) & ~0xF);
    pZ[0] = pZ[1] = pZ[2] = pZ[3] = 0.0f;
    pZ = (float*)((int)(p + 0xA0) & ~0xF);
    pZ[0] = pZ[1] = pZ[2] = pZ[3] = 0.0f;
    *(unsigned char*)(p + 0x3EB) |= 8;
    *(Fun_Runtime::Vec3*)((int)(p + 0x280) & ~0xF) = vZero;
    *(int*)(p + 0x290) = 0;
}

extern float g_f8206F394; // retail 8206F394

// retail 822ABD00 (PROVISIONAL name): speed limit selected by the +0x3EB mode bits (bit 7 = fast, bit 6 = medium, else base).
float sub_822ABD00(char* p)
{
    unsigned char fl = *(unsigned char*)(p + 0x3EB);
    if ((fl & 0x80) != 0)
        return *(float*)(p + 0x198);
    if ((fl & 0x40) != 0)
        return *(float*)(p + 0x190);
    return *(float*)(p + 0x18C);
}

// retail 822ABD38 (PROVISIONAL name): companion of sub_822ABD00 for the +0x194/+0x1A0 limits.
float sub_822ABD38(char* p)
{
    unsigned char fl = *(unsigned char*)(p + 0x3EB);
    if ((fl & 0x80) != 0)
        return *(float*)(p + 0x1A0);
    if ((fl & 0x40) != 0)
        return g_f8206F394;
    return *(float*)(p + 0x194);
}

// retail 822A7970 (PROVISIONAL name; called from 822A7890/822A7A98): copies the 0xB0-byte state block pSrc into p, relinking the
// intrusive list node at +0x70 (+0x7C = list head link) from the old list to the source's list.
void sub_822A7970(char* p, char* pSrc)
{
    memcpy(p, pSrc, 0x30);
    for (int i = 0x30; i <= 0x58; i += 4)
        *(float*)(p + i) = *(float*)(pSrc + i);
    *(unsigned char*)(p + 0x5C) = *(unsigned char*)(pSrc + 0x5C);
    *(unsigned char*)(p + 0x5D) = *(unsigned char*)(pSrc + 0x5D);
    memcpy(p + 0x60, pSrc + 0x60, 0x10);
    char* pNode = p + 0x70;
    if (*(int*)(pNode + 0xC) != 0)
    {
        int nPrev = *(int*)(pNode + 4);
        int nNext = *(int*)(pNode + 8);
        *(int*)(nNext + 4) = nPrev;
        nPrev = *(int*)(pNode + 4);
        nNext = *(int*)(pNode + 8);
        *(int*)(nPrev + 8) = nNext;
    }
    int nHead = *(int*)(pSrc + 0x7C);
    *(int*)(pNode + 0xC) = nHead;
    if (nHead != 0)
    {
        int nLink = nHead + 4;
        *(int*)(pNode + 8) = nLink;
        *(int*)(pNode + 4) = *(int*)(nLink + 4);
        *(int*)(nLink + 4) = (int)pNode;
        *(int*)(*(int*)(pNode + 4) + 8) = (int)pNode;
    }
    memcpy(p + 0x80, pSrc + 0x80, 0x30);
}

extern void sub_829D3FC8(void* pA, void* pB);   // retail 829D3FC8
extern void* sub_829D3590(void* pObj);          // retail 829D3590
extern void sub_82981F68(int nMgr, void* pObj); // retail 82981F68
extern int g_n82DE3EEC;                         // retail 82DE3EEC

// retail 822A8BC8 (PROVISIONAL name; also called as the dtor body): releases the active sub-objects (+0x294/+0x2A0/+0x2A4), clears
// the active flag (+0x3E9 bit 6) and, when bUnlink is set, unlinks the +0x1C0 list node.
void sub_822A8BC8(void* pThis, int bUnlink)
{
    char* p = (char*)pThis;
    if ((*(unsigned char*)(p + 0x3E9) & 0x40) == 0)
        return;
    if ((*(unsigned char*)(*(char**)(p + 0x200) + 0x234D) & 0x80) == 0)
    {
        sub_829D3FC8(*(void**)(p + 0x294), *(void**)(p + 0x2A0));
        void* pObj = *(void**)(p + 0x2A0);
        if (pObj != 0)
        {
            ((void (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
            *(int*)(p + 0x2A0) = 0;
        }
    }
    int nMgr = g_n82DE3EEC;
    sub_82981F68(nMgr, sub_829D3590(*(void**)(p + 0x294)));
    char* pRef = *(char**)(p + 0x2A4);
    if (*(unsigned short*)(pRef + 4) != 0)
    {
        short n = (short)(*(unsigned short*)(pRef + 6) - 1);
        *(short*)(pRef + 6) = n;
        if (n == 0)
            ((void (*)(void*, int))(*(void***)pRef)[0])(pRef, 1);
    }
    pRef = *(char**)(p + 0x294);
    if (*(unsigned short*)(pRef + 4) != 0)
    {
        short n = (short)(*(unsigned short*)(pRef + 6) - 1);
        *(short*)(pRef + 6) = n;
        if (n == 0)
            ((void (*)(void*, int))(*(void***)pRef)[0])(pRef, 1);
    }
    *(int*)(p + 0x294) = 0;
    *(int*)(p + 0x29C) = 0;
    *(int*)(p + 0x2A4) = 0;
    *(int*)(p + 0x298) = 0;
    *(unsigned char*)(p + 0x3E9) &= 0xBF;
    if ((unsigned char)bUnlink != 0)
    {
        char* pN = p + 0x1C0;
        if (*(int*)(pN + 0xC) != 0)
        {
            *(int*)(*(int*)(pN + 8) + 4) = *(int*)(pN + 4);
            *(int*)(*(int*)(pN + 4) + 8) = *(int*)(pN + 8);
        }
        *(int*)(pN + 0xC) = 0;
    }
    sub_82981F68(nMgr, *(void**)(p + 0x3E0));
}

extern int g_n8309E218; // retail 8309E218 (trait pointer)
extern int g_n830ACC20; // retail 830ACC20 (trait pointer)

// retail 822A9C70 (PROVISIONAL name): true when the object linked at +0x1CC is moving fast enough and is of one of two trait types.
bool sub_822A9C70(char* p)
{
    int nLink = *(int*)(p + 0x1CC);
    if (nLink == 0)
        return false;
    char* pObj = (char*)(nLink - 0x20);
    float f = ((float (*)(void*))(*(void***)pObj)[0x16C / 4])(pObj);
    if (f < *(float*)((char*)&g_f8206F394 + 0x2A9C))
        return false;
    float f2 = ((float (*)(void*))(*(void***)pObj)[0x2A4 / 4])(pObj);
    if (!(f2 > g_f8206F394))
        return false;
    if (((char (*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, g_n8309E218) != 0)
        return true;
    return ((char (*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, g_n830ACC20) != 0;
}

extern void sub_829D3560(void* pObj, void* pArg); // retail 829D3560
extern float g_f820722DC; // retail 820722DC
extern float g_f820709BC; // retail 820709BC
extern float g_f820ED650; // retail 820ED650

// retail 822ABC30 (PROVISIONAL name): stores the position pV as the vec4 at +0x150, flags the owner, resets the +0x294 object and sets
// +0x3EB bit 4 while the controller is active.
void sub_822ABC30(char* p, float* pV)
{
    __declspec(align(16)) float aV[4];
    aV[0] = pV[0];
    aV[3] = g_f820722DC;
    aV[1] = pV[1];
    aV[2] = pV[2];
    memcpy(p + 0x150, aV, 16);
    char* pC = *(char**)(p + 0x200);
    if (pC != 0)
    {
        if ((*(unsigned char*)(pC + 0x234D) & 0x80) != 0)
            *(int*)(pC + 0x100) = -3;
    }
    char* pM = *(char**)(p + 0x294);
    if (pM != 0)
    {
        sub_829D3560(pM, p + 0x150);
        memset(pM + 0x20, 0, 16);
    }
    if ((*(unsigned char*)(p + 0x3E9) & 0x40) != 0)
        *(unsigned char*)(p + 0x3EB) |= 0x10;
}

// retail 822ABD70 (PROVISIONAL name): current height of the controller - queried from the +0x294 object when its +0x2A4 type is 2,
// else +0x154 plus a mode-dependent offset.
float sub_822ABD70(char* p)
{
    if (*(int*)(p + 0x294) != 0)
    {
        void* pT = *(void**)(p + 0x2A4);
        if (((int (*)(void*))(*(void***)pT)[0x1C / 4])(pT) == 2)
        {
            __declspec(align(16)) float aBuf[8];
            for (int i = 0; i < 8; ++i)
                aBuf[i] = g_f820ED650;
            void* pO = *(void**)(*(char**)(p + 0x294) + 0x30);
            ((void (*)(void*, void*))(*(void***)pO)[0x14 / 4])(pO, aBuf);
            return aBuf[5];
        }
    }
    unsigned char fl = *(unsigned char*)(p + 0x3EB);
    float fOff;
    if ((fl & 0x80) != 0)
        fOff = *(float*)(p + 0x19C);
    else if ((fl & 0x40) != 0)
        fOff = g_f820709BC;
    else
        fOff = *(float*)(p + 0x190);
    return *(float*)(p + 0x154) + fOff;
}

extern void sub_829D3580(void* pObj, void* pArg); // retail 829D3580
extern void sub_822BC110(void* pObj, void* pArg); // retail 822BC110
extern void sub_822BCBB8(void* pObj);             // retail 822BCBB8
extern float g_af820722CC[];                      // retail 820722CC (+0 = 1.0f, +0x10 = 0.0f)

// retail 822ACF68 (PROVISIONAL name; called from 822A9E78): pushes the controller state to the +0x294 object using the scale fScale.
void sub_822ACF68(char* p, float fScale)
{
    sub_829D3580(*(void**)(p + 0x294), p + 0x160);
    char* pM = *(char**)(p + 0x294);
    float fZero = g_af820722CC[4];
    __declspec(align(16)) float aA[4];
    __declspec(align(16)) float aB[4];
    __declspec(align(16)) float aZ[4];
    aA[3] = g_af820722CC[0] / fScale;
    aA[2] = fScale;
    aA[0] = fZero;
    aA[1] = fZero;
    *(int*)(pM + 0xB4) = *(int*)(p + 0x200);
    pM = *(char**)(p + 0x294);
    *(unsigned char*)(pM + 0xB0) = (unsigned char)((*(unsigned char*)(p + 0x3EB) >> 4) & 1);
    *(unsigned char*)(p + 0x3EB) &= 0xEF;
    sub_822BC110(*(void**)(p + 0x2A0), p + 0x220);
    aZ[0] = aZ[1] = aZ[2] = aZ[3] = fZero;
    *(unsigned char*)(*(char**)(p + 0x2A0) + 0x26F) = 1;
    memcpy(aB, aZ, 16);
    void* pO = *(void**)(p + 0x294);
    ((void (*)(void*, void*, void*))(*(void***)pO)[0x8 / 4])(pO, aA, aB);
    *(unsigned char*)(*(char**)(p + 0x2A0) + 0x26F) = 1;
    sub_822BCBB8(*(void**)(p + 0x2A0));
}

extern float g_fTbl_82BAE734[]; // retail 82BAE734 constant table
extern float g_f82070428;       // retail 82070428
extern float g_f82071E28;       // retail 82071E28

// retail 822AC428 (vtable 820F6378): steers a movement vector toward a clamped target using the config at obj+0x4D0
extern float g_f820EDC8C; // retail 820EDC8C
extern float g_f820EDC88; // retail 820EDC88
extern float g_f82071F4C; // retail 82071F4C
void cCharacterController_SteerVector_822AC428(char* p, float fDt, float* pIn, float* pOut)
{
    float fOne = g_af820722CC[0];
    char* pObj = *(char**)(p + 0x200);
    float fScale = ((float (*)(char*))(*(void***)pObj)[0x454 / 4])(pObj);
    char* pCfg = *(char**)(pObj + 0x4D0);
    float fK = *(float*)(pCfg + 0x16C);
    float fHi = g_fTbl_82BAE734[5];
    float fStep = fDt * g_f820EDC8C;

    float v[4];
    v[0] = pIn[0] * fScale;
    v[1] = pIn[1] * fScale;
    v[2] = pIn[2] * fScale;
    v[3] = pIn[3] * fScale;
    float fSum = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float fT = fHi - (fHi - fK) * fStep;
    float fLen = sqrtf(fSum);

    float fClamp;
    if (fT > fHi)
        fClamp = fHi;
    else if (fT < g_f82070428)
        fClamp = g_f82071F4C;
    else
        fClamp = fT;

    float vBase[4];
    vBase[0] = *(float*)(p + 0x240);
    vBase[1] = g_fTbl_82BAE734[4];
    vBase[2] = *(float*)(p + 0x248);
    vBase[3] = fOne;

    float vRes[4];
    if (fLen > g_f82070428) {
        float fS = *(float*)(pCfg + 0x160) * fDt;
        if (*(float*)(p + 0x260) < g_f82071E28) {
            float fT2 = fS * fClamp;
            if (fT2 < g_f82071E28)
                fS = g_f820EDC88 / fClamp + g_f820EDC88;
        }
        float vN[4];
        if (fSum == 0.0f) {
            vN[0] = vN[1] = vN[2] = vN[3] = fSum;
        } else {
            float fInv = 1.0f / sqrtf(fSum);
            vN[0] = v[0] * fInv;
            vN[1] = v[1] * fInv;
            vN[2] = v[2] * fInv;
            vN[3] = v[3] * fInv;
        }
        for (int i = 0; i < 4; ++i)
            vRes[i] = vBase[i] + vN[i] * fS;
    } else {
        memcpy(vRes, vBase, 16);
    }
    for (int i = 0; i < 4; ++i)
        pOut[i] = vRes[i] * fClamp;
}

// retail 822AC7C8 (vtable 820F6388): selects the movement vector for this frame (swimming / ground / steered)
extern float g_af8306F480[];  // retail 8306F480 (vec4)
extern int g_n82DE4338;       // retail 82DE4338 (water manager pointer)
extern float g_f820EDA44;     // retail 820EDA44
extern float g_f820EDDDC;     // retail 820EDDDC
extern float g_af82C626B0[];  // retail 82C626B0
extern float sub_825D44D0(int pWater, float* pPos, int nArg); // retail 825D44D0 (cWater query)
void cCharacterController_AccelerateVector_822ABE58(char* p, float fDt, float* pIn, float* pOut);
extern void cCharacterController_LimitVelocity_822ABFD0(char* pThis, float fDt, float* pIn, float* pOut); // retail 822ABFD0
void cCharacterController_UpdateMoveVector_822AC7C8(char* p, float fDt, float* pOut)
{
    float v[4];
    memcpy(v, g_af8306F480, 12);
    v[3] = g_af820722CC[0];
    if ((*(unsigned char*)(p + 0x3EA) & 0x08) != 0) {
        cCharacterController_AccelerateVector_822ABE58(p, fDt, (float*)(p + 0x220), v);
    } else if ((*(unsigned char*)(p + 0x3E9) & 0x20) != 0) {
        char* pObj = *(char**)(p + 0x200);
        float vPos[4];
        vPos[0] = *(float*)(p + 0x150);
        vPos[1] = *(float*)(p + 0x154);
        vPos[2] = *(float*)(p + 0x158);
        int nArg = *(int*)(pObj + 0x100);
        float fWater;
        if (g_n82DE4338 != 0)
            fWater = sub_825D44D0(g_n82DE4338, vPos, nArg);
        else if (nArg == -2 || nArg == -3)
            fWater = g_f820EDA44;
        else
            fWater = g_af82C626B0[4];
        bool bDeep = (vPos[1] - fWater) > g_f820EDDDC;
        if (*(unsigned char*)(*(char**)(p + 0x2A0) + 0x26E) == 0 && bDeep)
            cCharacterController_LimitVelocity_822ABFD0(p, fDt, (float*)(p + 0x220), v);
    } else {
        char* pLink = *(char**)(*(char**)(p + 0x200) + 0x1480);
        bool bSkip = false;
        if (pLink != 0) {
            unsigned int nFlags = *(unsigned int*)(pLink + 0x20);
            char* pSub = *(char**)(pLink + 0x10);
            if ((nFlags & 0x40000000) != 0)
                bSkip = *(unsigned char*)(pSub + 0x49E) != 0x45;
            else
                bSkip = *(int*)(pSub + 0x110) != 0;
        }
        if (!bSkip)
            cCharacterController_SteerVector_822AC428(p, fDt, (float*)(p + 0x220), v);
    }
    float fA = v[0] * v[0];
    float fB = *(float*)(p + 0x218) * *(float*)(p + 0x218);
    fA = v[2] * v[2] + fA;
    fB = *(float*)(p + 0x210) * *(float*)(p + 0x210) + fB;
    if (fB > fA) {
        v[0] = *(float*)(p + 0x210);
        v[2] = *(float*)(p + 0x218);
    }
    memcpy(pOut, v, 16);
}

// retail 822A7A98 (vtable 820F6308): re-initialises the controller from a source state while preserving the body's two vectors and +0x20 vector
extern void* sub_829D3550(void* pObj); // retail 829D3550 (returns vec4*)
extern void* sub_829D3578(void* pObj); // retail 829D3578 (returns vec4*)
extern void sub_822A8FA0(char* pThis, int nA, int nB); // retail 822A8FA0
void cCharacterController_ResetState_822A7A98(char* p, char* pSrc, int nArg)
{
    if ((*(unsigned char*)(p + 0x3E9) & 0x40) == 0) {
        sub_822A7970(p + 0x150, pSrc);
        return;
    }
    float vA[4];
    float vB[4];
    float vC[4];
    memcpy(vA, sub_829D3550(*(void**)(p + 0x294)), 16);
    memcpy(vB, sub_829D3578(*(void**)(p + 0x294)), 16);
    memcpy(vC, *(char**)(p + 0x294) + 0x20, 16);
    sub_822A8BC8(p, 0);
    sub_822A7970(p + 0x150, pSrc);
    sub_82297D10(p + 0x150);
    sub_822A8FA0(p, 0, nArg);
    char* pBody = *(char**)(p + 0x294);
    sub_829D3560(pBody, vA);
    memset(pBody + 0x20, 0, 16);
    sub_829D3580(*(void**)(p + 0x294), vB);
    memcpy(*(char**)(p + 0x294) + 0x20, vC, 16);
}

// retail 822A8DA0 (vtable 820F6320): picks the two speed/height parameters from the +0x3EB mode bits, then queues the motion (pooled allocation when +0x3EA bit 0 is set)
extern int g_n82D1AEE8;   // retail 82D1AEE8 (allocator pointer)
extern float g_f82BA1CCC; // retail 82BA1CCC
extern char* sub_82955EA8(void* pObj, float* pA, float* pB, float fA, float fB); // retail 82955EA8
char* cCharacterController_QueueMotionSimple_822A8ED8(float fA, float fB);
char* cCharacterController_QueueMotion_822A8DA0(char* p)
{
    unsigned char nMode = *(unsigned char*)(p + 0x3EB);
    float f1;
    float f31;
    if ((nMode >> 7) != 0)
        f1 = *(float*)(p + 0x19C);
    else if ((nMode & 0x40) != 0)
        f1 = g_f820709BC;
    else
        f1 = *(float*)(p + 0x190);
    if ((nMode >> 7) != 0)
        f31 = *(float*)(p + 0x198);
    else if ((nMode & 0x40) != 0)
        f31 = *(float*)(p + 0x190);
    else
        f31 = *(float*)(p + 0x18C);

    if ((*(unsigned char*)(p + 0x3EA) & 1) == 0) {
        return cCharacterController_QueueMotionSimple_822A8ED8(f1, f31);
    }
    float fZero = g_f820722DC;
    float vA[4];
    float vB[4];
    vA[0] = vA[1] = vA[2] = vA[3] = fZero;
    vB[0] = fZero;
    vB[1] = f1;
    vB[2] = fZero;
    vB[3] = fZero;
    char* pAlloc = ((char* (*)(int, int, int))(*(void***)g_n82D1AEE8)[0x10 / 4])(g_n82D1AEE8, 0x60, 0x24);
    *(short*)(pAlloc + 4) = 0x60;
    return sub_82955EA8(pAlloc, vA, vB, f31, g_f82BA1CCC);
}

// retail 822A8ED8 (vtable 820F6328): queues the simple two-vector motion record (0x30-byte pooled allocation)
extern float g_f82071EEC; // retail 82071EEC
extern char* sub_82956810(void* pObj, float* pA, float* pB, float fB); // retail 82956810
char* cCharacterController_QueueMotionSimple_822A8ED8(float fA, float fB)
{
    float fZero = g_f820722DC;
    float vA[4];
    float vB[4];
    vA[0] = fZero;
    vA[1] = fA - fB;
    vA[2] = fZero;
    vA[3] = fZero;
    vB[0] = fZero;
    vB[1] = fB;
    vB[2] = fZero;
    vB[3] = fZero;
    if (!(fA > g_f82071EEC)) {
        vA[1] = fZero;
        vB[1] = fZero;
    }
    char* pAlloc = ((char* (*)(int, int, int))(*(void***)g_n82D1AEE8)[0x10 / 4])(g_n82D1AEE8, 0x30, 0x24);
    *(short*)(pAlloc + 4) = 0x30;
    return sub_82956810(pAlloc, vA, vB, fB);
}

// retail 822AC640 (vtable 820F6380): smooths the +0x280 vector toward the scaled input and scales the output by a blended factor (+0x290)
extern float g_f820EDC84;  // retail 820EDC84
extern float g_f8207094C;  // retail 8207094C
extern float g_f8207047C;  // retail 8207047C
void cCharacterController_SmoothVector_822AC640(char* p, float fDt, float* pIn, float* pOut)
{
    float fOne = g_af820722CC[0];
    float fZero = g_f820722DC;
    char* pObj = *(char**)(p + 0x200);
    float fScale = ((float (*)(char*))(*(void***)pObj)[0x454 / 4])(pObj);
    float* pOld = (float*)(p + 0x280);
    float vNew[4];
    float vDiff[4];
    float fK = fDt * g_f820EDC84;
    for (int i = 0; i < 4; ++i)
        vDiff[i] = pIn[i] * fScale - pOld[i];
    float fDist = sqrtf(vDiff[0] * vDiff[0] + vDiff[1] * vDiff[1] + vDiff[2] * vDiff[2]);
    for (int i = 0; i < 4; ++i)
        vNew[i] = pOld[i] + vDiff[i] * fK;
    memcpy(pOld, vNew, 16);

    float fClamp;
    if (fDist > fOne)
        fClamp = fOne;
    else if (fDist < fZero)
        fClamp = fZero;
    else
        fClamp = fDist;

    float fCur = *(float*)(p + 0x290);
    float fTarget = (fOne - fClamp) * g_f8207047C + g_f8207047C;
    float fNext = (fDt * g_f8207094C) * (fTarget - fCur) + fCur;
    *(float*)(p + 0x290) = fNext;

    float vOut[4];
    for (int i = 0; i < 4; ++i)
        vOut[i] = vNew[i] * fNext;
    float fLen = sqrtf(vOut[0] * vOut[0] + vOut[1] * vOut[1] + vOut[2] * vOut[2]);
    if (fLen > g_f82070428 && fLen < g_f82071E28)
        memcpy(vOut, g_af8306F480, 16);
    memcpy(pOut, vOut, 16);
}

// retail 822ABE58 (vtable 820F6368): accelerates/decelerates the speed at +0x260 toward the input vector length and scales the normalised input by it
extern float g_f820EDC90; // retail 820EDC90
void cCharacterController_AccelerateVector_822ABE58(char* p, float fDt, float* pIn, float* pOut)
{
    char* pObj = *(char**)(p + 0x200);
    float fScale = ((float (*)(char*))(*(void***)pObj)[0x454 / 4])(pObj);
    float fSpeed = *(float*)(p + 0x260);
    char* pCfg = *(char**)(pObj + 0x4D0);
    float v[4];
    for (int i = 0; i < 4; ++i)
        v[i] = pIn[i] * fScale;
    float fSum = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float fLen = sqrtf(fSum);
    unsigned char nBit = *(unsigned char*)(pObj + 0x18C0) & 1;

    float fNew;
    if (fLen > fSpeed) {
        float fAcc = (nBit != 0 ? *(float*)(pCfg + 0x108) : *(float*)(pCfg + 0x100)) * fDt;
        if (fSpeed < g_f82071E28 && fAcc < g_f82071E28)
            fAcc = g_f820EDC90;
        fNew = fAcc + fSpeed;
        if (fNew > fLen)
            fNew = fLen;
    } else {
        float fDec = (nBit != 0) ? *(float*)(pCfg + 0x10C) : *(float*)(pCfg + 0x104);
        fNew = fSpeed - fDec * fDt;
        if (fNew < fLen)
            fNew = fLen;
    }

    float vN[4];
    if (fSum == 0.0f) {
        vN[0] = vN[1] = vN[2] = vN[3] = fSum;
    } else {
        float fInv = 1.0f / sqrtf(fSum);
        for (int i = 0; i < 4; ++i)
            vN[i] = v[i] * fInv;
    }
    for (int i = 0; i < 4; ++i)
        pOut[i] = vN[i] * fNew;
}

extern float g_f82070478; // retail 82070478

// 4-lane normalize as retail VMX: zero length yields the (zero) dot vector
static void cCharacterController_Normalize4(float* o, const float* v)
{
    float fDot = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (fDot == 0.0f) {
        o[0] = o[1] = o[2] = o[3] = fDot;
        return;
    }
    float fInv = 1.0f / sqrtf(fDot);
    for (int i = 0; i < 4; ++i)
        o[i] = v[i] * fInv;
}

// retail 822ABFD0 (vtable 820f6370)
void cCharacterController_LimitVelocity_822ABFD0(char* p, float fDt, float* pIn, float* pOut)
{
    float vIn[4] = { pIn[0], pIn[1], pIn[2], g_af820722CC[0] };
    float vDir[4] = { *(float*)(p + 0x240), g_fTbl_82BAE734[4], *(float*)(p + 0x248), g_af820722CC[0] };
    char* pOwner = *(char**)(p + 0x200);
    char* pProf = *(char**)(pOwner + 0x4D0);
    float fAcc = *(float*)(pProf + 0x1F4);
    float fDec = *(float*)(pProf + 0x1F8);
    float fSpeed = *(float*)(p + 0x260);
    float fLen = sqrtf(vIn[0] * vIn[0] + vIn[1] * vIn[1] + vIn[2] * vIn[2]);
    float fEps = g_f82070428;
    float vRef[4];
    float fNew;

    if (fLen > fEps && fSpeed > fEps) {
        float fInvLen = g_af820722CC[0] / fLen;
        float fInvSpd = g_af820722CC[0] / fSpeed;
        float fA = vIn[0] * fInvLen * (vDir[0] * fInvSpd) + vIn[1] * fInvLen * (vDir[1] * fInvSpd) + vIn[2] * fInvLen * (vDir[2] * fInvSpd);
        if (fA < g_f82070478 - g_fTbl_82BAE734[5]) {
            vIn[0] = g_f820722DC;
            fLen = sqrtf(vIn[0] * vIn[0] + vIn[1] * vIn[1] + vIn[2] * vIn[2]);
        }
    }

    typedef float (*GetFn)(void*);
    GetFn pfnGet = (GetFn)(*(void***)pOwner)[0x45C / 4];
    if (fLen < fEps) {
        cCharacterController_Normalize4(vRef, vDir);
        float fRet = pfnGet(pOwner);
        fNew = fSpeed - (fSpeed / fRet) * fDec * fDt;
    } else if (fLen > fSpeed) {
        float fOver = fLen - fSpeed;
        cCharacterController_Normalize4(vRef, vIn);
        float fRet = pfnGet(pOwner);
        float fT = (fOver / fRet) * fAcc * fDt;
        if (*(float*)(p + 0x260) < g_f82071E28 && !(fT >= g_f82071E28))
            fT = g_f820EDC90;
        fNew = fT + fSpeed;
    } else {
        float fUnder = fSpeed - fLen;
        cCharacterController_Normalize4(vRef, vIn);
        float fRet = pfnGet(pOwner);
        fNew = fSpeed - (fUnder / fRet) * fDec * fDt;
    }

    float vOut[4];
    if (fSpeed > *(float*)(pProf + 0x1FC)) {
        float fT = *(float*)(pProf + 0x200) * fDt;
        float vN[4], vS[4];
        cCharacterController_Normalize4(vN, vDir);
        for (int i = 0; i < 4; ++i)
            vS[i] = vN[i] + vRef[i] * fT;
        cCharacterController_Normalize4(vOut, vS);
    } else {
        cCharacterController_Normalize4(vOut, vRef);
    }
    for (int i = 0; i < 4; ++i)
        pOut[i] = vOut[i] * fNew;
}

extern float g_af8306F4A0[]; // retail 8306F4A0 (vec4)
extern float g_f82BA9090;    // retail 82BA9090
extern float g_f820EDC80;    // retail 820EDC80

static void cCharacterController_Cross3(float* o, const float* a, const float* b)
{
    float x = a[1] * b[2] - a[2] * b[1];
    float y = a[2] * b[0] - a[0] * b[2];
    float z = a[0] * b[1] - a[1] * b[0];
    o[0] = x;
    o[1] = y;
    o[2] = z;
}

// retail 822AC9D8 (caller 822A9E78)
bool cCharacterController_ComputeSlideVector_822AC9D8(char* p, float fDt, float* pOut)
{
    unsigned char nFlags = *(unsigned char*)(p + 0x3EA);
    if (!(nFlags & 8) || (nFlags & 2))
        return false;
    float vA[4] = { *(float*)(p + 0x240), *(float*)(p + 0x244), *(float*)(p + 0x248), g_af820722CC[0] };
    if (!(vA[1] < g_f82070478))
        return true;
    const float* c = g_af8306F4A0;
    const float* m = (const float*)(p + 0x2B0);
    float t[4] = { 0, 0, 0, 0 };
    float cr[4] = { 0, 0, 0, 0 };
    cCharacterController_Cross3(t, m, c);
    cCharacterController_Cross3(cr, m, t);
    float fMC = m[0] * c[0] + m[1] * c[1] + m[2] * c[2];
    float fCrC = cr[0] * c[0] + cr[1] * c[1] + cr[2] * c[2];
    float fScale = (fCrC > g_f820722DC) ? g_f82BA9090 : 1.0f;
    float s = (g_af820722CC[0] - fMC) * g_f820EDC80 * fDt;
    for (int i = 0; i < 3; ++i)
        pOut[i] = vA[i] + (cr[i] * fScale * s + m[i] * -s);
    pOut[3] = vA[3] + (0.0f * s + m[3] * -s);
    return true;
}

extern float g_f820EDC7C; // retail 820EDC7C

// retail 822ACC08 (caller 822A9E78)
void cCharacterController_ApplyStep_822ACC08(char* p, float* pPos, float* pOut)
{
    float vOut[4] = { g_af8306F480[0], g_af8306F480[1], g_af8306F480[2], g_af820722CC[0] };
    if (pPos && (*(unsigned char*)(p + 0x3EA) & 0x10)) {
        float fScale = *(float*)(p + 0x2E0);
        if (fScale < g_af820722CC[1])
            fScale = g_f820EDC7C;
        float vD[4];
        for (int i = 0; i < 4; ++i)
            vD[i] = ((float*)(p + 0x2D0))[i] * fScale;
        for (int i = 0; i < 4; ++i)
            vOut[i] = vD[i];
        float fDD = vD[0] * vD[0] + vD[1] * vD[1] + vD[2] * vD[2];
        if (fDD > g_f82070428) {
            float vA[4] = { vD[0], g_f820722DC, vD[2], g_af820722CC[0] };
            float vB[4] = { pPos[0], pPos[1], pPos[2], g_af820722CC[0] };
            float nA[4], nB[4];
            cCharacterController_Normalize4(nA, vA);
            cCharacterController_Normalize4(nB, vB);
            float fDB = vB[0] * vB[0] + vB[1] * vB[1] + vB[2] * vB[2];
            bool bStep = false;
            if (fDB > g_f82070428) {
                float fDot = nB[0] * nA[0] + nB[1] * nA[1] + nB[2] * nA[2];
                bStep = !(fDot < g_f8207047C);
            }
            if (bStep) {
                for (int i = 0; i < 4; ++i)
                    pPos[i] = pPos[i] + vD[i];
            } else {
                for (int i = 0; i < 4; ++i)
                    pPos[i] = vD[i] + vB[i] * g_f82070478;
            }
        }
    }
    memcpy(pOut, vOut, 16);
}


// retail 82317AA0 - PROVISIONAL name: resets the 10-sample average ring (capacity +0, count +1, sum +0x10,
// average +0x20, samples +0x30).
void cCharacterController_ResetRing_82317AA0(char* p)
{
    float f = g_f820ED650;
    float* pSum = (float*)(p + 0x10);
    float* pAvg = (float*)(p + 0x20);
    pSum[0] = f;
    pSum[1] = f;
    pSum[2] = f;
    pSum[3] = f;
    pAvg[0] = f;
    pAvg[1] = f;
    pAvg[2] = f;
    pAvg[3] = f;
    float* pSample = (float*)(p + 0x30);
    for (int i = 0; i < 40; ++i)
        pSample[i] = f;
    p[0] = 10;
    p[2] = 0;
    p[1] = 0;
    *(XMVECTOR*)pSum = XMVectorZero();
    *(XMVECTOR*)pAvg = XMVectorZero();
}
extern void sub_82297BF8(char* p);                                     // retail 82297BF8
extern float g_f82CFF620;                                              // retail 82CFF620
extern float g_f82071FE0;                                              // retail 82071FE0
extern void* sub_829887F8(void* pMem, float* pVecs, int nArg);         // retail 829887F8
extern void sub_82956410(char* pMem, float fRadius);                   // retail 82956410
extern void* Linear_829875A8(void* pBlock, void* pShape, float* pMtx, int nMask); // retail 829875A8

// retail 822A7398 (vtable 820f62f0): cCharacterController constructor body
char* cCharacterController_Ctor_822A7398(char* p)
{
    static const int s_aZero[] = { 0x10, 0x14, 0x18, 0x20, 0x24, 0x28, 0x50, 0x54, 0x58 };
    static const int s_aZero2[] = {
        0x210, 0x214, 0x218, 0x220, 0x224, 0x228, 0x230, 0x234, 0x238, 0x240, 0x244, 0x248,
        0x250, 0x254, 0x258, 0x270, 0x274, 0x278, 0x280, 0x284, 0x288, 0x2B0, 0x2B4, 0x2B8,
        0x2C0, 0x2C4, 0x2C8, 0x2D0, 0x2D4, 0x2D8,
        0x300, 0x304, 0x308, 0x310, 0x314, 0x318, 0x320, 0x324, 0x328,
        0x340, 0x344, 0x348, 0x350, 0x354, 0x358, 0x360, 0x364, 0x368, 0x380, 0x384, 0x388,
        0x3A0, 0x3A4, 0x3A8, 0x3B0, 0x3B4, 0x3B8, 0x3C0, 0x3C4, 0x3C8,
    };
    float fZero = g_f820722DC;
    for (int i = 0; i < (int)(sizeof(s_aZero) / sizeof(s_aZero[0])); ++i)
        *(float*)(p + s_aZero[i]) = fZero;
    cCharacterController_ResetRing_82317AA0(p + 0x80);
    sub_82297BF8(p + 0x150);
    for (int i = 0; i < (int)(sizeof(s_aZero2) / sizeof(s_aZero2[0])); ++i)
        *(float*)(p + s_aZero2[i]) = fZero;
    *(int*)(p + 0x294) = 0;
    *(int*)(p + 0x298) = 0;
    *(int*)(p + 0x29C) = 0;
    *(int*)(p + 0x2A0) = 0;
    *(int*)(p + 0x2A4) = 0;
    *(int*)(p + 0x200) = 0;
    *(float*)(p + 0x2E0) = fZero;
    *(float*)(p + 0x2E4) = fZero;
    *(float*)(p + 0x2E8) = fZero;
    *(float*)(p + 0x208) = fZero;
    *(float*)(p + 0x20C) = fZero;
    *(int*)(p + 0x2EC) = 0;
    *(unsigned char*)(p + 0x3E8) = 0;
    *(int*)(p + 0x204) = 2;
    memcpy(p + 0x2B0, g_af8306F4A0, 16);
    memcpy(p + 0x2C0, g_af8306F4A0, 16);
    memcpy(p + 0x2D0, g_af8306F4A0, 16);
    *(unsigned char*)(p + 0x3EA) = 0x0E;
    *(unsigned char*)(p + 0x3E9) &= 0x10;
    *(unsigned char*)(p + 0x3EB) &= 0x07;
    *(unsigned char*)(p + 0x80) = 3;
    *(unsigned char*)(p + 0x82) = 0;
    *(unsigned char*)(p + 0x81) = 0;
    memset(p + 0x90, 0, 16);
    memset(p + 0xA0, 0, 16);
    *(unsigned char*)(p + 0x71) = 1;
    *(unsigned char*)(p + 0x70) = 0;
    sub_822A9DA8(p);
    *(unsigned char*)(p + 0x2F0) = 0;

    float aVecs[8] = { g_f82CFF620, g_f82BA9090, g_f82CFF620, fZero, g_f82071FE0, fZero, g_f82071FE0, fZero };
    typedef char* (*AllocFn)(int, int, int);
    AllocFn pfnAlloc = (AllocFn)(*(void***)g_n82D1AEE8)[0x10 / 4];
    char* pBlk = pfnAlloc(g_n82D1AEE8, 0xA0, 0x2E);
    *(short*)(pBlk + 4) = 0xA0;
    *(void**)(p + 0x3E0) = sub_829887F8(pBlk, aVecs, 0x17);

    char* pSphere = pfnAlloc(g_n82D1AEE8, 0x10, 0x24);
    *(short*)(pSphere + 4) = 0x10;
    sub_82956410(pSphere, g_f82071FE0);
    char* pShape = pSphere;

    float aMtx[16] = { g_af820722CC[0], fZero, fZero, fZero, fZero, g_af820722CC[0], fZero, fZero,
                       fZero, fZero, g_af820722CC[0], fZero, fZero, fZero, fZero, fZero };
    char* pBlk2 = pfnAlloc(g_n82D1AEE8, 0x130, 0x2E);
    *(short*)(pBlk2 + 4) = 0x130;
    *(void**)(p + 0x3E4) = Linear_829875A8(pBlk2, pShape, aMtx, 0x1A);

    if (*(unsigned short*)(pShape + 4) != 0) {
        short nRef = (short)(*(short*)(pShape + 6) - 1);
        *(short*)(pShape + 6) = nRef;
        if (nRef == 0)
            ((void (*)(void*, int))(*(void***)pShape)[0])(pShape, 1);
    }
    return p;
}

extern float g_f82071CF0;               // retail 82071CF0 (large "no hit" distance)
extern unsigned char g_aBoxCornerTbl_82E52400[]; // retail 82E52400: 8 x 0x20 (corner vec4, 4 neighbour index bytes)

// retail 822A6C00 (caller 822A7190; vtable 820f62e0): closest point on a transformed box's corners/edges (XZ-projected edge test)
bool cCharacterController_ClosestPointOnBox_822A6C00(float* pBox, float* pMtx, float* pPoint, float* pOut)
{
    float* aCorner = (float*)g_aBoxCornerTbl_82E52400;
    float* a = pBox;
    float* b = pBox + 4;
    float aSrc[8][3] = {
        { b[0], b[1], b[2] }, { a[0], b[1], b[2] }, { a[0], b[1], a[2] }, { b[0], b[1], a[2] },
        { b[0], a[1], b[2] }, { a[0], a[1], b[2] }, { a[0], a[1], a[2] }, { b[0], a[1], a[2] },
    };
    float fFar = g_f82071CF0;
    float fBest = fFar;
    int nBest = 0;
    for (int i = 0; i < 8; ++i) {
        float* pC = aCorner + i * 8;
        for (int k = 0; k < 4; ++k)
            pC[k] = aSrc[i][0] * pMtx[k] + aSrc[i][1] * pMtx[4 + k] + aSrc[i][2] * pMtx[8 + k] + pMtx[12 + k];
        float dx = pC[0] - pPoint[0], dy = pC[1] - pPoint[1], dz = pC[2] - pPoint[2];
        float fD = dx * dx + dy * dy + dz * dz;
        if (!(fD >= fBest)) {
            nBest = i;
            fBest = fD;
        }
    }

    static float s_fEpsA = g_f82070428;
    static float s_fEpsB = g_f82070428;
    float fZero = g_f820722DC;
    float fOne = g_af820722CC[0];
    float vBest[4] = { g_af8306F480[0], g_af8306F480[1], g_af8306F480[2], fOne };
    float fMin = fFar;
    float* pCur = aCorner + nBest * 8;
    unsigned char* pNbr = g_aBoxCornerTbl_82E52400 + nBest * 0x20 + 0x10;
    for (int j = 0; j < 3; ++j) {
        float* pN = aCorner + pNbr[j] * 8;
        float vE[3] = { pCur[0] - pN[0], fZero, pCur[2] - pN[2] };
        float vD[3] = { pCur[0] - pPoint[0], fZero, pCur[2] - pPoint[2] };
        float fE2 = vE[0] * vE[0] + vE[1] * vE[1] + vE[2] * vE[2];
        float fD2 = vD[0] * vD[0] + vD[1] * vD[1] + vD[2] * vD[2];
        if (fE2 > s_fEpsA && fD2 > s_fEpsB) {
            float fLenE = sqrtf(fE2);
            float fLenD = sqrtf(fD2);
            float fInvE = fOne / fLenE;
            float fInvD = fOne / fLenD;
            float nE[3] = { vE[0] * fInvE, vE[1] * fInvE, vE[2] * fInvE };
            float nD[3] = { vD[0] * fInvD, vD[1] * fInvD, vD[2] * fInvD };
            float fCos = nE[0] * nD[0] + nE[1] * nD[1] + nE[2] * nD[2];
            float vRes[4];
            if (fCos > fZero) {
                float fAng = (float)acos((double)fCos);
                float fPerp = (float)sin((double)fAng) * fLenD;
                float fProj2 = fLenD * fLenD - fPerp * fPerp;
                // ORIGINAL BUG: when the projected length squared is not positive, the perpendicular distance is used as the projection
                float fProj = fPerp;
                if (fProj2 > fZero)
                    fProj = sqrtf(fProj2);
                if (fProj < fLenE) {
                    vRes[0] = pCur[0] - nE[0] * fProj;
                    vRes[1] = pCur[1] - nE[1] * fProj;
                    vRes[2] = pCur[2] - nE[2] * fProj;
                    vRes[3] = pCur[3] - (pCur[3] - pN[3]) * fInvE * fProj;
                } else {
                    memcpy(vRes, pN, 16);
                }
            } else {
                memcpy(vRes, pCur, 16);
            }
            float rx = vRes[0] - pPoint[0], ry = vRes[1] - pPoint[1], rz = vRes[2] - pPoint[2];
            float fR = rx * rx + ry * ry + rz * rz;
            if (fR < fMin) {
                // ORIGINAL BUG: keeps the corner (pCur), not the closest-point result
                memcpy(vBest, pCur, 16);
                fMin = fR;
            }
        }
    }
    if (fMin < fFar) {
        memcpy(pOut, vBest, 16);
        return true;
    }
    return false;
}

extern long long* sub_8213BD00(long long* pOut, void* pObj, int nArg); // retail 8213BD00
extern void* g_pClass_cDynamicBody_83098230;                           // retail 83098230
extern float g_afTbl_82BAE770[];                                       // retail 82BAE770

// retail 822A7190 (vtable 820f62e8; caller 822B4100): closest point on the attached body's box to pPoint
bool cCharacterController_ClosestPointOnBody_822A7190(char* p, float* pPoint, float* pOut)
{
    char* pRef = *(char**)(p + 0x28);
    char* pBase = pRef + *(int*)(pRef + 0x10);
    int nCount = *(int*)(pBase + 0x48);
    bool bFound = false;
    if (nCount > 0) {
        int* pEnt = *(int**)(pBase + 0x44);
        for (int i = 0; i < nCount; ++i, pEnt += 4) {
            if (*pEnt == 0) {
                bFound = true;
                break;
            }
        }
    }
    if (!bFound)
        return false;
    long long aTmp[2];
    long long nObj = *sub_8213BD00(aTmp, pBase, 0);
    if (nObj == 0)
        return false;
    char* pObj = (char*)(int)nObj;
    typedef unsigned char (*KindFn)(void*, void*);
    if (!((KindFn)(*(void***)(pObj + 0x34))[4 / 4])(pObj + 0x34, g_pClass_cDynamicBody_83098230))
        return false;

    float fZero = g_f820722DC;
    float aBox[8];
    for (int i = 0; i < 8; ++i)
        aBox[i] = g_f820ED650;
    char* pOwner = *(char**)pRef;
    typedef void (*BoxFn)(void*, float*, int, float*, float);
    ((BoxFn)(*(void***)pOwner)[0xC / 4])(pOwner, g_afTbl_82BAE770, 0, aBox, fZero);

    float* pM = *(float**)(pRef + 8);
    float aMtx[16];
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 3; ++c)
            aMtx[r * 4 + c] = pM[r * 4 + c];
    float aPt[4] = { pPoint[0], pPoint[1], pPoint[2], 0.0f };
    float aOut[4] = { fZero, fZero, fZero, 0.0f };
    if (!cCharacterController_ClosestPointOnBox_822A6C00(aBox, aMtx, aPt, aOut))
        return false;
    pOut[0] = aOut[0];
    pOut[1] = aOut[1];
    pOut[2] = aOut[2];
    pOut[3] = fZero;
    return true;
}

extern float g_af82E508C0[];                                          // retail 82E508C0 (vec4)
extern float g_f82BAE7E0;                                             // retail 82BAE7E0
extern float g_f82070470;                                             // retail 82070470
extern float g_f820EDC70;                                             // retail 820EDC70
extern const float g_f82BAE748;

extern float g_Table_82BAE734[]; // retail 82BAE734 (float 0 at [4], float 1 at [5])

// retail 82317BB8 - PROVISIONAL name: pushes a sample into the float ring {capacity, count, head, pad, sum, average, samples[]}
void cCharacterController_PushSample_82317BB8(unsigned char* p, float fValue)
{
    ((float*)p)[p[2] + 3] = fValue;
    p[2] = p[2] + 1;
    if (p[2] >= p[0])
        p[2] = 0;
    if (p[1] < p[0])
        p[1] = p[1] + 1;
}

// retail 82317C08 - PROVISIONAL name: recomputes and returns the float ring's average
float cCharacterController_GetSampleAverage_82317C08(unsigned char* p)
{
    float* pf = (float*)p;
    if (p[1] != 0)
    {
        pf[1] = g_Table_82BAE734[4];
        for (int i = 0; i < p[1]; ++i)
            pf[1] += pf[3 + i];
        pf[2] = g_Table_82BAE734[5] / (float)(int)p[1] * pf[1];
    }
    return pf[2];
}

// retail 82317C88 - PROVISIONAL name: recomputes the sample ring's average (+0x20) from its sum (+0x10) over the
// +1 samples at +0x30, and returns it.
float* cCharacterController_GetRingAverage_82317C88(void* pRing)
{
    unsigned char* p = (unsigned char*)pRing;
    if (p[1] != 0)
    {
        XMVECTOR* pSum = (XMVECTOR*)(p + 0x10);
        *pSum = XMVectorZero();
        const XMVECTOR* pSample = (const XMVECTOR*)(p + 0x30);
        for (int i = 0; i < p[1]; ++i)
            *pSum = XMVectorAdd(*pSum, pSample[i]);
        float fScale = g_f82BAE748 / (float)(__int64)p[1];
        *(XMVECTOR*)(p + 0x20) = XMVectorMultiply(*pSum, XMVectorReplicate(fScale));
    }
    return (float*)(p + 0x20);
}
extern unsigned char sub_822B3840(char* p, float* pPos, int nArg, int nFlag); // retail 822B3840
extern unsigned char sub_822AD4F0(char* p, int nUnknown, char* pArg, float fDt); // retail 822AD4F0 (r4 not set by the caller)

// retail 822AB708 (vtable 820f6350; caller 822B97B0): per-frame movement update
void cCharacterController_UpdateMovement_822AB708(char* p, char* pArg, float fDt)
{
    unsigned char* pFlags = (unsigned char*)(p + 0x3E9);
    char* pOwner = *(char**)(p + 0x200);
    float fOne = g_af820722CC[0];
    float fZero = g_f820722DC;
    bool bMoved = true;
    bool bTeleport = false;
    float vVel[4];

    *pFlags &= 0xF7;
    memcpy(vVel, g_af82E508C0, 16);
    if (!(*(unsigned char*)(pOwner + 0x1551) & 0x10)) {
        float vT[4] = { g_af8306F480[0], g_af8306F480[1], g_af8306F480[2], fOne };
        cCharacterController_SmoothVector_822AC640(p, fDt, (float*)(p + 0x220), vT);
        float vA[4];
        vA[0] = *(float*)(p + 0x210) + vT[0];
        vA[1] = vT[1];
        vA[2] = *(float*)(p + 0x218) + vT[2];
        vA[3] = fZero;
        memcpy(p + 0x160, vA, 16);
        bMoved = sub_822AD4F0(p, 0, pArg, fDt) != 0;
        char* pObj = *(char**)(p + 0x294);
        float* pPos = (float*)sub_829D3550(pObj);
        float fInv = fOne / fDt;
        float* pPrev = (float*)(p + 0x150);
        vVel[0] = (pPos[0] - pPrev[0]) * fInv;
        vVel[1] = (pPos[1] - pPrev[1]) * fInv;
        vVel[2] = (pPos[2] - pPrev[2]) * fInv;
        vVel[3] = pPos[3] - pPrev[3];
        if (vVel[0] * vVel[0] + vVel[2] * vVel[2] > g_f82BAE7E0) {
            memcpy(pPrev, sub_829D3550(*(void**)(p + 0x294)), 16);
            bTeleport = true;
            sub_829D3560(*(void**)(p + 0x294), pPrev);
        } else {
            *(float*)(p + 0x154) = ((float*)sub_829D3550(*(void**)(p + 0x294)))[1];
            sub_829D3560(*(void**)(p + 0x294), pPrev);
        }
    } else {
        char* pObj = *(char**)(p + 0x294);
        sub_829D3560(pObj, p + 0x150);
        memset(pObj + 0x20, 0, 16);
        *(unsigned char*)(p + 0x3EB) &= 0xEF;
        if (!sub_822B3840(p, (float*)(p + 0x150), *(int*)(*(char**)(p + 0x200) + 0x15CC), 0))
            *pFlags |= 8;
    }

    float* pDecay = (float*)(p + 0x2E4);
    unsigned char nFlags = *(unsigned char*)(p + 0x3EA);
    if (bMoved) {
        nFlags = (unsigned char)((nFlags & 0xE1) | 0xE);
        *pDecay = fZero;
    } else {
        nFlags &= 0xF1;
        *pDecay = *pDecay + g_f82070470;
    }
    *(unsigned char*)(p + 0x3EA) = nFlags;

    memcpy(p + 0x160, vVel, 16);
    float* pV = (float*)(p + 0x160);
    *(float*)(p + 0x240) = pV[0];
    *(float*)(p + 0x248) = pV[2];
    *(float*)(p + 0x244) = pV[1];

    // ring buffer of recent velocities at +0x80
    char* pRing = p + 0x80;
    unsigned char nIdx = *(unsigned char*)(pRing + 2);
    *(unsigned char*)(pRing + 2) = (unsigned char)(nIdx + 1);
    memcpy(pRing + (nIdx + 3) * 16, pV, 16);
    unsigned char nCnt = *(unsigned char*)pRing;
    if (!(*(unsigned char*)(pRing + 2) < nCnt))
        *(unsigned char*)(pRing + 2) = 0;
    if (*(unsigned char*)(pRing + 1) < nCnt)
        *(unsigned char*)(pRing + 1) = (unsigned char)(*(unsigned char*)(pRing + 1) + 1);
    float* pAvg = cCharacterController_GetRingAverage_82317C88(pRing);
    *(float*)(p + 0x270) = pAvg[0];
    *(float*)(p + 0x278) = pAvg[2];
    *(float*)(p + 0x274) = pAvg[1];
    *(unsigned char*)(p + 0x1AC) = (bMoved && !bTeleport) ? 1 : 0;

    float vS[4];
    vS[0] = *(float*)(p + 0x240);
    vS[1] = g_fTbl_82BAE734[4];
    vS[2] = *(float*)(p + 0x248);
    *(float*)(p + 0x260) = sqrtf(vS[0] * vS[0] + vS[1] * vS[1] + vS[2] * vS[2]);
    pAvg = cCharacterController_GetRingAverage_82317C88(pRing);
    vS[0] = pAvg[0];
    vS[1] = fZero;
    vS[2] = pAvg[2];
    *(float*)(p + 0x264) = sqrtf(vS[0] * vS[0] + vS[1] * vS[1] + vS[2] * vS[2]);
    memcpy(p + 0x210, g_af8306F480, 16);

    float* pCur = (float*)(p + 0x220);
    float fDot = *(float*)(p + 0x230) * pCur[0] + *(float*)(p + 0x234) * pCur[1] + *(float*)(p + 0x238) * pCur[2];
    unsigned char nB = *(unsigned char*)(p + 0x3EB);
    if (fDot < g_f820EDC70)
        nB |= 0x20;
    else
        nB &= 0xDF;
    memcpy(p + 0x230, pCur, 16);
    *(unsigned char*)(p + 0x3EB) = nB;

    pOwner = *(char**)(p + 0x200);
    float vW[3] = { *(float*)(p + 0x150), *(float*)(p + 0x154), *(float*)(p + 0x158) };
    int nType = *(int*)(pOwner + 0x100);
    float fWater;
    if (g_n82DE4338 != 0)
        fWater = sub_825D44D0(g_n82DE4338, vW, nType);
    else if (nType == -2 || nType == -3)
        fWater = g_f820EDA44;
    else
        fWater = g_af82C626B0[4];
    unsigned char nFl = *pFlags & 0x20;
    float fTest = *(float*)(p + 0x190) * g_f8207047C + *(float*)(p + 0x154);
    if (fTest > fWater) {
        if (nFl)
            ((void (*)(void*))(*(void***)*(char**)(p + 0x200))[0x3D8 / 4])(*(void**)(p + 0x200));
        *(int*)(p + 0x2EC) = 0;
        *pFlags &= 0xDF;
    } else {
        *pDecay = fZero;
        *(int*)(p + 0x2EC) = 2;
        if (!nFl)
            ((void (*)(void*))(*(void***)*(char**)(p + 0x200))[0x3D4 / 4])(*(void**)(p + 0x200));
        *pFlags |= 0x20;
    }
}

extern void* sub_8294E030(void* pDst, int nVal, int nSize);          // retail 8294E030 (memset)
extern void sub_82986A98(void* pBody, float* pMtx);                  // retail 82986A98
extern char* g_p82DE3EEC;                                            // retail 82DE3EEC (physics world)
extern float g_f820708BC;                                            // retail 820708BC
extern int g_n8208D6DC;                                              // retail 8208D6DC (visitor vtable)

// retail 822AD2F8 (vtable 820f63a0): shape query against the physics world, returns the visitor hit flag
bool cCharacterController_ProbeShape_822AD2F8(char* p, char** pQuery, float* pVec)
{
    float aMtx[12];
    float aTmp[8];
    float aVec[4];
    char aProbe[0x2C];
    char aVisitor[8];

    for (int i = 0; i < 12; i++)
        aMtx[i] = g_f820ED650;
    sub_8294E030(aMtx, 0xFF, 0x30);
    for (int i = 0; i < 4; i++)
        aTmp[i] = g_f820ED650;
    sub_8294E030(aTmp, 0xFF, 0x10);
    memcpy(aVec, pVec, 16);
    aVec[1] = aVec[1] + g_f820708BC;
    memset(aMtx, 0, 0x30);
    aMtx[0] = g_af820722CC[0];
    aMtx[5] = g_af820722CC[0];
    aMtx[10] = g_af820722CC[0];
    sub_82986A98(*(void**)(p + 0x3E4), aMtx);

    memcpy(aProbe, *(char**)(g_p82DE3EEC + 0x74), 0x2C);
    aProbe[0xC] = 0;
    *(int*)(aProbe + 0x28) = *(int*)aProbe + 0x1A50;
    char* pQ = *pQuery;
    char* pTbl = *(char**)(g_p82DE3EEC + 0x7C);
    char* pBody = *(char**)(p + 0x3E4);
    int nA = ((int (*)(void*))(*(void***)*(char**)(pBody + 0x14))[2])(*(void**)(pBody + 0x14));
    int nB = ((int (*)(void*))(*(void***)pQ)[2])(pQ);
    unsigned char nKind = *(unsigned char*)(pTbl + nA + nB * 32 + 0x190);
    *(int*)aVisitor = (int)&g_n8208D6DC;
    aVisitor[4] = 0;
    typedef void (*ProbeFn)(void*, void*, void*, void*);
    ((ProbeFn)*(void**)(pTbl + nKind * 20 + 0x994))(pQuery, pBody + 0x14, aProbe, aVisitor);
    return aVisitor[4] != 0;
}

extern void sub_829560C8(char* p, char* pArg);                        // retail 829560C8
extern void sub_829550C0(char* p, char* pA, char* pB);                // retail 829550C0

// inlined in retail 822A67F8 / 822A68F0: resolve the head of pArg's chain and test its entry list
static bool cCharacterController_ChainHasObject(char* pChain)
{
    char* pBase = pChain + *(int*)(pChain + 0x10);
    char* pHdr = pBase + 0x14;
    if (*(unsigned char*)(pHdr + 0x18) == 1 && (pHdr + *(int*)(pHdr + 0x10)) != 0)
        return true;
    int nCount = *(int*)(pBase + 0x48);
    bool bFound = false;
    if (nCount > 0) {
        int* pEnt = *(int**)(pBase + 0x44);
        for (int i = 0; i < nCount; ++i, pEnt += 4) {
            if (*pEnt == 0) {
                bFound = true;
                break;
            }
        }
    }
    if (!bFound)
        return false;
    long long aTmp[2];
    return *sub_8213BD00(aTmp, pBase, 0) != 0;
}

// retail 822A67F8 (vtable 820f62d0)
void cCharacterController_ApplyChain_822A67F8(char* p, char* pArg)
{
    char* pTail = *(char**)(pArg + 0x24);
    while (*(char**)(pTail + 0xC) != 0)
        pTail = *(char**)(pTail + 0xC);
    if (cCharacterController_ChainHasObject(pTail))
        sub_829560C8(p, pArg);
}

// retail 822A68F0 (vtable 820f62d8)
void cCharacterController_ApplyChainPair_822A68F0(char* p, char* pA, char* pB)
{
    char* pTailA = *(char**)(pA + 0xC);
    // ORIGINAL BUG: the walk of pA's chain has no effect (result unused)
    while (pTailA != 0 && *(char**)(pTailA + 0xC) != 0)
        pTailA = *(char**)(pTailA + 0xC);
    char* pTail = pB;
    while (*(char**)(pTail + 0xC) != 0)
        pTail = *(char**)(pTail + 0xC);
    if (cCharacterController_ChainHasObject(pTail))
        sub_829550C0(p, pA, pB);
}

// retail 822A69F0 (leaf; caller 822B4100): XZ-plane segment (pA->pB) vs sphere test about pC; r5 unused by retail
bool cCharacterController_SegmentNearPoint_822A69F0(float* pA, float* pC, int nUnused, float* pB, float fRadius)
{
    float fEps = g_af820722CC[4];
    float dx = pB[0] - pA[0];
    float dz = pB[2] - pA[2];
    float fLen2 = dx * dx + 0.0f * 0.0f + dz * dz;
    if (!(fLen2 > fEps))
        return false;
    float fLen = sqrtf(fLen2);
    float fInv = g_af820722CC[0] / fLen;
    float nx = dx * fInv;
    float nz = dz * fInv;
    float fProj = pC[0] * nx + pC[2] * nz;
    float fT = fLen * fProj;
    float fD = fLen * fLen - fT * fT;
    if (!(fD > fEps))
        return false;
    return sqrtf(fD) > fRadius;
}

extern void sub_822BBEB0(void* pArg);                                 // retail 822BBEB0

// accumulate one value into the owner's running sum (double at +0x38 of owner+0x40, count at +0x4A)
static void cCharacterController_AccumulateValue(char* p, double v)
{
    char* pAcc = *(char**)(p + 0x200) + 0x40;
    double fSum = *(double*)(pAcc + 0x38);
    (*(unsigned short*)(pAcc + 0x4A))++;
    *(double*)(pAcc + 0x38) = v + fSum;
}

// retail 822A7BA0: fold the controller's motion state into the owner's running checksum
void cCharacterController_AccumulateState_822A7BA0(char* p)
{
    if (*(char**)(p + 0x200) == 0)
        return;
    char* pObj;
    float* pAvg;
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x208));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x20C));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3E9) >> 6) & 1));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x210));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x214));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x218));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x240));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x244));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x248));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x220));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x224));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x228));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x230));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x234));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x238));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EA) >> 4) & 1));
    pAvg = cCharacterController_GetRingAverage_82317C88(p + 0x80);
    cCharacterController_AccumulateValue(p, pAvg[0]);
    cCharacterController_AccumulateValue(p, pAvg[1]);
    cCharacterController_AccumulateValue(p, pAvg[2]);
    cCharacterController_AccumulateValue(p, (double)*(unsigned int*)(p + 0x204));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x264));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x270));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x274));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x278));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x280));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x284));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x288));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x290));
    if (*(void**)(p + 0x2A0) != 0)
        sub_822BBEB0(*(void**)(p + 0x2A0));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EB) >> 4) & 1));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EB) >> 3) & 1));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EA) >> 2) & 1));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EA) >> 1) & 1));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2B0));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2B4));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2B8));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2C0));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2C4));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2C8));
    cCharacterController_AccumulateValue(p, (double)*(unsigned char*)(p + 0x3EA));
    cCharacterController_AccumulateValue(p, (double)(*(unsigned char*)(p + 0x3EB) >> 7));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EB) >> 6) & 1));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3EB) >> 5) & 1));
    cCharacterController_AccumulateValue(p, (double)((*(unsigned char*)(p + 0x3E9) >> 5) & 1));
    cCharacterController_AccumulateValue(p, (double)*(int*)(p + 0x2EC));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2E8));
    cCharacterController_AccumulateValue(p, (double)(*(unsigned char*)(p + 0x3EA) >> 7));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x2E4));
    pObj = *(char**)(p + 0x294);
    if (pObj != 0) {
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x70));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x60));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x6C));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x34));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x54));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x50));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x5C));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x58));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x68));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0xA4));
    cCharacterController_AccumulateValue(p, (double)*(unsigned short*)(pObj + 0x4));
    cCharacterController_AccumulateValue(p, (double)*(short*)(pObj + 0x6));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x38));
    cCharacterController_AccumulateValue(p, (double)*(int*)(pObj + 0x64));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x40));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x44));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x48));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x10));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x14));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x18));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x20));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x24));
    cCharacterController_AccumulateValue(p, *(float*)(pObj + 0x28));
    }
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x150));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x154));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x158));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x160));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x164));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x168));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x170));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x174));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x178));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x180));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x184));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x188));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x18C));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x190));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x194));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x198));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x19C));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1A0));
    cCharacterController_AccumulateValue(p, (double)*(unsigned char*)(p + 0x1AC));
    cCharacterController_AccumulateValue(p, (double)*(unsigned char*)(p + 0x1AD));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1B0));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1B4));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1B8));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1D0));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1D4));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1D8));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1E0));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1E4));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1E8));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1F0));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1F4));
    cCharacterController_AccumulateValue(p, *(float*)(p + 0x1F8));
    cCharacterController_AccumulateValue(p, (double)*(int*)(p + 0x2A0));

}

// retail 822A6AD0 (static initialiser): fills the box-corner table at 82E52400 used by ClosestPointOnBox
void cCharacterController_InitBoxCornerTable_822A6AD0()
{
    unsigned char* pTbl = g_aBoxCornerTbl_82E52400;
    float fX = g_af8306F480[0];
    float fY = g_af8306F480[1];
    float fZ = g_af8306F480[2];
    float fW = g_af820722CC[0];
    for (int i = 0; i < 8; i++) {
        unsigned char* pE = pTbl + i * 0x20;
        *(float*)(pE + 0x0) = fX;
        *(float*)(pE + 0x4) = fY;
        *(float*)(pE + 0x8) = fZ;
        *(float*)(pE + 0xC) = fW;
        pE[0x13] = 0;
        pE[0x10] = 0;
        pE[0x11] = 0;
        pE[0x12] = 0;
    }
    static const unsigned char aNbr[8][3] = {
        { 1, 3, 4 }, { 0, 2, 5 }, { 1, 3, 6 }, { 0, 2, 7 },
        { 5, 7, 0 }, { 4, 6, 1 }, { 5, 7, 2 }, { 4, 6, 3 }
    };
    for (int i = 0; i < 8; i++) {
        pTbl[i * 0x20 + 0x10] = aNbr[i][0];
        pTbl[i * 0x20 + 0x11] = aNbr[i][1];
        pTbl[i * 0x20 + 0x12] = aNbr[i][2];
    }
    pTbl[0x13] = 3;
}

extern void sub_82981E40(int nMgr, void* pObj);                  // retail 82981E40
extern int Linear_82297E40(int p0);                                   // retail 82297E40 (ragdoll-profile ctor)
extern void cRagdollProfile_DtorBody_82297F10(char* pThis);
extern int TtcRayCast_CastSegment_82494600(const float* pFrom, const float* pTo, int nIgnore, int* pOut, int nOwner, int nUnused, int nArg9);

// retail 822AD060 (vtable 820f6398): ground probe, pushes pPos out of penetrating contacts then ray-checks the result
bool cCharacterController_ProbeGround_822AD060(char* p, float* pPos, float* pOut, float* pVec)
{
    char aProfile[0x40];
    float aMtx[12];
    float aTmp[4];
    float vAcc[4];
    float vRay[4];
    float aStart[4];
    float aEnd[4];
    int aHit[4];

    memcpy(pOut, pVec, 16);
    memcpy(vAcc, pPos, 16);
    Linear_82297E40((int)aProfile);
    char* pBody = *(char**)(p + 0x3E4);
    sub_82981E40((int)g_p82DE3EEC, pBody);

    for (int i = 0; i < 12; i++)
        aMtx[i] = g_f820ED650;
    sub_8294E030(aMtx, 0xFF, 0x30);
    for (int i = 0; i < 4; i++)
        aTmp[i] = g_f820ED650;
    sub_8294E030(aTmp, 0xFF, 0x10);
    memcpy(vRay, pPos, 16);
    vRay[1] = vRay[1] + g_f820708BC;
    memcpy(aTmp, vRay, 16);
    memset(aMtx, 0, 0x30);
    aMtx[0] = g_f820722DC;
    aMtx[5] = g_f820722DC;
    aMtx[10] = g_f820722DC;
    sub_82986A98(*(void**)(p + 0x3E4), aMtx);

    *(int*)(aProfile + 0x14) = 0;
    *(float*)(aProfile + 4) = g_f820708BC;
    ((void (*)(void*, void*))(*(void***)pBody)[0x34 / 4])(pBody, aProfile);

    int nCount = *(int*)(aProfile + 0x14);
    int nHits = 0;
    if (nCount > 0) {
        float* pEnt = (float*)(*(char**)(aProfile + 0x10) + 0x1C);
        for (int i = 0; ; i++, pEnt += 12) {
            if (*pEnt < g_f820722DC) {
                float fDepth = -*pEnt;
                const float* pNrm = pEnt - 3;
                vAcc[0] = pNrm[0] * fDepth + vAcc[0];
                vAcc[1] = pNrm[1] * fDepth + vAcc[1];
                vAcc[2] = pNrm[2] * fDepth + vAcc[2];
                vAcc[3] = pNrm[3] * fDepth + vAcc[3];
                nHits++;
            }
            if (i > 0x32 || i + 1 >= nCount)
                break;
        }
    }
    if (nHits > 0) {
        aStart[0] = pVec[0];
        aStart[1] = pVec[1];
        aStart[2] = pVec[2];
        aEnd[0] = vAcc[0];
        aEnd[1] = vAcc[1];
        aEnd[2] = vAcc[2];
        if (!TtcRayCast_CastSegment_82494600(aEnd, aStart, 0x10068701, aHit, 0, 0, 0))
            memcpy(pOut, vAcc, 16);
    }
    sub_82981F68((int)g_p82DE3EEC, pBody);
    cRagdollProfile_DtorBody_82297F10(aProfile);
    return true;
}

// retail 822AF8C8 (PROVISIONAL name): re-initialises the controller and latches a movement direction (pDir, 16-byte
// aligned vec) into the +0x230/+0x240/+0x270/+0x280 slots, stores its XZ length (y zeroed) at +0x260/+0x264.
void cCharacterController_SetMoveDirection_822AF8C8(char* p, float* pDir)
{
    float aXZ[4];
    aXZ[0] = pDir[0];
    aXZ[2] = pDir[2];
    aXZ[1] = g_af820722CC[4];
    sub_822A9DA8(p);
    float fLen = sqrtf(aXZ[0] * aXZ[0] + aXZ[1] * aXZ[1] + aXZ[2] * aXZ[2]);
    memcpy(p + 0x280, pDir, 16);
    *(float*)(p + 0x290) = g_af820722CC[0];
    memcpy(p + 0x230, pDir, 16);
    memcpy(p + 0x240, pDir, 16);
    memcpy(p + 0x270, p + 0x240, 16);
    float aD[4];
    aD[0] = *(float*)(p + 0x240);
    aD[1] = *(float*)(p + 0x244);
    aD[2] = *(float*)(p + 0x248);
    aD[3] = 0.0f;
    memcpy(p + 0x160, aD, 16);
    memcpy(p + 0xB0, p + 0x160, 16);
    *(unsigned char*)(p + 0x81) = 1;
    *(unsigned char*)(p + 0x82) = 1;
    *(float*)(p + 0x260) = fLen;
    *(float*)(p + 0x264) = fLen;
}

extern float sub_822B08C0(char* p);
extern float g_f8207047C; // retail 8207047C
extern float g_f82071E30; // retail 82071E30
extern float g_f820EDB24; // retail 820EDB24

// retail 822AFB20 (PROVISIONAL name): when pObj is a vehicle (trait 8309E218), pushes it along +Y with an impulse scaled by
// the controller's +0x174 value, sub_822B08C0 and the +0x1CC link's vtbl+0x16C scalar, through pObj's vtbl+0x338.
void cCharacterController_PushVehicle_822AFB20(char* p, char* pObj, int nArg, float fForce)
{
    if (((char (*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, g_n8309E218) == 0)
        return;
    float fScale = *(float*)(p + 0x174);
    float fImpulse = sub_822B08C0(p) * fScale * g_f8207047C;
    int nLink = *(int*)(p + 0x1CC);
    char* pLink = nLink ? (char*)(nLink - 0x20) : 0;
    float fS = ((float(*)(char*))(*(void***)pLink)[0x16C / 4])(pLink);
    if (fS < g_f82071E30)
        fImpulse = fS * g_f820EDB24 * fImpulse;
    float aV[4];
    aV[0] = g_f820722DC;
    aV[1] = fImpulse;
    aV[2] = g_f820722DC;
    aV[3] = g_f820722DC;
    ((void(*)(char*, int, float*, int, float))(*(void***)pObj)[0x338 / 4])(pObj, 0, aV, nArg, fForce);
}

extern int g_n83098230; // retail 83098230 (trait pointer)

// retail 822B08C0 (PROVISIONAL name): reach scalar - the +0x1534 link's vtbl+0x16C value, plus the +0x15D4 link's value when
// the +0x1551 bit 5 flag is set and that link has trait 83098230.
float sub_822B08C0(char* p)
{
    char* pChar = *(char**)(p + 0x200);
    if ((*(unsigned char*)(pChar + 0x1551) & 0x20) != 0)
    {
        char* pLink = *(char**)(pChar + 0x15D4);
        if (pLink != 0 && ((char (*)(void*, int))(*(void***)(pLink + 0x34))[1])(pLink + 0x34, g_n83098230) != 0)
        {
            float fA = ((float(*)(char*))(*(void***)pLink)[0x16C / 4])(pLink);
            char* pB = *(char**)(pChar + 0x1534);
            return ((float(*)(char*))(*(void***)pB)[0x16C / 4])(pB) + fA;
        }
    }
    char* pB = *(char**)(pChar + 0x1534);
    return ((float(*)(char*))(*(void***)pB)[0x16C / 4])(pB);
}

extern int g_n8319BB3C;  // retail 8319BB3C (trait pointer)
extern int g_n82E523F0;  // retail 82E523F0 (trait pointer)
extern float g_f82072F40; // retail 82072F40
extern float g_f820709BC; // retail 820709BC

// retail 822B0108 (PROVISIONAL name): drives a non-excluded object (not trait 8319BB3C / 82E523F0) with a -Y force
// (+0x244 * owner vtbl+0x16C scalar * 82072F40 / object's vtbl+0x16C mass); vehicles take the vector as-is, others scaled by 820709BC.
void sub_822B0108(char* p, char* pObj, int nArg)
{
    if (*(int*)(p + 0x1CC) == 0 || *(int*)(p + 0x1CC) - 0x20 == 0)
        return;
    void** pVt = *(void***)(pObj + 0x34);
    if (((char (*)(void*, int))pVt[1])(pObj + 0x34, g_n8319BB3C) != 0)
        return;
    if (((char (*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, g_n82E523F0) != 0)
        return;
    if (((char (*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, g_n8319BB3C) != 0)
        return;
    char* pOwner = *(char**)(p + 0x200);
    float fA = *(float*)(p + 0x244);
    float fOwn = ((float(*)(char*))(*(void***)pOwner)[0x16C / 4])(pOwner);
    float fForce = fOwn * fA * g_f82072F40;
    float fMass = ((float(*)(char*))(*(void***)pObj)[0x16C / 4])(pObj);
    float fDown = g_f820722DC;
    float aV[4];
    aV[0] = fDown;
    aV[1] = -(fForce / fMass);
    aV[2] = fDown;
    aV[3] = fDown;
    if (((char (*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, g_n8309E218) != 0)
    {
        ((void(*)(char*, float*, int))(*(void***)pObj)[0x340 / 4])(pObj, aV, nArg);
    }
    else
    {
        float fS = g_f820709BC;
        aV[0] *= fS;
        aV[1] *= fS;
        aV[2] *= fS;
        aV[3] *= fS;
        ((void(*)(char*, float*, int))(*(void***)pObj)[0x340 / 4])(pObj, aV, nArg);
    }
}

extern char sub_822B2DA0(char* p, int nArg);
// retail 822B0988 (PROVISIONAL name): releases the sub-objects and rebuilds the body at +0x294 from its two cached vectors,
// preserving the vector at +0x20 across the rebuild
void cCharacterController_RebuildBody_822B0988(char* p)
{
    __vector4 vA = *reinterpret_cast<__vector4*>(sub_829D3550(*reinterpret_cast<void**>(p + 0x294)));
    __vector4 vB = *reinterpret_cast<__vector4*>(sub_829D3578(*reinterpret_cast<void**>(p + 0x294)));
    __vector4 vSaved = *reinterpret_cast<__vector4*>(*reinterpret_cast<char**>(p + 0x294) + 0x20);
    sub_822A8BC8(p, 0);
    sub_822A8FA0(p, 0, 0);
    char* pBody = *reinterpret_cast<char**>(p + 0x294);
    sub_829D3560(pBody, &vA);
    *reinterpret_cast<__vector4*>(pBody + 0x20) = __vxor(*reinterpret_cast<__vector4*>(pBody + 0x20), *reinterpret_cast<__vector4*>(pBody + 0x20));
    sub_829D3580(*reinterpret_cast<void**>(p + 0x294), &vB);
    *reinterpret_cast<__vector4*>(*reinterpret_cast<char**>(p + 0x294) + 0x20) = vSaved;
}

// retail 822B0A58 (PROVISIONAL name): syncs the controller's mode bits (+0x3E8 / +0x3E9 / +0x3EA / +0x3EB) with the owner
// character's flags (+0x18C0, +0x18C3, +0x18C6, +0x1551, +0x234D, +0x141C link) and calls 822B0988 when any changed.
void sub_822B0A58(char* p)
{
    bool bChanged = false;
    char* c = *(char**)(p + 0x200);
    if ((*(unsigned char*)(c + 0x18C0) & 1) != 0)
    {
        unsigned char v = *(unsigned char*)(p + 0x3EB);
        if ((v & 0x80) == 0)
        {
            *(unsigned char*)(p + 0x3EB) = (v & 0x7F) | 0x80;
            bChanged = true;
        }
    }
    else if ((*(unsigned char*)(p + 0x3EB) & 0x80) != 0)
    {
        if (sub_822B2DA0(p, 0))
        {
            *(unsigned char*)(p + 0x3EB) &= 0x7F;
            bChanged = true;
        }
    }
    c = *(char**)(p + 0x200);
    unsigned char v = *(unsigned char*)(p + 0x3EB);
    bool bMed = (v & 0x40) != 0;
    if ((*(unsigned char*)(c + 0x18C6) & 4) != 0)
    {
        if (!bMed)
        {
            *(unsigned char*)(p + 0x3EB) = v | 0x40;
            *(unsigned char*)(p + 0x3EA) |= 1;
            bChanged = true;
        }
    }
    else if (bMed)
    {
        *(unsigned char*)(p + 0x3EB) = v & 0xBF;
        *(unsigned char*)(p + 0x3EA) &= 0xFE;
        bChanged = true;
    }
    bool bFlag = (*(unsigned char*)(c + 0x1551) & 0x20) != 0;
    unsigned char t = *(unsigned char*)(p + 0x3E9);
    if (!bFlag)
    {
        if ((t & 0x80) != 0)
        {
            *(unsigned char*)(p + 0x3E9) = t & 0x7F;
            bChanged = true;
        }
    }
    else if ((*(unsigned char*)(c + 0x18C3) & 0x40) != 0 && (t & 0x80) == 0)
    {
        *(unsigned char*)(p + 0x3E9) = (t & 0x7F) | 0x80;
        bChanged = true;
    }
    unsigned char b = 0;
    bool bStore = true;
    int nLink = *(int*)(c + 0x141C);
    if ((*(unsigned char*)(c + 0x234D) & 0x80) != 0 && nLink != 0 && nLink - 0x20 != 0)
    {
        b = *(unsigned char*)((nLink - 0x20) + 0xA88);
        bool bOld = *(unsigned char*)(p + 0x3E8) != 0;
        if (b != 0)
        {
            if (!bOld)
                bChanged = true;
            else
                bStore = false;
        }
        else
        {
            if (bOld)
                bChanged = true;
            else
                bStore = false;
        }
    }
    if (bStore)
        *(unsigned char*)(p + 0x3E8) = b;
    if (bChanged)
        cCharacterController_RebuildBody_822B0988(p);
}

extern int g_n8309820C; // retail 8309820C (trait pointer)
extern float g_Vec8306F4A0[4]; // retail 8306F4A0
extern float g_Vec8306F480[4]; // retail 8306F480
extern int ShapeCast_82496770(int a, int b, int unused, int c, int d, int e, int f, int g, float fRadius);

// retail 822B2DA0 (PROVISIONAL name): clearance test used by the mode-bit sync - returns 1 when the shape cast over the
// controller's column (or only the base when +0x3E9 bit 6 is clear -> returns 0) finds nothing, 0 on a hit.
char sub_822B2DA0(char* p, int nOut)
{
    float fOne = g_af820722CC[0];
    if (nOut)
    {
        *(float*)(nOut + 0x30) = fOne;
        *(int*)nOut = 0;
    }
    if ((*(unsigned char*)(p + 0x3E9) & 0x40) == 0)
        return 0;
    float aTop[4], aBot[4];
    aTop[3] = fOne;
    aTop[0] = *(float*)(p + 0x150);
    aBot[0] = aTop[0];
    float fY = *(float*)(p + 0x154);
    aTop[2] = *(float*)(p + 0x158);
    aBot[2] = aTop[2];
    float fH = sub_822ABD70(p);
    unsigned char fl = *(unsigned char*)(p + 0x3EB);
    if ((fl & 0x80) != 0)
        fH = (*(float*)(p + 0x190) - *(float*)(p + 0x19C)) + fH;
    else if ((fl & 0x40) != 0)
        fH = (*(float*)(p + 0x190) - (fH - fY)) + fH;
    *(int*)p = 0;
    memcpy(p + 0x10, g_Vec8306F4A0, 16);
    memcpy(p + 0x20, g_Vec8306F480, 16);
    *(float*)(p + 0x30) = g_f820722DC;
    float fR = *(float*)(p + 0x18C) * g_f8207047C;
    aTop[1] = fY + fR;
    aBot[1] = (fH + g_f8206F394) - fR;
    char* pOwner = *(char**)(p + 0x200);
    char* pIgnore = *(char**)(pOwner + 0x15D4);
    char* pSel = pOwner; // ORIGINAL BUG: with no +0x15D4 link the retail leaves the owner (r11) as the ignore object
    if (pIgnore != 0)
        pSel = ((char (*)(void*, int))(*(void***)(pIgnore + 0x34))[1])(pIgnore + 0x34, g_n8309820C) != 0 ? pIgnore : 0;
    int nBody = *(int*)(p + 0x298);
    int nBodyArg = nBody ? nBody + 0x14 : 0;
    char bHit = (char)ShapeCast_82496770((int)aTop, (int)aBot, 0, 0x217AFF57, nOut, nBodyArg, (int)pSel, 0, fR);
    return bHit ? 0 : 1;
}

// retail 822B2BD0 (PROVISIONAL name): like 822B2DA0 but casts from the owner's vtbl+0x154 position down to the column top
// (returns 1 when clear, 0 on a hit or when +0x3E9 bit 6 is clear / the 822B2DA0 pre-check fails in fast mode).
char sub_822B2BD0(char* p, int nOut)
{
    if (nOut)
    {
        *(int*)nOut = 0;
        *(float*)(nOut + 0x30) = g_af820722CC[0];
    }
    if ((*(unsigned char*)(p + 0x3E9) & 0x40) == 0)
        return 0;
    if ((*(unsigned char*)(p + 0x3EB) & 0x80) != 0 && sub_822B2DA0(p, nOut) == 0)
        return 0;
    char* pOwner = *(char**)(p + 0x200);
    float fZero = g_f820722DC;
    float aA[4];
    float aB[4];
    aA[0] = fZero;
    aA[1] = fZero;
    aA[2] = fZero;
    aB[0] = fZero;
    aB[2] = fZero;
    ((void(*)(char*, float*))(*(void***)pOwner)[0x154 / 4])(pOwner, aA);
    memcpy(aB, aA, 16);
    float fH = sub_822ABD70(p);
    float fR = *(float*)(p + 0x18C) * g_f8207047C;
    *(int*)p = 0;
    memcpy(p + 0x10, g_Vec8306F4A0, 16);
    aA[1] = aA[1] - fR;
    memcpy(p + 0x20, g_Vec8306F480, 16);
    *(float*)(p + 0x30) = fZero;
    aB[1] = (fH + g_f8206F394) - fR;
    char* pSel = pOwner; // ORIGINAL BUG: with no +0x15D4 link the retail leaves the owner as the ignore object
    char* pIgnore = *(char**)(pOwner + 0x15D4);
    if (pIgnore != 0)
        pSel = ((char (*)(void*, int))(*(void***)(pIgnore + 0x34))[1])(pIgnore + 0x34, g_n8309820C) != 0 ? pIgnore : 0;
    int nBody = *(int*)(p + 0x298);
    int nBodyArg = nBody ? nBody + 0x14 : 0;
    char bHit = (char)ShapeCast_82496770((int)aA, (int)aB, 0, 0x217AFF57, nOut, nBodyArg, (int)pSel, 0, fR);
    return bHit ? 0 : 1;
}

extern float g_f82071A84; // retail 82071A84

// retail 822B2FF0 (PROVISIONAL name): sweeps the controller's +0x298 body from pFrom to pTo through its vtbl+0x30, restoring the body
// matrix afterwards; true when either result record (pOut, pOut2) reports a positive hit count at +0x14.
bool sub_822B2FF0(char* p, float* pFrom, float* pTo, char* pOut, char* pOut2)
{
    char* pBody = *(char**)(p + 0x298);
    float aMtx[16];
    float aA[4];
    float aB[4];
    float fZero = g_f820ED650;
    for (int i = 0; i < 16; i++)
        aMtx[i] = fZero;
    memcpy(aMtx, pBody + 0x70, 0x40);
    *(int*)(pOut + 0x14) = 0;
    *(float*)(pOut + 4) = g_f82071A84;
    memcpy(aA, pFrom, 16);
    memcpy(aB, pTo, 16);
    ((void(*)(char*, float*, float*, char*, char*))(*(void***)pBody)[0x30 / 4])(pBody, aA, aB, pOut, pOut2);
    sub_82986A98(pBody, aMtx);
    if (*(int*)(pOut + 0x14) > 0)
        return true;
    return pOut2 != 0 && *(int*)(pOut2 + 0x14) > 0;
}

extern char* ShapeCast_FindHit_82497AB8(char* pResult, int nUnused, char* pFilter);
extern int ShapeCast_HitVector_82497620(char* pHit, float* pOut);
extern void sub_822B32E0(char* p, float* pFrom, float* pTo, char* pHit, char* pHitOut);
extern float g_f82070428; // retail 82070428

// retail 822B3140 (PROVISIONAL name): sweeps the +0x298 body from pFrom to pTo with a ragdoll-profile result, restoring the body
// matrix afterwards; returns true on a hit (fills pVecOut with the surface vector and pHitOut via 822B32E0).
bool sub_822B3140(char* p, float* pFrom, float* pTo, char* pHitOut, char* pFilter, float* pVecOut)
{
    char* pBody = *(char**)(p + 0x298);
    char aProfile[0x40];
    float aMtx[16];
    float aFrom[4];
    float aTo[4];
    float aMid[4];
    float fZero = g_f820ED650;
    for (int i = 0; i < 16; i++)
        aMtx[i] = fZero;
    memcpy(aMtx, pBody + 0x70, 0x40);
    memcpy(aFrom, pFrom, 16);
    memcpy(aTo, pTo, 16);
    aMid[0] = g_f82070428;
    aMid[1] = g_f82070428;
    Linear_82297E40((int)aProfile);
    *(float*)(aProfile + 4) = g_f82071A84;
    *(int*)(aProfile + 0x14) = 0;
    ((void(*)(char*, float*, float*, char*, int))(*(void***)pBody)[0x30 / 4])(pBody, aFrom, aTo, aProfile, 0);
    bool bHit = false;
    char* pHit = ShapeCast_FindHit_82497AB8(aProfile, 0, pFilter);
    if (pHit != 0)
    {
        bHit = true;
        if (pVecOut)
            ShapeCast_HitVector_82497620(pHit, pVecOut);
        if (pHitOut)
            sub_822B32E0(p, aFrom, aTo, pHit, pHitOut);
    }
    sub_82986A98(pBody, aMtx);
    cRagdollProfile_DtorBody_82297F10(aProfile);
    return bHit;
}

extern int sub_8248C698(void* pArg, int nHandle, int nA, int nB, int nC); // retail 8248C698
extern float g_f820ED5E0; // retail 820ED5E0

// inlined in retail 822B3530 / 822B36C0: drops one reference on a queued motion record (u16 count at +4, live count at +6)
static void cCharacterController_ReleaseMotion(char* pRec)
{
    if (*(unsigned short*)(pRec + 4) != 0)
    {
        short nRef = (short)(*(short*)(pRec + 6) - 1);
        *(short*)(pRec + 6) = nRef;
        if (nRef == 0)
            ((void(*)(char*, int))(**(void***)pRec))(pRec, 1);
    }
}

// builds the identity-rotation request record with its position vector at +0x30 (inlined in 822B3530 / 822B36C0)
static void cCharacterController_InitMotionRequest(float* pMtx, const float* pPos)
{
    float fZero = g_f820ED650;
    for (int i = 0; i < 12; i++)
        pMtx[i] = fZero;
    sub_8294E030(pMtx, 0xFF, 0x30);
    memcpy(pMtx + 12, pPos, 16);
    memset(pMtx, 0, 0x30);
    pMtx[0] = g_af820722CC[0];
    pMtx[5] = g_af820722CC[0];
    pMtx[10] = g_af820722CC[0];
}

// retail 822B3530 (PROVISIONAL name): queues a simple motion, then submits a positioned request against it (position raised by 820ED5E0)
int sub_822B3530(char* p, float* pPos, float f1, float f2, int nA, int nB)
{
    char* pHandle = cCharacterController_QueueMotionSimple_822A8ED8(f2, f1);
    float aPos[4];
    memcpy(aPos, pPos, 16);
    aPos[1] = aPos[1] + g_f820ED5E0;
    float aMtx[16];
    cCharacterController_InitMotionRequest(aMtx, aPos);
    int nRes = sub_8248C698(aMtx, (int)pHandle, nA, 0, nB);
    cCharacterController_ReleaseMotion(pHandle);
    return nRes;
}

// retail 822B36C0 (PROVISIONAL name): queues the standard motion, then submits a positioned request tagged with the owner's
// vtbl+0x2C0 value (high half) and the +0x204 value (low half)
int sub_822B36C0(char* p, float* pPos, int nArg)
{
    char* pHandle = cCharacterController_QueueMotion_822A8DA0(p);
    char* pOwner = *(char**)(p + 0x200);
    int nLow = *(int*)(p + 0x204);
    int nHigh = ((int(*)(char*))(*(void***)pOwner)[0x2C0 / 4])(pOwner);
    float aMtx[16];
    cCharacterController_InitMotionRequest(aMtx, pPos);
    int nRes = sub_8248C698(aMtx, (int)pHandle, (nHigh << 16) | nLow, 0, nArg);
    cCharacterController_ReleaseMotion(pHandle);
    return nRes;
}

extern float g_f82071E88; // retail 82071E88
extern char sub_822B3C30(char* p, float* pPos, char* pProfile);

// retail 822B3B30 (PROVISIONAL name): gathers contacts around pPos (822B3C30) and accumulates the push-out vector: for each of up
// to 0x34 contacts (0x30-byte entries, penetration depth at +0x1C, normal at +0x10) with depth below -82071E88 adds normal * excess
bool sub_822B3B30(char* p, float* pPos, float* pOut)
{
    char aProfile[0x40];
    Linear_82297E40((int)aProfile);
    memcpy(pOut, pPos, 16);
    if (!sub_822B3C30(p, pPos, aProfile))
    {
        cRagdollProfile_DtorBody_82297F10(aProfile);
        return false;
    }
    int nCount = *(int*)(aProfile + 0x14);
    char* pEnt = *(char**)(aProfile + 0x10);
    float aAcc[4];
    memcpy(aAcc, pPos, 16);
    int nUsed = 0;
    for (int i = 0; i < nCount; i++, pEnt += 0x30)
    {
        float fDepth = *(float*)(pEnt + 0x1C);
        if (fDepth < g_f820722DC)
        {
            fDepth = -fDepth;
            if (fDepth > g_f82071E88)
            {
                float fS = fDepth - g_f82071E88;
                float* pN = (float*)(pEnt + 0x10);
                aAcc[0] = pN[0] * fS + aAcc[0];
                aAcc[1] = pN[1] * fS + aAcc[1];
                aAcc[2] = pN[2] * fS + aAcc[2];
                aAcc[3] = pN[3] * fS + aAcc[3];
                nUsed++;
            }
        }
        if (i > 0x32)
            break;
    }
    if (nUsed > 0)
    {
        memcpy(pOut, aAcc, 16);
        cRagdollProfile_DtorBody_82297F10(aProfile);
        return true;
    }
    cRagdollProfile_DtorBody_82297F10(aProfile);
    return false;
}

extern void sub_82986B40(void* pBody, void* pMatrix); // retail 82986B40: set body transform (retail also passes f1 = 0.0)

// retail 822B3C30 (PROVISIONAL name): moves the +0x298 body to pPos (raised by the +0x294 object's +0x58), lets it collect contacts
// into pProfile through its vtbl+0x34, restores the old matrix; true when any contact was found
char sub_822B3C30(char* p, float* pPos, char* pProfile)
{
    char* pBody = *(char**)(p + 0x298);
    char* pAux = *(char**)(p + 0x294);
    float aMtx[16];
    float aPos[4];
    float fZero = g_f820ED650;
    for (int i = 0; i < 16; i++)
        aMtx[i] = fZero;
    memcpy(aMtx, pBody + 0x70, 0x40);
    memcpy(aPos, pPos, 16);
    aPos[1] = *(float*)(pAux + 0x58) + aPos[1];
    sub_82986B40(pBody, aPos);
    *(float*)(pProfile + 4) = g_f82071A84;
    *(int*)(pProfile + 0x14) = 0;
    ((void(*)(char*, char*))(*(void***)pBody)[0x34 / 4])(pBody, pProfile);
    sub_82986A98(pBody, aMtx);
    return *(int*)(pProfile + 0x14) > 0;
}

// ---------------------------------------------------------------------------
// 822B28D0: walk-target probe. Horizontal distance gate, then two shape casts.
// ---------------------------------------------------------------------------
extern float g_f820EDC6C; // retail 820EDC6C
extern float g_f820EDC68; // retail 820EDC68
extern float g_f820ED7E0; // retail 820ED7E0
extern float g_f82071E78; // retail 82071E78
extern float g_f82071E7C; // retail 82071E7C

bool sub_822B28D0(char* p, float* pPos)
{
    bool bOk = true;
    float fX = *(float*)(p + 0x150);
    float fY = *(float*)(p + 0x154);
    float fZ = *(float*)(p + 0x158);
    float aDiff[4];
    char* pLink = *(char**)(p + 0x2A0);
    if (*(unsigned char*)(pLink + 0x12) != 0) {
        float* pNew = cCharacterController_GetRingAverage_82317C88(pLink + 0x10);
        aDiff[0] = pNew[0] - fX;
        aDiff[1] = pNew[1] - fY;
        aDiff[2] = pNew[2] - fZ;
    } else {
        aDiff[0] = pPos[0] - fX;
        aDiff[1] = pPos[1] - fY;
        aDiff[2] = pPos[2] - fZ;
    }
    aDiff[1] = g_f820722DC;
    float fDot = aDiff[0] * aDiff[0] + aDiff[1] * aDiff[1] + aDiff[2] * aDiff[2];
    if (fDot < g_f82071E7C)
        bOk = false;
    if (!bOk)
        return bOk;

    char* pOwner = *(char**)(p + 0x200);
    float fHalf = *(float*)(*(char**)(pOwner + 0x4D0) + 0x204);
    if ((*(unsigned char*)(pOwner + 0x18C8) & 0x80) != 0)
        fHalf = g_af820722CC[0];
    float fOne = g_af820722CC[0];
    unsigned char bMode = *(unsigned char*)(p + 0x3EB);
    float fBase = fY - (fHalf + g_f820EDC6C);
    float fReach;
    if ((bMode & 0x80) != 0)
        fReach = *(float*)(p + 0x19C);
    else if ((bMode & 0x40) != 0)
        fReach = g_f820709BC;
    else
        fReach = *(float*)(p + 0x190);

    float aEnd[4];
    float aStart[4];
    float aEnd2[4];
    aEnd[0] = fX;
    aEnd[1] = fReach * g_f8207047C + fY;
    aEnd[2] = fZ;
    aEnd[3] = fOne;
    aStart[0] = fX;
    aStart[1] = fBase + g_f820ED7E0;
    aStart[2] = fZ;
    aStart[3] = fOne;
    aEnd2[0] = fX;
    aEnd2[1] = fBase + g_f820EDC68;
    aEnd2[2] = fZ;
    aEnd2[3] = fOne;

    *(int*)p = 0;
    memcpy(p + 0x10, g_Vec8306F4A0, 16);
    memcpy(p + 0x20, g_Vec8306F480, 16);
    *(float*)(p + 0x30) = g_f820722DC;
    if ((char)ShapeCast_82496770((int)aEnd, (int)aStart, (int)(p + 0x20), 0x28701, (int)p, 0,
                                 *(int*)(p + 0x200), 0, g_f8206F394) != 0)
        return false;
    char bHit = (char)ShapeCast_82496770((int)aEnd, (int)aEnd2, (int)(p + 0x20), 0x2178F857, (int)p, 0,
                                         *(int*)(p + 0x200), 0, g_f82071E78);
    return bHit == 0;
}

// retail 82297868: PROVISIONAL name; default-initialises the controller state block (position, velocity, up vector, limits).
void cCharacterController_InitState_82297868(float* p)
{
    for (int i = 0; i < 8; i++)
        p[i] = 0.0f;
    p[0xC] = 0.0f;
    p[0xD] = 1.0f;
    p[0xE] = 0.0f;
    p[0xF] = 0.0f;
    *(int*)(p + 0x12) = 0;
    p[8] = 1.0f;
    *(int*)(p + 0x15) = 4;
    p[9] = 0.0f;
    p[0xA] = 0.1f;
    p[0x10] = 0.0f;
    p[0x11] = 0.0f;
    p[0x13] = 0.05f;
    p[0x14] = 1.0f;
    p[0x16] = 10.0f;
    p[0x17] = FLT_MAX;
    p[0x18] = 0.0f;
    p[0x19] = 1.5707964f;
    p[0x1A] = 1.0f;
}

void sub_822B0108(char* p, char* pObj, int nArg);
extern void sub_822AFC20(char* p, char* pObj, int nArg); // retail 822AFC20

// retail 822AF9C0. PROVISIONAL name: push or drive the tracked object (+0x1CC), or drop it from its list
void cCharacterController_UpdatePush_822AF9C0(char* p, float fForce, int nUnused, char bPush)
{
    char* pNode = p + 0x1C0;
    if (*(int*)(pNode + 0xC) == 0 || *(int*)(pNode + 0xC) - 0x20 == 0) {
        return;
    }
    if (bPush) {
        int nLink = *(int*)(pNode + 0xC);
        if (p[0x3EA] & 8) {
            cCharacterController_PushVehicle_822AFB20(p, nLink ? (char*)(nLink - 0x20) : 0, (int)(p + 0x150), fForce);
        } else {
            sub_822B0108(p, nLink ? (char*)(nLink - 0x20) : 0, (int)(p + 0x150));
        }
    } else if (p[0x3EA] & 8) {
        int nLink = *(int*)(pNode + 0xC);
        sub_822AFC20(p, nLink ? (char*)(nLink - 0x20) : 0, (int)(p + 0x150));
    } else {
        if (*(int*)(pNode + 0xC) != 0) {
            *(int*)(*(char**)(pNode + 8) + 4) = *(int*)(pNode + 4);
            *(int*)(*(char**)(pNode + 4) + 8) = *(int*)(pNode + 8);
        }
        *(int*)(pNode + 0xC) = 0;
    }
}
