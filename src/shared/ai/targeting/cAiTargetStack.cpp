// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetStack.cpp (part; path from its assert strings).
#include "cAiTargetStack.h"
#include "cAiTargetInfo.h"
#include "cAiTargetPositionInfo.h"
#include <string.h>
#include "gameobjectmanager/GOMManager.h"

// retail 821F2728 (called from cCharacterEntityIF's constructor for the member at +0x994)
cAiTargetStack::cAiTargetStack()
{
    m_pOwner = 0;
    m_pTarget = Fun_Runtime::cSafeDeletablePointer<cGameBase>(0);
    m_TargetInfoStack.reserve(4);
    m_TargetInfos.reserve(12);
}

// retail 821F2838: the member destructors run in reverse order (+0x24 vector, +0x14 vector, +0x04 safe pointer).
cAiTargetStack::~cAiTargetStack()
{
}

// retail 821F28B0 (PROVISIONAL name): stores the owner and spawns a "TargetMarker" object (no transform), then points the
// safe target pointer at it.
void cAiTargetStack::SpawnTargetMarker(cCharacterEntityIF* pOwner)
{
    m_pOwner = pOwner;
    cNonGameBase* pMarker = SpawnClassAtMatrix(g_pClass_cTargetMarker, "TargetMarker", *(const Fun_Runtime::Mtx*)0, 0, false, 0, 0, 0, 0.0f);
    m_pTarget = Fun_Runtime::cSafeDeletablePointer<cGameBase>(static_cast<cGameBase*>(pMarker));
}

// retail 821F2AD8 (PROVISIONAL name).
void cAiTargetStack::PopTargetInfo()
{
    if (!m_TargetInfoStack.empty())
    {
        cAiTargetInfo* pCurrent = m_TargetInfoStack.back();
        if (pCurrent != 0)
        {
            pCurrent->OnInactive();
            pCurrent->RemoveReference();
            if (!m_TargetInfoStack.empty())
            {
                m_TargetInfoStack.pop_back();
            }
            if (!m_TargetInfoStack.empty())
            {
                cAiTargetInfo* pPrevious = m_TargetInfoStack.back();
                if (pPrevious != 0)
                {
                    pPrevious->OnActive();
                }
            }
        }
    }
}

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

// retail 821F5A40 / 821F4FE8: cAiTargetObjectInfo / cAiTargetCharacterInfo constructors.
extern cAiTargetInfo* sub_821F5A40(void* pMem, cAiTargetStack* pStack, cScriptHost* pTarget);
extern cAiTargetInfo* sub_821F4FE8(void* pMem, cAiTargetStack* pStack, char* pCharacter);
extern unsigned int g_uClassId_8306BC3C; // 8306BC3C
extern unsigned int g_uClassId_82DEC6E0; // 82DEC6E0

// retail 821F2D50
cAiTargetInfo* cAiTargetStack::AddTargetObject_821F2D50(cScriptHost* pTarget, unsigned int nFlags)
{
    cAiTargetInfo* pTargetInfo = FindTargetInfo(pTarget);
    if (pTargetInfo)
    {
        pTargetInfo->AddReference();
        pTargetInfo->SetFlags(nFlags);
        return pTargetInfo;
    }
    typedef bool (*tIsKindOf)(void*, unsigned int);
    char* pOwner = *(char**)((char*)m_pOwner + 0x124);
    pOwner = pOwner ? pOwner - 0x20 : 0;
    char* pObject = *(char**)(pOwner + 0x18a0);
    if (pObject && (*(tIsKindOf**)(pObject + 0x34))[1](pObject + 0x34, g_uClassId_8306BC3C))
        *(int*)(pObject + 0x544) = 0;
    char* pHost = (char*)pTarget + 0x14;
    if ((*(tIsKindOf**)pHost)[1](pHost, g_uClassId_82DEC6E0))
    {
        void* pMem = new(eMem_AI, __FILE__, 0xd4) char[0x180];
        pTargetInfo = pMem ? sub_821F4FE8(pMem, this, (char*)pTarget - 0x20) : 0;
    }
    else
    {
        void* pMem = new(eMem_AI, __FILE__, 0xd6) char[0x160];
        pTargetInfo = pMem ? sub_821F5A40(pMem, this, pTarget) : 0;
    }
    pTargetInfo->CalcLastKnownTargetInfo();
    memcpy((char*)pTargetInfo + 0x140, (char*)pTargetInfo + 0x100, 0x10);
    pTargetInfo->CalcFacingTargetInfo();
    pTargetInfo->CalcSuppressingFireInfo();
    pTargetInfo->SetFlags(nFlags);
    m_TargetInfos.push_back(pTargetInfo);
    pTargetInfo->AddReference();
    return pTargetInfo;
}

// retail 821F2EE8
cAiTargetInfo* cAiTargetStack::AddTarget(cScriptHost* pTarget, const Fun_Runtime::Vec3& vPosition, unsigned int nFlags)
{
    cAiTargetInfo* pTargetInfo = FindTargetInfo(pTarget);
    if (pTargetInfo)
    {
        pTargetInfo->AddReference();
        pTargetInfo->SetFlags(nFlags);
        pTargetInfo->OnDetectedTargetPosition(vPosition);
        return pTargetInfo;
    }
    typedef bool (*tIsKindOf)(void*, unsigned int);
    char* pOwner = *(char**)((char*)m_pOwner + 0x124);
    pOwner = pOwner ? pOwner - 0x20 : 0;
    char* pObject = *(char**)(pOwner + 0x18a0);
    if (pObject && (*(tIsKindOf**)(pObject + 0x34))[1](pObject + 0x34, g_uClassId_8306BC3C))
        *(int*)(pObject + 0x544) = 0;
    char* pHost = (char*)pTarget + 0x14;
    if ((*(tIsKindOf**)pHost)[1](pHost, g_uClassId_82DEC6E0))
    {
        void* pMem = new(eMem_AI, __FILE__, 0xfe) char[0x180];
        pTargetInfo = pMem ? sub_821F4FE8(pMem, this, (char*)pTarget - 0x20) : 0;
    }
    else
    {
        void* pMem = new(eMem_AI, __FILE__, 0x100) char[0x160];
        pTargetInfo = pMem ? sub_821F5A40(pMem, this, pTarget) : 0;
    }
    pTargetInfo->CalcLastKnownTargetInfo();
    pTargetInfo->SetFlags(nFlags & 3);
    *((char*)pTargetInfo + 0x91) = pTargetInfo->CanUpdateLastKnownTargetInfo();
    pTargetInfo->OnDetectedTargetPosition(vPosition);
    memcpy((char*)pTargetInfo + 0x140, (char*)pTargetInfo + 0x100, 0x10);
    pTargetInfo->CalcFacingTargetInfo();
    pTargetInfo->CalcSuppressingFireInfo();
    pTargetInfo->SetFlags(nFlags & ~3);
    m_TargetInfos.push_back(pTargetInfo);
    pTargetInfo->AddReference();
    return pTargetInfo;
}

// retail 821F29E0
void cAiTargetStack::Update()
{
    cTargetInfoVector::iterator it = m_TargetInfos.begin();
    while (it != m_TargetInfos.end())
    {
        g_nTargetTick_82DE23AC = (g_nTargetTick_82DE23AC + 1) & 3;
        if ((g_nUnknown8307107C & 3) == g_nTargetTick_82DE23AC)
        {
            cAiTargetInfo* pInfo = *it;
            if (pInfo->m_nNumReferences == 0)
            {
                delete pInfo;
                it = m_TargetInfos.erase(it);
                continue;
            }
            pInfo->Update();
        }
        ++it;
    }
}
