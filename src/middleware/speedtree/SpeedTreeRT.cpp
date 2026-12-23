// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\SpeedTreeRT.cpp
#include "fundamental/Memory.h"
#include <string.h>

struct sSpeedTreeStr // inlined MSVC8 std::string layout (0x1C)
{
    int pad;
    union { char buf[16]; char* ptr; } u;
    unsigned int size;
    unsigned int cap;
};

extern int sub_82726F90(void* pStream);
extern sSpeedTreeStr* sub_827271F0(sSpeedTreeStr* pOut, void* pStream);

extern const char* g_szUnknown82D02028; // retail 82D02028: last error text
extern void sub_82A25DD0(void* pEngine, int nValue);

// retail 827205E8 PROVISIONAL name: CSpeedTreeRT::SetBranchWindMethod (tree +0x4 = branch engine, +0x10 = parameter block).
void SpeedTreeRT_SetBranchWindMethod_827205E8(char* pThis, int nMethod)
{
    if (pThis[0x59] == 0)
    {
        char* pEngine = *(char**)(pThis + 4);
        char* pParams = *(char**)(pThis + 0x10);
        if (nMethod == 2 && *(int*)(pParams + 8) == 1)
        {
            pEngine[0x12] = 0;
            sub_82A25DD0(pEngine, 0);
        }
        *(int*)(*(char**)(pThis + 0x10) + 8) = nMethod;
        *(bool*)(*(char**)(pThis + 4) + 8) = nMethod != 2;
        *(int*)(*(char**)(pThis + 4) + 0x14) = nMethod;
    }
    else
    {
        g_szUnknown82D02028 = "SetBranchWindMethod() has no effect after Compute() has been called";
    }
}

// retail 82720698 PROVISIONAL name: CSpeedTreeRT::SetFrondWindMethod (frond engine at +0x6C, parameter block +0x10).
void SpeedTreeRT_SetFrondWindMethod_82720698(char* pThis, int nMethod)
{
    if (pThis[0x59] == 0)
    {
        char* pEngine = *(char**)(pThis + 0x6C);
        char* pParams = *(char**)(pThis + 0x10);
        if (nMethod == 2 && *(int*)(pParams + 0xC) == 1)
        {
            pEngine[0x12] = 0;
            sub_82A25DD0(pEngine, 0);
        }
        *(int*)(*(char**)(pThis + 0x10) + 0xC) = nMethod;
        *(bool*)(*(char**)(pThis + 0x6C) + 8) = nMethod != 2;
        *(int*)(*(char**)(pThis + 0x6C) + 0x14) = nMethod;
    }
    else
    {
        g_szUnknown82D02028 = "SetFrondWindMethod() has no effect after Compute() has been called";
    }
}

// retail 827222E0: PROVISIONAL name; skip tokens until the 0x4A39 terminator, duplicating each 0x4A3A string payload
void SpeedTreeRT_SkipStrings_827222E0(void* unused, void* pStream)
{
    int tok = sub_82726F90(pStream);
    for (;;)
    {
        if (tok == 0x4A3A)
        {
            sSpeedTreeStr tmp;
            sSpeedTreeStr* p = sub_827271F0(&tmp, pStream);
            const char* pSrc = (p->cap >= 16) ? p->u.ptr : p->u.buf;
            const char* pEnd = pSrc;
            while (*pEnd++ != 0) {}
            unsigned int n = (unsigned int)(pEnd - pSrc);
            // ORIGINAL BUG: duplicated buffer is leaked
            void* pDup = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\SpeedTreeRT.cpp", 0xE1F) char[n];
            memcpy(pDup, pSrc, n);
            if (tmp.cap >= 16)
                operator delete(tmp.u.ptr);
            tmp.cap = 15;
            tmp.size = 0;
            tmp.u.buf[0] = 0;
        }
        tok = sub_82726F90(pStream);
        if (tok == 0x4A39)
            break;
    }
}

extern void sub_8273FFB0(void* pRandom, int nSeed);
extern double sub_8273FF68(double fMin, double fMax, void* pRandom);

// retail 82724938 PROVISIONAL name: seeds the tree (0 = random seed from the generator, 1 = keep, else use the value).
void SpeedTreeRT_SetSeed_82724938(char* pThis, int nSeed)
{
    if (nSeed == 0)
    {
        sub_8273FFB0(pThis + 0x30, -1);
        double fRandom = sub_8273FF68(2.0, 1000000.0, pThis + 0x30);
        *(int*)(pThis + 0xA0) = (int)fRandom;
    }
    else if (nSeed != 1)
    {
        *(int*)(pThis + 0xA0) = nSeed;
    }
}

// retail 8271FF38 - PROVISIONAL name: lazily builds the table of n floats (1.0 + i * step) at +0x2C
float* SpeedTreeRT_GetStepTable_8271FF38(char* pThis)
{
    if (*(float**)(pThis + 0x2C) == 0)
    {
        unsigned n = *(unsigned*)(**(char***)pThis + 0x10C) & 0xFFFF;
        float* pTable = (float*)new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\SpeedTreeRT.cpp", 0xD1D) char[n << 2];
        *(float**)(pThis + 0x2C) = pTable;
        for (int i = 0; i < (int)n; i++)
        {
            float f = 1.0f;
            if (n != 0)
                f = *(float*)(pThis + 0x24) * (float)i + 1.0f;
            pTable[i] = f;
        }
    }
    return *(float**)(pThis + 0x2C);
}

extern void sub_8272C540(void* pWind, float fStrength); // retail 8272C540: stores the new wind strength
extern void sub_82730DD0(void* pObject);                // retail 82730DD0

// retail 82720748 - PROVISIONAL name: SetWindStrength
void SpeedTreeRT_SetWindStrength_82720748(char* pThis, float fStrength)
{
    if (fStrength < 0.0f)
    {
        g_szUnknown82D02028 = "SetWindStrength() expects new wind strength >= 0.0";
    }
    else
    {
        char* pWind = *(char**)(pThis + 0x10);
        sub_8272C540(pWind, fStrength);
        if (*(int*)(*(char**)(pThis + 0x10) + 8) == 1 && *(char**)(pThis + 4) != 0)
            (*(char**)(pThis + 4))[0x12] = 0;
        if (*(int*)(*(char**)(pThis + 0x10) + 0xC) == 1 && *(char**)(pThis + 0x6C) != 0)
            (*(char**)(pThis + 0x6C))[0x12] = 0;
        if (*(int*)(*(char**)(pThis + 0x10) + 0x10) == 1 || (*(char**)(pThis + 0x10))[0x14] != 0)
            sub_82730DD0(*(void**)(pThis + 8));
    }
}

extern float g_afUnknown82D02070[4]; // retail 82D02070: stored camera position (xyz + pad)
extern float g_afUnknown82B84670[4]; // retail 82B84670: stored camera direction (xyz + pad)

// retail 82720498 - PROVISIONAL name: GetCamera
void SpeedTreeRT_GetCamera_82720498(void* pPosition, void* pDirection)
{
    if (pPosition == 0 || pDirection == 0)
    {
        g_szUnknown82D02028 = "GetCamera() requires non-NULL position and direction values";
        return;
    }
    float aPos[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float aDir[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    aPos[0] = g_afUnknown82D02070[0]; aPos[1] = g_afUnknown82D02070[1]; aPos[2] = g_afUnknown82D02070[2]; aPos[3] = g_afUnknown82D02070[3];
    aDir[0] = g_afUnknown82B84670[0]; aDir[1] = g_afUnknown82B84670[1]; aDir[2] = g_afUnknown82B84670[2]; aDir[3] = g_afUnknown82B84670[3];
    memcpy(pPosition, aPos, 0xC);
    memcpy(pDirection, aDir, 0xC);
}

extern void sub_8273C6E0(void* pCamera); // retail 8273C6E0: recomputes the camera-dependent data from the stored position
extern char** g_ppUnknown82D02030;      // retail 82D02030: begin of the tree-instance pointer vector
extern char** g_ppUnknown82D02034;      // retail 82D02034: end of the tree-instance pointer vector

// retail 82722088 - PROVISIONAL name: SetCamera (the counterpart of GetCamera). Only acts when the position or
// direction changed; then stores both, recomputes and clears the +0x30 flag on each tree instance's block.
void SpeedTreeRT_SetCamera_82722088(const float* pPosition, const float* pDirection)
{
    if (pPosition[0] == g_afUnknown82D02070[0] && pPosition[1] == g_afUnknown82D02070[1] && pPosition[2] == g_afUnknown82D02070[2]
        && pDirection[0] == g_afUnknown82B84670[0] && pDirection[1] == g_afUnknown82B84670[1] && pDirection[2] == g_afUnknown82B84670[2])
        return;

    g_afUnknown82B84670[0] = pDirection[0]; g_afUnknown82B84670[1] = pDirection[1]; g_afUnknown82B84670[2] = pDirection[2];
    g_afUnknown82D02070[0] = pPosition[0]; g_afUnknown82D02070[1] = pPosition[1]; g_afUnknown82D02070[2] = pPosition[2];

    float aPos[4] = { pPosition[0], pPosition[1], pPosition[2], 0.0f };
    sub_8273C6E0(aPos);

    for (char** ppTree = g_ppUnknown82D02030; g_ppUnknown82D02034 != ppTree; ++ppTree)
    {
        sub_82730DD0(*(void**)(*ppTree + 8));
        *(*(char**)(*ppTree + 0x14) + 0x30) = 0;
    }
}

extern void sub_827218C0(void* pThis, void* pArg, int nLod);  // retail 827218C0 (branch geometry), declared only
extern void sub_82721C40(void* pThis, void* pArg, int nLod);  // retail 82721C40 (frond geometry), declared only
extern void sub_82720A90(void* pThis, void* pArg, int nLod);  // retail 82720A90 (leaf geometry), declared only
extern void sub_82720D88(void* pThis, void* pArg);            // retail 82720D88 (billboard leaves), declared only

// retail 82722250 (PROVISIONAL name): builds the geometry selected by the flag bits (1 branches, 2 fronds, 4 leaves, 8 billboards).
void SpeedTreeRT_ComputeGeometry_82722250(void* pThis, void* pArg, int nFlags, int nBranchLod, int nFrondLod, int nLeafLod)
{
    if (nFlags & 1)
        sub_827218C0(pThis, pArg, nBranchLod);
    if (nFlags & 2)
        sub_82721C40(pThis, pArg, nFrondLod);
    if (nFlags & 4)
        sub_82720A90(pThis, pArg, nLeafLod);
    if (nFlags & 8)
        sub_82720D88(pThis, pArg);
}

struct sSpeedTreeBuffer // memory buffer (see SpeedTreeForest.cpp)
{
    char bOwned;
    int nPos;
    int nSize;
    char* pData;
};
extern bool SpeedTreeForest_BufferLoad_8271F700(char* pBuf, void* pA, void* pB);
extern bool SpeedTreeForest_BufferRelease_8271F788(char* pBuf);
extern void* sub_82724368(void* pThis, char* pData, int nSize); // retail 82724368 (loads a tree from memory), declared only

// retail 82724660 (PROVISIONAL name): loads the tree description through a temporary buffer; null when pSource is null or loading fails.
void* SpeedTreeRT_LoadFromSource_82724660(void* pThis, void* pA, void* pSource)
{
    void* pResult = 0;
    if (pSource != 0)
    {
        sSpeedTreeBuffer buf;
        buf.bOwned = 0;
        buf.nPos = 0;
        buf.nSize = 0;
        buf.pData = 0;
        if (SpeedTreeForest_BufferLoad_8271F700((char*)&buf, pA, pSource))
            pResult = sub_82724368(pThis, buf.pData, buf.nSize);
        SpeedTreeForest_BufferRelease_8271F788((char*)&buf);
    }
    return pResult;
}
