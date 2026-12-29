// z:\rtw\depts\prog\libraries\shared\ai\ProximityCheck/cProximityCheck.cpp (part)
#include "cProximityCheck.h"
#include "physics/vehiclepartnames.h"
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cProximityEvent.h"

unsigned int cProximityCheck::ms_nNextID; // retail 82BAB2E0 (initial value not checked)

// Squared distance between two script positions (inlined; vsubfp + vmsum3fp in retail).
static inline float DistanceSq(const Fun_Runtime::Vec3& a, const Fun_Runtime::Vec3& b)
{
    __vector4 d = __vsubfp(a.m_Vector, b.m_Vector);
    return __vmsum3fp(d, d).x;
}

cProximityCheck::cProximityCheck(cScriptHost* pHost, cScriptHost* pTarget, float fRadius)
    : m_pHost(pHost),
      m_pTarget(pTarget),
      m_fRadiusSq(fRadius * fRadius),
      m_nID(ms_nNextID++),
      m_eType(eCheckType_Target)
{
    m_vecPosition.m_Vector.x = 0.0f;
    m_vecPosition.m_Vector.y = 0.0f;
    m_vecPosition.m_Vector.z = 0.0f;
    m_bInProximity = IsInProximity();
}

bool cProximityCheck::IsInProximity()
{
    if (m_eType == eCheckType_Target)
    {
        cScriptHost* pHost = m_pHost;
        cScriptHost* pTarget = m_pTarget;
        if (pHost != 0 && pTarget != 0)
        {
            Fun_Runtime::Vec3 vecHost = pHost->RetScriptPosition();
            Fun_Runtime::Vec3 vecTarget = pTarget->RetScriptPosition();
            return DistanceSq(vecTarget, vecHost) <= m_fRadiusSq;
        }
    }
    else if (m_eType == eCheckType_Position)
    {
        cScriptHost* pHost = m_pHost;
        if (pHost != 0)
        {
            Fun_Runtime::Vec3 vecHost = pHost->RetScriptPosition();
            return DistanceSq(m_vecPosition, vecHost) <= m_fRadiusSq;
        }
    }
    return false;
}

void cProximityCheck::Update()
{
    bool bInProximity = IsInProximity();
    if (m_bInProximity && !bInProximity)
    {
        cAIEventManager* pManager = g_pAIEventManager;
        if (pManager->RetNumQueuedEvents() < cAIEventManager::kMaxQueuedEvents)
        {
            cTargetNotInProximityEvent* pEvent = (cTargetNotInProximityEvent*)g_AIEventPool.Allocate(sizeof(cTargetNotInProximityEvent));
            if (pEvent != 0)
            {
                ::new (pEvent) cTargetNotInProximityEvent(m_pHost, m_nID);
            }
            pManager->Post(pEvent);
        }
    }
    else if (!m_bInProximity && bInProximity)
    {
        cAIEventManager* pManager = g_pAIEventManager;
        if (pManager->RetNumQueuedEvents() < cAIEventManager::kMaxQueuedEvents)
        {
            cTargetInProximityEvent* pEvent = (cTargetInProximityEvent*)g_AIEventPool.Allocate(sizeof(cTargetInProximityEvent));
            if (pEvent != 0)
            {
                ::new (pEvent) cTargetInProximityEvent(m_pHost, m_nID);
            }
            pManager->Post(pEvent);
        }
    }
    m_bInProximity = bInProximity;
}

cProximityCheck& cProximityCheck::operator=(const cProximityCheck& other)
{
    m_pHost = other.m_pHost;
    m_pTarget = other.m_pTarget;
    m_vecPosition = other.m_vecPosition;
    m_fRadiusSq = other.m_fRadiusSq;
    m_bInProximity = other.m_bInProximity;
    m_nID = other.m_nID;
    m_eType = other.m_eType;
    return *this;
}

// S151 batch3 functions without a modelled class yet: free functions named by retail address.
void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)
extern char Vtbl_8207B5B4[]; // retail 8207B5B4
// retail 82173248: destroys the two safe pointers (m_pTarget, then m_pHost).
cProximityCheck::~cProximityCheck()
{
}

// retail 821735F0
void* sub_821735F0()
{
    char* p = (char*)sub_82185520(8);
    if (p)
    {
        *(int*)(p + 4) = 0;
        *(char**)p = Vtbl_8207B5B4;
        return p;
    }
    return 0;
}

extern char g_Unknown82DEE664[]; // retail 82DEE664 (data object)

// retail 82169DD0: vtable 8207B5B4 slot 1 - returns the address of the data object at 82DEE664 (PROVISIONAL name)
void* cProximityCheck_Slot1_82169DD0()
{
    return g_Unknown82DEE664;
}


extern char g_Unknown82DEE52C[]; // retail 82DEE52C (data object)

// retail 8216A778: vtable 8207B5B4 slot 10 - returns the address of the data object at 82DEE52C (PROVISIONAL name)
void* cProximityCheck_Slot10_8216A778()
{
    return g_Unknown82DEE52C;
}
