// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\LibSpline_Source\IdvSpline.cpp
#include "fundamental/Memory.h"
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

char* IdvSpline_MapCtor_8273F438(char* pThis);
extern void* Glob_82D024FC;
extern const float Glob_82000A90;
extern const float Glob_82000A94;

// retail 8273F580: PROVISIONAL name; spline constructor, lazily creates the shared 0xC-byte helper
void* IdvSpline_Ctor_8273F580(char* pThis)
{
    float fA = Glob_82000A94;
    *(float*)(pThis + 0x00) = fA;
    *(int*)(pThis + 0x10) = 0;
    *(float*)(pThis + 0x08) = fA;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 0x18) = 0;
    float fB = Glob_82000A90;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(float*)(pThis + 0x04) = fB;
    *(int*)(pThis + 0x28) = 0;
    void* pShared = Glob_82D024FC;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    *(int*)(pThis + 0x48) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 0x58) = 0;
    if (pShared == 0)
    {
        void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\LibSpline_Source\\IdvSpline.cpp", 0x2C) char[0xC];
        if (pMem != 0)
            Glob_82D024FC = IdvSpline_MapCtor_8273F438((char*)pMem);
        else
            Glob_82D024FC = 0;
    }
    return pThis;
}

extern void* sub_82380E50(unsigned nSize, int a, int nType, int b, int c, const char* pFile, int nLine); // FunMalloc
extern const char g_szMemoryH_820750F4[]; // "z:\rtw\depts\prog\libraries\shared\fundamental\Memory.h"

// retail 8271A400 - PROVISIONAL name: allocates and initialises the 0x30-byte head node of an rb-tree container (Left/Parent/Right = 0, Color = 1 at +0x2C, Isnil = 0 at +0x2D).
// ORIGINAL BUG: the +0x2C/+0x2D stores are not guarded against a failed allocation.
char* IdvSpline_BuyHeadNode_8271A400()
{
    char* pNode = (char*)sub_82380E50(0x30, 4, 0x3E, 0, 0, g_szMemoryH_820750F4, 0x1C6);
    if (pNode)
        *(int*)(pNode + 0) = 0;
    if (pNode + 4)
        *(int*)(pNode + 4) = 0;
    if (pNode + 8)
        *(int*)(pNode + 8) = 0;
    pNode[0x2D] = 0;
    pNode[0x2C] = 1;
    return pNode;
}

extern void sub_82381170(void* p, int a, const char* pFile, int nLine); // FunFree

// retail 8271AE68 - PROVISIONAL name: recursively frees an rb-tree of nodes whose value starts with a wide string at +0x0C (buf +0x10, size +0x20, reserve +0x24).
void IdvSpline_EraseTree_8271AE68(void* pAlloc, char* pNode)
{
    while (pNode[0x2D] == 0)
    {
        IdvSpline_EraseTree_8271AE68(pAlloc, *(char**)(pNode + 8));
        char* pLeft = *(char**)pNode;
        char* pStr = pNode + 0xC;
        if (*(unsigned*)(pStr + 0x18) >= 8)
            sub_82381170(*(void**)(pStr + 4), 0, g_szMemoryH_820750F4, 0x24B);
        *(unsigned*)(pStr + 0x18) = 7;
        *(unsigned*)(pStr + 0x14) = 0;
        *(unsigned short*)(pStr + 4) = 0;
        sub_82381170(pNode, 0, g_szMemoryH_820750F4, 0x24B);
        pNode = pLeft;
    }
}

extern void sub_82734DD0(char* pDst, char* pSrc); // retail 82734DD0, declared only
extern void sub_8272D4E0(char* pDst, char* pSrc); // retail 8272D4E0, declared only

// retail 82736B30 (PROVISIONAL name): member-wise copy-assign; returns this.
char* IdvSpline_Assign_82736B30(char* pThis, char* pSrc)
{
    *(float*)(pThis + 0) = *(float*)(pSrc + 0);
    *(float*)(pThis + 4) = *(float*)(pSrc + 4);
    *(float*)(pThis + 8) = *(float*)(pSrc + 8);
    sub_82734DD0(pThis + 0xC, pSrc + 0xC);
    sub_82734DD0(pThis + 0x1C, pSrc + 0x1C);
    sub_8272D4E0(pThis + 0x2C, pSrc + 0x2C);
    sub_82734DD0(pThis + 0x3C, pSrc + 0x3C);
    sub_82734DD0(pThis + 0x4C, pSrc + 0x4C);
    return pThis;
}

// retail 8273F438: PROVISIONAL name; constructs the spline-cache map (self-linked head node, size 0).
char* IdvSpline_MapCtor_8273F438(char* pThis)
{
    char* pHead = IdvSpline_BuyHeadNode_8271A400();
    *(char**)(pThis + 4) = pHead;
    pHead[0x2D] = 1;
    pHead = *(char**)(pThis + 4);
    *(char**)(pHead + 4) = pHead;
    pHead = *(char**)(pThis + 4);
    *(char**)(pHead + 0) = pHead;
    pHead = *(char**)(pThis + 4);
    *(char**)(pHead + 8) = pHead;
    *(int*)(pThis + 8) = 0;
    return pThis;
}

static void IdvSpline_ZeroArrays(char* pThis)
{
    for (int i = 0x10; i < 0x60; i += 0x10)
    {
        *(int*)(pThis + i) = 0;
        *(int*)(pThis + i + 4) = 0;
        *(int*)(pThis + i + 8) = 0;
    }
}

// retail 8273EA68: PROVISIONAL name; spline copy constructor.
char* IdvSpline_CopyCtor_8273EA68(char* pThis, char* pSrc)
{
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 0x18) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x28) = 0;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    *(int*)(pThis + 0x48) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 0x58) = 0;
    IdvSpline_Assign_82736B30(pThis, pSrc);
    return pThis;
}

extern void** sub_8273F498(void* pMap, char* pKey); // retail 8273F498: map operator[], declared only
void IdvSpline_Parse_8273F268(char* pThis, char* pString);
extern void sub_8273ECB8(char* pThis, int nSamples); // retail 8273ECB8, declared only

// retail 8273F640: PROVISIONAL name; constructs a spline from its text form (a std::string), sharing parsed splines through the cache map.
char* IdvSpline_CtorFromString_8273F640(char* pThis, char* pString)
{
    IdvSpline_ZeroArrays(pThis);
    char* pText = *(unsigned*)(pString + 0x18) >= 0x10 ? *(char**)(pString + 4) : pString + 4;
    if (pText != 0)
    {
        if (Glob_82D024FC == 0)
        {
            void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\LibSpline_Source\\IdvSpline.cpp", 0x3B) char[0xC];
            if (pMem == 0)
            {
                Glob_82D024FC = 0;
                return pThis;
            }
            Glob_82D024FC = IdvSpline_MapCtor_8273F438((char*)pMem);
            if (Glob_82D024FC == 0)
                return pThis;
        }
        char* pCached = (char*)*sub_8273F498(Glob_82D024FC, pString);
        if (pCached == 0)
        {
            IdvSpline_Parse_8273F268(pThis, pString);
            sub_8273ECB8(pThis, 500);
            void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\LibSpline_Source\\IdvSpline.cpp", 0x47) char[0x5C];
            if (pMem != 0)
            {
                char* pCopy = IdvSpline_CopyCtor_8273EA68((char*)pMem, pThis);
                if (pCopy != 0)
                    *sub_8273F498(Glob_82D024FC, pString) = pCopy;
            }
        }
        else
        {
            IdvSpline_Assign_82736B30(pThis, pCached);
        }
    }
    return pThis;
}

// retail 8273D118: PROVISIONAL name; skips leading white space, copies the next word and returns the position after it.
const char* IdvSpline_NextToken_8273D118(const char* pText, char* pToken)
{
    while (isspace(*pText))
        pText++;
    sscanf(pText, "%s", pToken);
    return pText + strlen(pToken);
}
extern void sub_8273EAD8(char* pThis, float fTime, float* pPoint, float* pTangent); // retail 8273EAD8, declared only

// retail 8273F268: PROVISIONAL name; parses a "BezierSpline min max variance { count points... }" description.
void IdvSpline_Parse_8273F268(char* pThis, char* pString)
{
    char szToken[256];
    const char* pText = *(unsigned*)(pString + 0x18) >= 0x10 ? *(const char**)(pString + 4) : pString + 4;
    pText = IdvSpline_NextToken_8273D118(pText, szToken);
    if (strcmp(szToken, "BezierSpline") != 0)
        return;
    pText = IdvSpline_NextToken_8273D118(pText, szToken);
    *(float*)(pThis + 0) = (float)atof(szToken);
    pText = IdvSpline_NextToken_8273D118(pText, szToken);
    *(float*)(pThis + 4) = (float)atof(szToken);
    pText = IdvSpline_NextToken_8273D118(pText, szToken);
    *(float*)(pThis + 8) = (float)atof(szToken);
    pText = IdvSpline_NextToken_8273D118(pText, szToken);
    if (szToken[0] != '{')
        return;
    pText = IdvSpline_NextToken_8273D118(pText, szToken);
    for (int nPoints = atoi(szToken); nPoints > 0; nPoints--)
    {
        float aPoint[2];
        float aTangent[2];
        pText = IdvSpline_NextToken_8273D118(pText, szToken);
        aPoint[0] = (float)atof(szToken);
        pText = IdvSpline_NextToken_8273D118(pText, szToken);
        aPoint[1] = (float)atof(szToken);
        pText = IdvSpline_NextToken_8273D118(pText, szToken);
        aTangent[0] = (float)atof(szToken);
        pText = IdvSpline_NextToken_8273D118(pText, szToken);
        aTangent[1] = (float)atof(szToken);
        pText = IdvSpline_NextToken_8273D118(pText, szToken);
        sub_8273EAD8(pThis, (float)atof(szToken), aPoint, aTangent);
    }
}
