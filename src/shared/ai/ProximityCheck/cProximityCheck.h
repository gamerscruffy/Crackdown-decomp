// z:\rtw\depts\prog\libraries\shared\ai\ProximityCheck/cProximityCheck.h
// cProximityCheck: one proximity test of cProximityCheckManager (class name from retail's "cProximityCheck.cpp"
// assert path in 82172D38). Size 0x40, the element of the manager's vector (stride 0x40 in 821733C0). Layout from
// the constructor 82172C60 and the inlined position constructor in 821732B8. Member names are PROVISIONAL.
#ifndef CPROXIMITYCHECK_H
#define CPROXIMITYCHECK_H

#include "script/cScriptHost.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "fundamental/Vector.h"

// PROVISIONAL name: the 4-byte ID that the script functions return through a hidden result pointer, so retail's
// type is a class rather than a plain integer. cAiTimerManager's "RetTimerID" (82171D70) returns the same shape.
struct sScriptID
{
    sScriptID(unsigned int nID) : m_nID(nID) {}
    sScriptID(const sScriptID& other) : m_nID(other.m_nID) {}
    unsigned int m_nID;
};

class cProximityCheck
{
public:
    enum eCheckType // PROVISIONAL names
    {
        eCheckType_Target = 0,   // host to m_pTarget
        eCheckType_Position = 1, // host to m_vecPosition
    };

    cProximityCheck(cScriptHost* pHost, cScriptHost* pTarget, float fRadius); // retail 82172C60
    // Inlined in retail (AddProximityToPositionCheck 821732B8): the position gets w = 1.
    cProximityCheck(cScriptHost* pHost, Fun_Runtime::Vec3 vecPosition, float fRadius)
        : m_pHost(pHost),
          m_fRadiusSq(fRadius * fRadius),
          m_nID(ms_nNextID++),
          m_eType(eCheckType_Position)
    {
        m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
        m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
        m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
        m_vecPosition.m_Vector.w = 1.0f;
        m_bInProximity = IsInProximity();
    }

    ~cProximityCheck(); // retail 82173248 (destroys m_pTarget then m_pHost)
    // retail 821834A0: member-wise (the manager's vector uses it).
    cProximityCheck& operator=(const cProximityCheck& other);
    // retail 82172D38 PROVISIONAL name: whether the host is within the radius of the target or position.
    bool IsInProximity();
    // retail 82172E28 PROVISIONAL name (cAiManager::Update 821472F8 runs it): posts AIE_TARGET_IN_PROXIMITY /
    // AIE_TARGET_NOT_IN_PROXIMITY to the host when the result changes.
    void Update();

    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pHost;   // +0x00
    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pTarget; // +0x10
    Fun_Runtime::Vec3 m_vecPosition;                           // +0x20
    float m_fRadiusSq;                                         // +0x30
    bool m_bInProximity;                                       // +0x34 the last result
    unsigned int m_nID;                                        // +0x38
    int m_eType;                                               // +0x3C eCheckType

    static unsigned int ms_nNextID; // retail 82BAB2E0
};

#endif // CPROXIMITYCHECK_H
