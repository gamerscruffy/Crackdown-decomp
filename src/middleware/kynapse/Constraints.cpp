// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Path constraints.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)
extern float sub_82186DF8(void* pEntry);       // retail 82186DF8 (edge length)
extern bool PathVisibilityTest_82185F18(void* sub, int a, int mode, int b, int c, float f); // retail 82185F18
extern bool sub_82A0D9F8(const float* pPoint, void* pEntity); // retail 82A0D9F8
// retail 82A24BB0: factor by which a flee step's cost grows for one threat
extern float sub_82A24BB0(void* pThis, void* pContext, const float* pFrom, const float* pTo, const float* pThreat,
                          const float* pDir, float fLength);

// PROVISIONAL layouts: the graph a path edge refers to
struct sKyGraphNode
{
    int   m_nUnknown00;
    float m_vPos[3];
    int   m_nUnknown10;
};

struct sKyGraph
{
    unsigned char m_Unknown00[0x18];
    sKyGraphNode* m_pNodes;
    unsigned char m_Unknown1C[0x38 - 0x1C];
    int*          m_pEdgeStart;
    int*          m_pEdgeEnd;
};

struct sKyEdge
{
    int       m_nEdge;
    sKyGraph* m_pGraph;
};

#define KY_SQ_DIST(a, b) \
    (((a)[0] - (b)[0]) * ((a)[0] - (b)[0]) + ((a)[1] - (b)[1]) * ((a)[1] - (b)[1]) + ((a)[2] - (b)[2]) * ((a)[2] - (b)[2]))
#define KY_ENTITY_POS(p) (reinterpret_cast<float*>(reinterpret_cast<char*>(p) + 0x30))

extern "C" float sqrtf(float);

// Constructor 82A24B30 (not decompiled yet).
class CConstraintPointToFleePath
{
public:
    CConstraintPointToFleePath();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintPointToFleePath* Create();

    bool StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost);
    bool EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost);

    void*         m_pVTable;
    int           m_nUnknown04;
    float         m_vPoints[20][3]; // 0x08
    void*         m_pEntities[20];  // 0xF8
    unsigned int  m_nPoints;        // 0x148
    unsigned int  m_nEntities;      // 0x14C
    float         m_fPenalty;       // 0x150
    float         m_fRadius;        // 0x154
};

// retail 82A25648
CConstraintPointToFleePath* CConstraintPointToFleePath::Create()
{
    return new CConstraintPointToFleePath();
}

// Constructor 82A24F80 (not decompiled yet).
class CConstraintStealthPath
{
public:
    CConstraintStealthPath();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintStealthPath* Create();

    bool StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost);
    bool EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost);

    void*         m_pVTable;
    int           m_nUnknown04;
    float         m_vPoints[20][3]; // 0x08
    void*         m_pEntities[20];  // 0xF8
    unsigned int  m_nPoints;        // 0x148
    unsigned int  m_nEntities;      // 0x14C
    float         m_fPenalty;       // 0x150
    float         m_fRadius;        // 0x154
};

// retail 82A25A30
CConstraintStealthPath* CConstraintStealthPath::Create()
{
    return new CConstraintStealthPath();
}

class CConstraintShortestPath
{
public:
    CConstraintShortestPath()
    {
        m_nUnknown04 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintShortestPath* Create();

    int m_nUnknown04;
};

// retail 82A24A28
CConstraintShortestPath* CConstraintShortestPath::Create()
{
    return new CConstraintShortestPath();
}

// retail 82A24A18 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D24638) the Kynapse property lookups use
const void* CConstraintShortestPath::GetClassKey()
{
    return (const void*)0x82D24638;
}

// retail 82A24A70 (PROVISIONAL name, free-function form): vtable 8207CAF4 slot 2 of CConstraintShortestPath; the cost of a step is the straight-line distance between the two points.
extern "C" float sqrtf(float);
bool CConstraintShortestPath_StepCost_82A24A70(void* pThis, void* pUnused, const float* pFrom, const float* pTo, float* pCost)
{
    float fX = pTo[0] - pFrom[0];
    float fY = pTo[1] - pFrom[1];
    float fZ = pTo[2] - pFrom[2];
    *pCost = sqrtf(fX * fX + fY * fY + fZ * fZ);
    return true;
}

class CSphereConstraint
{
public:
    CSphereConstraint()
    {
        m_nUnknown04 = 0;
        for (int i = 0; i < 4; i++)
            m_fUnknown08[i] = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CSphereConstraint* Create();
    bool StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost);
    bool EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost);

    int m_nUnknown04;
    float m_fUnknown08[4]; // sphere centre, radius
};

// retail 82A24C88
CSphereConstraint* CSphereConstraint::Create()
{
    return new CSphereConstraint();
}

// retail 82A249E0 (PROVISIONAL name): returns the class key (retail 82D24A88) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CSphereConstraint_GetClassKey_82A249E0()
{
    return (const void*)0x82D24A88;
}

// retail 82A24B20 (PROVISIONAL name): returns the class key (retail 82D24524) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CConstraintConeVisionStealthPath_GetClassKey_82A24B20()
{
    return (const void*)0x82D24524;
}

// retail 82A24BA0 (PROVISIONAL name): returns the class key (retail 82D24CB0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CConstraintPointToFleePath_GetClassKey_82A24BA0()
{
    return (const void*)0x82D24CB0;
}

// retail 82A25008 (PROVISIONAL name): returns the class key (retail 82D24860) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CConstraintStealthPath_GetClassKey_82A25008()
{
    return (const void*)0x82D24860;
}

// retail 82A24CE8 (PROVISIONAL name)
bool CSphereConstraint::StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost)
{
    if (m_fUnknown08[3] == 0.0f)
        return false;
    if (KY_SQ_DIST(pTo, m_fUnknown08) > m_fUnknown08[3] * m_fUnknown08[3])
        return false;
    *pCost = sqrtf(KY_SQ_DIST(pTo, pFrom));
    return true;
}

// retail 82A25978 (PROVISIONAL name)
bool CSphereConstraint::EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost)
{
    if (m_fUnknown08[3] == 0.0f)
        return false;
    sKyGraph* pGraph = pEdge->m_pGraph;
    const float* pEnd = pGraph->m_pNodes[pGraph->m_pEdgeEnd[pEdge->m_nEdge]].m_vPos;
    if (KY_SQ_DIST(pEnd, m_fUnknown08) > m_fUnknown08[3] * m_fUnknown08[3])
        return false;
    *pCost = sub_82186DF8(pEdge);
    return true;
}

// Cone-vision stealth path: a step costs its length plus a penalty for every entity that sees its end.
class CConstraintConeVisionStealthPath
{
public:
    bool StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost);
    bool EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost);

    void*        m_pVTable;
    int          m_nUnknown04;
    void*        m_pEntities[20];  // 0x08
    unsigned int m_nEntities;      // 0x58
    float        m_fPenalty;       // 0x5C
    float        m_fRadius;        // 0x60
};

// retail 82A25508 (PROVISIONAL name)
bool CConstraintConeVisionStealthPath::StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost)
{
    float vTo[3] = { pTo[0], pTo[1], pTo[2] };
    float fLength = sqrtf(KY_SQ_DIST(pTo, pFrom));
    *pCost = 0.0f;
    for (unsigned int i = 0; i < m_nEntities; i++)
    {
        void* pEntity = m_pEntities[i];
        if (m_fRadius * m_fRadius >= KY_SQ_DIST(vTo, KY_ENTITY_POS(pEntity)))
        {
            if (sub_82A0D9F8(vTo, pEntity)
                && !PathVisibilityTest_82185F18(vTo, (int)KY_ENTITY_POS(pEntity), 1, 0, (int)pContext, 0.0f))
                *pCost += m_fPenalty;
        }
    }
    *pCost += fLength;
    return true;
}

// retail 82A253C0 (PROVISIONAL name)
bool CConstraintConeVisionStealthPath::EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost)
{
    float fLength = sub_82186DF8(pEdge);
    sKyGraph* pGraph = pEdge->m_pGraph;
    const float* pEnd = pGraph->m_pNodes[pGraph->m_pEdgeEnd[pEdge->m_nEdge]].m_vPos;
    float vTo[3] = { pEnd[0], pEnd[1], pEnd[2] };
    *pCost = 0.0f;
    for (unsigned int i = 0; i < m_nEntities; i++)
    {
        void* pEntity = m_pEntities[i];
        if (m_fRadius * m_fRadius >= KY_SQ_DIST(vTo, KY_ENTITY_POS(pEntity)))
        {
            if (sub_82A0D9F8(vTo, pEntity)
                && !PathVisibilityTest_82185F18(vTo, (int)KY_ENTITY_POS(pEntity), 1, 0, (int)pContext, 0.0f))
                *pCost += m_fPenalty;
        }
    }
    *pCost += fLength;
    return true;
}

// retail 82A25840 (PROVISIONAL name)
bool CConstraintPointToFleePath::StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost)
{
    *pCost = sqrtf(KY_SQ_DIST(pTo, pFrom));
    float vDir[3] = { pTo[0] - pFrom[0], pTo[1] - pFrom[1], pTo[2] - pFrom[2] };
    float fLength = sqrtf(vDir[0] * vDir[0] + vDir[1] * vDir[1] + vDir[2] * vDir[2]);
    for (unsigned int i = 0; i < m_nPoints; i++)
        *pCost *= sub_82A24BB0(this, pContext, pFrom, pTo, m_vPoints[i], vDir, fLength);
    for (unsigned int j = 0; j < m_nEntities; j++)
        *pCost *= sub_82A24BB0(this, pContext, pFrom, pTo, KY_ENTITY_POS(m_pEntities[j]), vDir, fLength);
    return true;
}

// retail 82A25680 (PROVISIONAL name)
bool CConstraintPointToFleePath::EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost)
{
    *pCost = sub_82186DF8(pEdge);
    sKyGraph* pGraph = pEdge->m_pGraph;
    const float* pA = pGraph->m_pNodes[pGraph->m_pEdgeStart[pEdge->m_nEdge]].m_vPos;
    const float* pB = pGraph->m_pNodes[pGraph->m_pEdgeEnd[pEdge->m_nEdge]].m_vPos;
    float vDir[3] = { pB[0] - pA[0], pB[1] - pA[1], pB[2] - pA[2] };
    float fLength = sqrtf(vDir[0] * vDir[0] + vDir[1] * vDir[1] + vDir[2] * vDir[2]);
    for (unsigned int i = 0; i < m_nPoints; i++)
    {
        sKyGraph* p = pEdge->m_pGraph;
        *pCost *= sub_82A24BB0(this, pContext, p->m_pNodes[p->m_pEdgeStart[pEdge->m_nEdge]].m_vPos,
                               p->m_pNodes[p->m_pEdgeEnd[pEdge->m_nEdge]].m_vPos, m_vPoints[i], vDir, fLength);
    }
    for (unsigned int j = 0; j < m_nEntities; j++)
    {
        sKyGraph* p = pEdge->m_pGraph;
        *pCost *= sub_82A24BB0(this, pContext, p->m_pNodes[p->m_pEdgeStart[pEdge->m_nEdge]].m_vPos,
                               p->m_pNodes[p->m_pEdgeEnd[pEdge->m_nEdge]].m_vPos, KY_ENTITY_POS(m_pEntities[j]), vDir,
                               fLength);
    }
    return true;
}

// retail 82A251D0 (PROVISIONAL name): a step costs its length plus a penalty for every threat that sees its end
bool CConstraintStealthPath::StepCost(void* pContext, const float* pFrom, const float* pTo, float* pCost)
{
    float fLength = sqrtf(KY_SQ_DIST(pTo, pFrom));
    *pCost = 0.0f;
    for (unsigned int j = 0; j < m_nEntities; j++)
    {
        float* pPos = KY_ENTITY_POS(m_pEntities[j]);
        if (m_fRadius * m_fRadius >= KY_SQ_DIST(pTo, pPos))
        {
            if (!PathVisibilityTest_82185F18((void*)pTo, (int)pPos, 1, 0, (int)pContext, 0.0f))
                *pCost += m_fPenalty;
        }
    }
    for (unsigned int i = 0; i < m_nPoints; i++)
    {
        if (m_fRadius * m_fRadius >= KY_SQ_DIST(pTo, m_vPoints[i]))
        {
            if (!PathVisibilityTest_82185F18((void*)pTo, (int)m_vPoints[i], 1, 0, (int)pContext, 0.0f))
                *pCost += m_fPenalty;
        }
    }
    *pCost += fLength;
    return true;
}

// retail 82A25018 (PROVISIONAL name)
bool CConstraintStealthPath::EdgeCost(void* pContext, sKyEdge* pEdge, float* pCost)
{
    float fLength = sub_82186DF8(pEdge);
    sKyGraph* pGraph = pEdge->m_pGraph;
    float* pEnd = pGraph->m_pNodes[pGraph->m_pEdgeEnd[pEdge->m_nEdge]].m_vPos;
    *pCost = 0.0f;
    for (unsigned int j = 0; j < m_nEntities; j++)
    {
        float* pPos = KY_ENTITY_POS(m_pEntities[j]);
        if (m_fRadius * m_fRadius >= KY_SQ_DIST(pEnd, pPos))
        {
            if (!PathVisibilityTest_82185F18(pEnd, (int)pPos, 1, 0, (int)pContext, 0.0f))
                *pCost += m_fPenalty;
        }
    }
    for (unsigned int i = 0; i < m_nPoints; i++)
    {
        if (m_fRadius * m_fRadius >= KY_SQ_DIST(pEnd, m_vPoints[i]))
        {
            if (!PathVisibilityTest_82185F18(pEnd, (int)m_vPoints[i], 1, 0, (int)pContext, 0.0f))
                *pCost += m_fPenalty;
        }
    }
    *pCost += fLength;
    return true;
}

// retail 82A24E58 (vtable 82054388 slot 10) - PROVISIONAL name: CSphereConstraint: the cost stored for a pair in the byte table,
// scaled by the divisor at +0x10 of the data block (0xFF = none).
int CSphereConstraint_Slot10_82A24E58(const char* pThis, int nUnused, const int* pFrom, const unsigned char* const* ppTable, float* pOut)
{
    const char* pData = *(const char* const*)(pThis + 8);
    if (pData == 0)
    {
        *pOut = 0.0f;
        return 0;
    }
    unsigned char nValue = (*ppTable)[*(const int*)(pData + 0xC) * *pFrom + *(const int*)(pData + 8)];
    if (nValue == 0xFF)
        return 0;
    *pOut = (float)nValue / *(const float*)(pData + 0x10);
    return 1;
}

extern int sub_82A15580(void* pRegistry, void* pKey);
extern void* sub_82A207C0(void* pManager, int nGraph, void* pKey); // retail 82A207C0
extern "C" void* g_pKynapseTimer;

// retail 82A24EC8 (vtable 82054388 slot 11) - PROVISIONAL name: CSphereConstraint: binds the graph.
extern "C" void CSphereConstraint_Slot11_82A24EC8(char* p, int nGraph)
{
    if (*(int*)(p + 4) == nGraph)
        return;
    *(int*)(p + 4) = nGraph;
    void* pManager = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    *(void**)(p + 8) = pManager ? sub_82A207C0(pManager, nGraph, (void*)0x82D27064) : 0;
}
