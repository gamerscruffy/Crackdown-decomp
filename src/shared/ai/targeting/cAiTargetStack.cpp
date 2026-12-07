// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetStack.cpp (part; path from its assert strings).
#include "cAiTargetStack.h"
#include "cAiTargetInfo.h"

// retail 821F2BB8: linear search of the target info list by target.
cAiTargetInfo* cAiTargetStack::FindTargetInfo(cGameBase* pTarget)
{
    for (cTargetInfoVector::iterator it = m_TargetInfos.begin(); it != m_TargetInfos.end(); ++it)
    {
        if ((*it)->RetTarget() == pTarget)
        {
            return *it;
        }
    }
    return 0;
}
