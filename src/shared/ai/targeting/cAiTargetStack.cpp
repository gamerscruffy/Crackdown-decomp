// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetStack.cpp (part; path from its assert strings).
#include "cAiTargetStack.h"
#include "cAiTargetInfo.h"
#include "cAiTargetPositionInfo.h"

// retail 821F2BB8: linear search of the target info list by target.
cAiTargetInfo* cAiTargetStack::FindTargetInfo(cScriptHost* pTarget)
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

// retail 821F2C40: the constructor is inlined; the new info is listed even when the allocation failed.
cAiTargetInfo* cAiTargetStack::CreatePositionTargetInfo(const Fun_Runtime::Vec3& vPosition, unsigned int nFlags)
{
    cAiTargetInfo* pTargetInfo = new(eMem_AI, __FILE__, 175) cAiTargetPositionInfo(this, vPosition, nFlags);
    m_TargetInfos.push_back(pTargetInfo);
    pTargetInfo->AddReference();
    return pTargetInfo;
}

// retail 821F30E0.
void cAiTargetStack::SetTargetInfo(cAiTargetInfo* pTargetInfo)
{
    if (!m_TargetInfoStack.empty())
    {
        cAiTargetInfo* pCurrent = m_TargetInfoStack.back();
        if (pCurrent != 0)
        {
            pCurrent->OnInactive();
        }
    }
    m_TargetInfoStack.push_back(pTargetInfo);
    pTargetInfo->AddReference();
    pTargetInfo->OnActive();
}
