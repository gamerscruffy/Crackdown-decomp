// z:\rtw\depts\prog\libraries\shared\ai\agents\cmoveagent.h (partial)
#ifndef CMOVEAGENT_H
#define CMOVEAGENT_H

#include "ai/agents/cAgent.h"
#include "fundamental/Vector.h"

namespace AI
{
    class cMoveAgent : public cAgent
    {
    public:
        virtual void vf15();                                                   // slot 15
        virtual void SetDestination(const Fun_Runtime::Vec3& vDestination, bool bForced,
                                    bool bRememberOldDestination);             // slot 16 (+0x40)

        // CD2 names (inlined there too).
        void SetStuckTimeout(float fStuckTimeout) { m_fStuckTimeout = fStuckTimeout; }
        void SetUsePrecision(bool bUsePrecision) { m_bUsePrecision = bUsePrecision; }

        unsigned char m_Unknown08[0x94 - 0x08];
        float m_fStuckTimeout;      // +0x94
        bool m_bUsePrecision;       // +0x98
    };
}

#endif // CMOVEAGENT_H
