// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cAIInterestingObjectManager.h (part)
// cAIInterestingObjectManager: owner of every cInterestingObject. Constructor retail 821FB308 (called from
// cAiManager 821459B8) inlines the cScriptHost base, sets vtables 82082ED4 / 8207C2F0 and stores `this` in the
// singleton pointer 82DE23BC. Only the members the decompiled code touches are named.
#ifndef AI_CAIINTERESTINGOBJECTMANAGER_H
#define AI_CAIINTERESTINGOBJECTMANAGER_H

#include <new>
#include "script/cScriptHost.h"

class cInterestingObject;
class cNonGameBase;

// The fixed list of the static objects: end pointer, then 128 slots from +0x10 (retail 821FCE88). PROVISIONAL names.
struct sStaticInterestingObjectList
{
    cInterestingObject** m_pEnd;
    void* m_Unknown04[3];
    cInterestingObject* m_apObjects[0x80];

    void PushBack(cInterestingObject* pObject)
    {
        if (m_pEnd - m_apObjects < 0x80)
        {
            new (m_pEnd) cInterestingObject*(pObject);
            ++m_pEnd;
        }
    }
};

class cAIInterestingObjectManager : public cScriptHost
{
public:
    static cAIInterestingObjectManager* ms_pInstance; // retail 82DE23BC (PROVISIONAL name)
    static cAIInterestingObjectManager* RetInterestingObjectManager(); // retail 82144E90 (script)

    void SetMaxDynamicObjectsOfType(int nType, int nMax);      // retail 821FB870 (script)
    int RetMaxDynamicObjectsOfType(int nType) const;           // retail 821FB9A8 (script)
    unsigned short AddDynamicObject(cNonGameBase* pObject, const char* pTypeScript); // retail 821FBA20 (PROVISIONAL name)

    void UpdateDynamicObjects(float fDeltaTime); // retail 821FB610 (PROVISIONAL name; called from cAiManager::Update 821472F8)

    // Inlined into the cDynamicInterestingObject constructor (PROVISIONAL name).
    unsigned short NewDynamicID() { return ++m_nLastDynamicID; }

    unsigned char m_Unknown1C[0x20 - 0x1C];
    sStaticInterestingObjectList m_StaticObjects; // +0x20
    unsigned char m_Unknown230[0x23C - 0x230];
    unsigned short m_nUnknown23C;    // +0x23C zeroed by the constructor
    unsigned short m_nLastDynamicID; // +0x23E PROVISIONAL name: pre-incremented for each new cDynamicInterestingObject
};

#endif // AI_CAIINTERESTINGOBJECTMANAGER_H
