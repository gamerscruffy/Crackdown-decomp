// z:\rtw\depts\prog\libraries\shared\ai\DangerousObjectManager\cDangerousObjectManager.h (part)
// cDangerousObjectManager: a singly linked list of cDangerousObject nodes (size 0x0C, vtable 8207C5B0 with only the
// destructor). cAiManager's constructor 821459B8 creates it (inline constructor below) into its +0x1E4, and
// cAiManager::Update 821472F8 runs Update. Member names are PROVISIONAL unless noted.
#ifndef CDANGEROUSOBJECTMANAGER_H
#define CDANGEROUSOBJECTMANAGER_H

#include "ai/DangerousObjectManager/cDangerousObject.h"

class cDangerousObjectManager
{
public:
    cDangerousObjectManager() : m_pHead(0), m_nCount(0) { ms_pInstance = this; }
    virtual ~cDangerousObjectManager(); // retail 82173788 (deleting 82173720)

    // retail 82173800 PROVISIONAL name: pushes a node for pObject at the head and returns it (the callers
    // 824D69A0 / 82518420 then increment its m_nRefCount).
    cDangerousObject* AddDangerousObject(cNonGameBase* pObject);
    // retail 821738C0 PROVISIONAL name (cAiManager::Update calls it): frees every node whose m_nRefCount is 0.
    void Update();

    static cDangerousObjectManager* ms_pInstance; // retail 82DE2398 PROVISIONAL name

    cDangerousObject* m_pHead; // +0x04
    int m_nCount;              // +0x08
};

#endif // CDANGEROUSOBJECTMANAGER_H
