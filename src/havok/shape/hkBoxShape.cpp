// hkBoxShape virtuals (Havok 4.x). Raw-offset style: hkConvexShape / hkShape bases are not modelled yet.
// Layout: radius float at +0xC, half-extents vec4 at +0x10, sizeof 0x20 (see hkBoxShapeClass).
// PROVISIONAL names: slots of the vtable at 82047514 (preceded by the "BoxShape" string at 820474F4).
#include <xtl.h>
#include <xboxmath.h>

struct hkBoxShapeBoolRet
{
    char m_Value;
    hkBoxShapeBoolRet() : m_Value(0) {}
};

typedef void (*PFN_Visit)(void* pThis, const char* pName, int nFlag, void* pOwner);
typedef void (*PFN_Void)(void* pThis);
typedef void (*PFN_Support)(void* pThis, const __vector4* pDir, __vector4* pOut);
typedef void (*PFN_Hit)(void* pThis, void* pXform, __vector4* pNormal);

extern const char Glob_820474F4[]; // "BoxShape"

struct hkBoxShapeRayOut
{
    __vector4 m_Normal; // +0x00
    int m_nShapeKey;    // +0x10
    float m_fFraction;  // +0x14
};

struct hkBoxShapeXform
{
    int m_Unknown0;
    int m_nShapeKey;       // +4
    __vector4** m_ppRows;  // +8 (three rows of the 3x3 matrix at +0x00/+0x10/+0x20)
};

namespace
{
    inline void** VT(void* p) { return *(void***)p; }
}

// retail 82954860: hkBoxShape reports its class name to the visitor, then calls slot 5 (+0x14) on it.
void hkBoxShape_Accept_82954860(void* pThis, char* pVisitor)
{
    ((PFN_Visit)VT(pVisitor)[0])(pVisitor, Glob_820474F4, 1, pThis);
    ((PFN_Void)VT(pVisitor)[5])(pVisitor);
}

// retail 82954F70: support distance along pDir = dot3(support vertex, pDir) + convex radius.
float hkBoxShape_GetSupportDistance_82954F70(char* pThis, const __vector4* pDir)
{
    __vector4 vSupport;
    ((PFN_Support)VT(pThis)[9])(pThis, pDir, &vSupport);
    float fDot = XMVector3Dot(vSupport, *pDir).x;
    return *(float*)(pThis + 0xC) + fDot;
}

// retail 82954FE0: castRay with collector; on hit, rotates the normal by the 3x3 matrix and reports to collector.
void hkBoxShape_CastRayWithCollector_82954FE0(char* pThis, void* pInput, hkBoxShapeXform* pXform, char* pCollector)
{
    hkBoxShapeRayOut out;
    hkBoxShapeBoolRet hit;
    out.m_fFraction = *(float*)(pCollector + 4);
    typedef hkBoxShapeBoolRet* (*PFN_Cast)(hkBoxShapeBoolRet* pRet, void* pThis, void* pInput, hkBoxShapeRayOut* pOut);
    hkBoxShapeBoolRet* pRet = ((PFN_Cast)VT(pThis)[5])(&hit, pThis, pInput, &out);
    if (pRet->m_Value != 0)
    {
        __vector4** rows = pXform->m_ppRows;
        __vector4 vNormal = out.m_Normal;
        out.m_Normal = XMVectorAdd(XMVectorMultiply(*rows[0], XMVectorSplatX(vNormal)),
                       XMVectorAdd(XMVectorMultiply(*rows[1], XMVectorSplatY(vNormal)),
                                   XMVectorMultiply(*rows[2], XMVectorSplatZ(vNormal))));
        out.m_nShapeKey = pXform->m_nShapeKey;
        ((PFN_Hit)VT(pCollector)[0])(pCollector, pXform, &out.m_Normal);
    }
}

struct hkBoxShapeInfoOut
{
    int m_nType;   // +0
    char m_bFlag;  // +4
};

// retail 829548C0 (PROVISIONAL name): reports shape type 8 with the flag byte set.
void hkBoxShape_GetShapeInfo_829548C0(char* pThis, hkBoxShapeInfoOut* pOut)
{
    pOut->m_nType = 8;
    pOut->m_bFlag = 1;
}
