// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cAIInterestingObjectManager.h (part)
// cAIInterestingObjectManager: owner of every cInterestingObject. Constructor retail 821FB308 (called from
// cAiManager 821459B8) inlines the cScriptHost base, sets vtables 82082ED4 / 8207C2F0 and stores `this` in the
// singleton pointer 82DE23BC. Only the members the decompiled code touches are named.
#ifndef AI_CAIINTERESTINGOBJECTMANAGER_H
#define AI_CAIINTERESTINGOBJECTMANAGER_H

#include "script/cScriptHost.h"

class cAIInterestingObjectManager : public cScriptHost
{
public:
    static cAIInterestingObjectManager* ms_pInstance; // retail 82DE23BC (PROVISIONAL name)

    // Inlined into the cDynamicInterestingObject constructor (PROVISIONAL name).
    unsigned short NewDynamicID() { return ++m_nLastDynamicID; }

    unsigned char m_Unknown1C[0x23C - 0x1C];
    unsigned short m_nUnknown23C;    // +0x23C zeroed by the constructor
    unsigned short m_nLastDynamicID; // +0x23E PROVISIONAL name: pre-incremented for each new cDynamicInterestingObject
};

#endif // AI_CAIINTERESTINGOBJECTMANAGER_H
