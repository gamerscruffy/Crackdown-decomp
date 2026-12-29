// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Filters.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Base of CUnconditionalFilter; PROVISIONAL name; constructor 82A1CF58 (not decompiled yet), size 0x8 as far as known.
class CUnconditionalFilterBase
{
public:
    CUnconditionalFilterBase(void* pParam);
    virtual void Unknown00();

    unsigned char m_Unknown04[0x8 - 4];
};

class CUnconditionalFilter : public CUnconditionalFilterBase
{
public:
    CUnconditionalFilter(void* pParam) : CUnconditionalFilterBase(pParam)
    {
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CUnconditionalFilter* Create(void* pParam);

};

// retail 82A1FCA8
CUnconditionalFilter* CUnconditionalFilter::Create(void* pParam)
{
    return new CUnconditionalFilter(pParam);
}

extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC
// retail 82A1CF58: CUnconditionalFilterBase constructor body; keeps a heap copy of the name string at +4 (0 when no name is given).
extern "C" void* sub_82A1CF58(void* pThis, const char* pName)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82053F28;
    if (!pName)
    {
        *(void**)(p + 4) = 0;
    }
    else
    {
        const char* q = pName;
        while (*q++) {}
        char* pCopy = (char*)sub_82185520((size_t)(q - pName));
        *(char**)(p + 4) = pCopy;
        char c;
        do
        {
            c = *pName++;
            *pCopy++ = c;
        } while (c);
    }
    return pThis;
}

// retail 82A1D080: CUnconditionalFilterBase destructor body; sets the intermediate vtable, frees the owned buffer at +4, then the root vtable.
extern "C" void sub_82A1D080(void* pThis)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82053F28;
    if (*(void**)(p + 4))
        g_pKynapseFree(*(void**)(p + 4));
    *(unsigned*)p = 0x8207CAEC;
}

// retail 82A1FC40 scalar deleting destructor (PROVISIONAL free-function form; vtable 82054220 is the one CUnconditionalFilter::Create stores)
void* CUnconditionalFilter_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x82054220;
    sub_82A1D080(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A1F758 (PROVISIONAL name): returns the class key (retail 82D23250) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFrustumFilter_GetClassKey_82A1F758()
{
    return (const void*)0x82D23250;
}

// retail 82A1FC30 (PROVISIONAL name): returns the class key (retail 82D23364) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CUnconditionalFilter_GetClassKey_82A1FC30()
{
    return (const void*)0x82D23364;
}

// retail 82A1FD88 (PROVISIONAL name): returns the class key (retail 82D23478) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CDistanceFilter_GetClassKey_82A1FD88()
{
    return (const void*)0x82D23478;
}

extern const char* sub_82690BC0(const void* pNode);                     // retail 82690BC0 (XML node name)
extern const char* sub_8290FF18(const void* pNode);                     // retail 8290FF18 (XML node value)
extern const void* sub_82A18900(const void* pNode, unsigned int nIndex); // retail 82A18900 (XML node child)
extern "C" int _stricmp(const char* a, const char* b);                  // retail 82ABD120
extern "C" double atof(const char* p);                                  // retail 82AB8488
extern "C" char* g_pKynapseTimer;                                       // retail 82D1FF2C (float at +0xC)

// retail 82A1F990 - PROVISIONAL name: the node's value scaled by the timer's unit (+0xC). Only caller: the frustum filter.
int GetScaledValue(void* pThis, const void* pNode, float* pOut)
{
    float fValue = (float)atof(sub_8290FF18(pNode));
    *pOut = fValue;
    float fScale;
    if (g_pKynapseTimer)
        fScale = *(float*)(g_pKynapseTimer + 0xC);
    else
        fScale = 0.0f;
    *pOut = fScale * fValue;
    return 1;
}

// retail 82A1F858 - PROVISIONAL name: CFrustumFilter: reads a vector from the "Right", "Up" and "Front" children, or takes the
// default when the node does not have exactly those three.
bool CFrustumFilter_ReadVector_82A1F858(void* pThis, const char* pNode, float* pOut, const float* pDefault)
{
    if (*(const unsigned int*)(pNode + 0x20) == 3)
    {
        unsigned char nMask = 0;
        for (unsigned char i = 0; i < 3; i++)
        {
            const void* pChild = sub_82A18900(pNode, i);
            if (pChild == 0)
                continue;
            const char* pName = sub_82690BC0(pChild);
            if (_stricmp(pName, "Right") == 0)
            {
                pOut[0] = (float)atof(sub_8290FF18(pChild));
                nMask |= 1;
            }
            else if (_stricmp(pName, "Up") == 0)
            {
                pOut[1] = (float)atof(sub_8290FF18(pChild));
                nMask |= 2;
            }
            else if (_stricmp(pName, "Front") == 0)
            {
                pOut[2] = (float)atof(sub_8290FF18(pChild));
                nMask |= 4;
            }
        }
        if (nMask == 7)
            return true;
    }
    pOut[0] = pDefault[0];
    pOut[1] = pDefault[1];
    pOut[2] = pDefault[2];
    return true;
}

// retail 82A1FA40 (vtable 820541B0 slot 2) - PROVISIONAL name: CFrustumFilter reads one setting node.
bool CFrustumFilter_Slot2_82A1FA40(char* pThis, const char* pNode)
{
    if (pNode != 0 && sub_82690BC0(pNode) != 0 && sub_82690BC0(pNode)[0] == '_')
        return true;
    const char* pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "EyePosition") == 0)
    {
        CFrustumFilter_ReadVector_82A1F858(pThis, pNode, (float*)(pThis + 8), (const float*)0x82D224A8);
        return true;
    }
    if (_stricmp(pName, "At") == 0)
    {
        CFrustumFilter_ReadVector_82A1F858(pThis, pNode, (float*)(pThis + 0x14), (const float*)0x82D224A8);
        return true;
    }
    if (_stricmp(pName, "NearClip") == 0)
    {
        float* pValue = (float*)(pThis + 0x20);
        if (!GetScaledValue(pThis, pNode, pValue) || !(*pValue > 0.0f))
            *pValue = (g_pKynapseTimer ? *(float*)(g_pKynapseTimer + 0xC) : 0.0f) * 0.0f;
        return true;
    }
    if (_stricmp(pName, "FarClip") == 0)
    {
        float* pValue = (float*)(pThis + 0x24);
        if (!GetScaledValue(pThis, pNode, pValue) || !(*pValue > 0.0f))
            *pValue = (g_pKynapseTimer ? *(float*)(g_pKynapseTimer + 0xC) : 0.0f) * 15.0f;
        return true;
    }
    if (_stricmp(pName, "Angle") == 0)
    {
        float* pValue = (float*)(pThis + 0x28);
        if (!GetScaledValue(pThis, pNode, pValue) || !(*pValue > 0.0f && *pValue < 90.0f))
            *pValue = 45.0f;
        return true;
    }
    return false;
}

// retail 82A1FEF0 (vtable 82054258 slot 2) - PROVISIONAL name: CDistanceFilter XML loader. Names starting with '_' are ignored;
// "ReferencePoint" needs all of Right/Up/Front (else the default vector 82D224A8); "Distance" is stored squared.
int CDistanceFilter_Slot2_82A1FEF0(char* pThis, const char* pNode)
{
    if (pNode != 0 && sub_82690BC0(pNode) != 0 && *sub_82690BC0(pNode) == '_')
        return 1;
    const char* pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "ReferencePoint") == 0)
    {
        const float* pDefault = (const float*)0x82D224A8;
        float* pOut = (float*)(pThis + 0x10);
        if (*(unsigned int*)(pNode + 0x20) != 3)
        {
            pOut[0] = pDefault[0];
            pOut[1] = pDefault[1];
            pOut[2] = pDefault[2];
            return 1;
        }
        unsigned char nMask = 0;
        for (unsigned char i = 0; i < 3; i++)
        {
            const char* pChild = (const char*)sub_82A18900(pNode, i);
            if (pChild != 0)
            {
                const char* pAxis = sub_82690BC0(pChild);
                if (_stricmp(pAxis, "Right") == 0)
                {
                    pOut[0] = (float)atof(sub_8290FF18(pChild));
                    nMask |= 1;
                }
                else if (_stricmp(pAxis, "Up") == 0)
                {
                    pOut[1] = (float)atof(sub_8290FF18(pChild));
                    nMask |= 2;
                }
                else if (_stricmp(pAxis, "Front") == 0)
                {
                    pOut[2] = (float)atof(sub_8290FF18(pChild));
                    nMask |= 4;
                }
            }
        }
        if (nMask != 7)
        {
            pOut[0] = pDefault[0];
            pOut[1] = pDefault[1];
            pOut[2] = pDefault[2];
        }
        return 1;
    }
    if (_stricmp(pName, "Distance") == 0)
    {
        float fDistance = (float)atof(sub_8290FF18(pNode));
        float fScale = 0.0f;
        float fValue;
        if (fDistance < 0.0f)
        {
            if (g_pKynapseTimer != 0)
                fScale = *(float*)(g_pKynapseTimer + 0xC);
            fValue = fScale * 50.0f;
        }
        else
        {
            if (g_pKynapseTimer != 0)
                fScale = *(float*)(g_pKynapseTimer + 0xC);
            fValue = fScale * fDistance;
        }
        *(float*)(pThis + 0x1C) = fValue * fValue;
        return 1;
    }
    return 0;
}

extern unsigned char sub_82A1EE48(const float* pPoint, const float* pA, const float* pB, float f1, float f2); // retail 82A1EE48

// retail 82A1F7D0 (vtable 820541B0 slot 5) - PROVISIONAL name: CFrustumFilter: true when the point is rejected by the near
// test, or accepted by the second one.
int CFrustumFilter_Slot5_82A1F7D0(char* pThis, int nUnused, const char* pTransform)
{
    const float* pPoint = (const float*)(pTransform + 0x30);
    float* pA = (float*)(pThis + 8);
    float* pB = (float*)(pThis + 0x14);
    if (!sub_82A1EE48(pPoint, pA, pB, *(float*)(pThis + 0x28), *(float*)(pThis + 0x24)))
        return 1;
    float fRange = *(float*)(pThis + 0x20);
    if (fRange > 0.0f && sub_82A1EE48(pPoint, pA, pB, *(float*)(pThis + 0x28), fRange))
        return 1;
    return 0;
}

// retail 82A1FE00 (vtable 82054258 slot 5) - PROVISIONAL name: CDistanceFilter: true when the point is further from the
// reference point than the stored squared distance.
int CDistanceFilter_Slot5_82A1FE00(const char* pThis, int nUnused, const char* pTransform)
{
    const float* pRef;
    if (*(const unsigned char*)(pThis + 8) == 0 && *(const char* const*)(pThis + 0xC) != 0)
        pRef = (const float*)(*(const char* const*)(pThis + 0xC) + 0x30);
    else
        pRef = (const float*)(pThis + 0x10);
    const float* pPos = (const float*)(pTransform + 0x30);
    float vDelta[3];
    vDelta[0] = pRef[0] - pPos[0];
    vDelta[1] = pRef[1] - pPos[1];
    vDelta[2] = pRef[2] - pPos[2];
    float fSum = 0.0f;
    float fMax = *(const float*)(pThis + 0x1C);
    for (unsigned char i = 0; i < 3; i++)
    {
        fSum = vDelta[i] * vDelta[i] + fSum;
        if (fSum > fMax)
            return 1;
    }
    return 0;
}

// retail 82A1F768 (vtable 820541B0 slot 0): CFrustumFilter deleting destructor.
void* CFrustumFilter_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x820541B0;
    sub_82A1D080(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A1FD98 (vtable 82054258 slot 0): CDistanceFilter deleting destructor.
void* CDistanceFilter_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x82054258;
    sub_82A1D080(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A1D000 (CUnconditionalFilterBase vtable 82053F28 slot 5): negation of virtual 6.
extern "C" bool sub_82A1D000(void* pThis)
{
    typedef bool (*tSlot)(void*);
    return !(*reinterpret_cast<tSlot**>(pThis))[0x18 / 4](pThis);
}

// retail 82A1D040 (CUnconditionalFilterBase vtable 82053F28 slot 4): negation of virtual 5.
extern "C" bool sub_82A1D040(void* pThis)
{
    typedef bool (*tSlot)(void*);
    return !(*reinterpret_cast<tSlot**>(pThis))[0x14 / 4](pThis);
}

extern const float Glob_82D224A8[3]; // retail 82D224A8 (zero vector)
extern const float Glob_82BA2BCC[3]; // retail 82BA2BCC

// retail 82A1F6B8 (PROVISIONAL name): CFrustumFilter constructor (vtable 820541B0).
void* CFrustumFilter_Ctor_82A1F6B8(char* p, const char* pName)
{
    sub_82A1CF58(p, pName);
    *(unsigned*)p = 0x820541B0;
    *(float*)(p + 8) = Glob_82D224A8[0];
    *(float*)(p + 0xC) = Glob_82D224A8[1];
    *(float*)(p + 0x10) = Glob_82D224A8[2];
    *(float*)(p + 0x14) = Glob_82BA2BCC[0];
    *(float*)(p + 0x18) = Glob_82BA2BCC[1];
    *(float*)(p + 0x1C) = Glob_82BA2BCC[2];
    *(float*)(p + 0x20) = 0.0f;
    *(float*)(p + 0x24) = 15.0f;
    *(float*)(p + 0x28) = 45.0f;
    return p;
}

// retail 82A1FD10 (PROVISIONAL name): CDistanceFilter constructor (vtable 82054258).
void* CDistanceFilter_Ctor_82A1FD10(char* p, const char* pName)
{
    sub_82A1CF58(p, pName);
    *(unsigned*)p = 0x82054258;
    *(int*)(p + 0xC) = 0;
    *(unsigned char*)(p + 8) = 1;
    *(float*)(p + 0x10) = Glob_82D224A8[0];
    *(float*)(p + 0x14) = Glob_82D224A8[1];
    *(float*)(p + 0x18) = Glob_82D224A8[2];
    *(float*)(p + 0x1C) = 3.402823466e+38f;
    return p;
}
