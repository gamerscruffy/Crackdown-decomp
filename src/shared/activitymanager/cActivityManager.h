// z:\rtw\depts\prog\libraries\shared\activitymanager\cActivityManager.h (path from Burn's PDB / retail string in 821324A8)
// ONLY what cNonGameBase::Term needs; layout and the member names marked PROVISIONAL are guesses from the call
// shapes. Burn's cActivityManager derives GDb::cDebugPageHandler and owns m_ActivityVolumeMgr (0x40) and
// m_PersistenceMgr (0x110); CD1's layout differs (the persistence controllers Term touches sit at +0x120, 0xA0 apart).
#ifndef CACTIVITYMANAGER_H
#define CACTIVITYMANAGER_H

#include <map>
#include "fundamental/Vector.h"

class cNonGameBase;

namespace GOM { class cSpawner; }

namespace Fun_Runtime { class cClass; }

namespace Activity
{

// PROVISIONAL name: one entry of the array at cActivityManager+0x120, indexed by persistence type (bit i of
// cNonGameBase+0xF4 says the object is held by entry i). Burn has a vehicle and a prop persistence controller.
class cPersistenceController
{
public:
    void RemovePersistingObject(cNonGameBase* pObject); // retail 821300D0 PROVISIONAL name
    // retail 82136200 (not decompiled), PROVISIONAL name: true when any of the volume pointers at +0x20 (count
    // byte at +0x28) answers its vtable slot +0x0C with true for vPosition. cTeam::IsAnyoneWithinActivityVolume
    // calls it on element 0, so this element may be CD1's activity volume list rather than a persistence controller.
    bool IsPositionInside(const Fun_Runtime::Vec3& vPosition);
    bool IsPositionInsideExcept(const Fun_Runtime::Vec3& vPosition, const void* pExclude); // retail 82136180, PROVISIONAL name
    unsigned char m_Unknown00[0x70];
    std::map<int, cNonGameBase*> m_Objects; // +0x70 PROVISIONAL name and value type: keyed by RetUniqueID
    unsigned char m_Unknown7C[0xA0 - 0x7C];
};

// PROVISIONAL names: two counted persistence slots, whose maximum cPersistenceProfile tunes.
class cPersistenceSlots
{
public:
    void SetMaximum(unsigned int nMaximum, int nSlot); // retail 82138170, PROVISIONAL name
    unsigned char m_Unknown00[4];
    struct sSlot
    {
        unsigned char m_Unknown00[0xC];
        int m_nCount;            // +0x0C
        unsigned int m_nMaximum; // +0x10
    } m_aSlots[2]; // +0x04
};

// PROVISIONAL names: the three sets the profile tunes.
struct sPersistenceSet
{
    cPersistenceSlots m_Slots;
    float m_fScale; // +0x2C: the profile stores its value times 0.01
};

// PROVISIONAL name: the block at cActivityManager+0x270 holding the three sets.
struct sPersistenceSettings
{
    unsigned char m_Unknown00[4];
    sPersistenceSet m_aSets[3]; // +0x04, 0x30 apart
    void DestroySlots(); // retail 82137F58, PROVISIONAL name
};

// retail 821348D8 (not decompiled): the streaming priorities for an object.
void Unknown821348D8(::cNonGameBase* pObject, float* pRenderPriority, float* pPriority);
// retail 821349D8 (not decompiled): the streaming priorities for a position and importance.
void Unknown821349D8(const Fun_Runtime::Vec3& vPosition, int nImportance, float* pRenderPriority, float* pPriority);

class cActivityManager
{
public:
    // Burn: static cActivityManager& RetActivityManager(), which asserts the instance exists. Retail inlines the
    // null test and calls 821324A8 (the assert path, string "ActivityManager") when it fails.
    static cActivityManager& RetActivityManager()
    {
        if (ms_pActivityManager == 0)
        {
            ActivityManagerMissing();
        }
        return *ms_pActivityManager;
    }
    static void ActivityManagerMissing(); // retail 821324A8, PROVISIONAL name

    // retail 821319D0, PROVISIONAL name, declared only.
    bool Unknown821319D0(const Fun_Runtime::cClass& rClass);
    // retail 82131A88 (PROVISIONAL name): when the object's class passes Unknown821319D0, runs the object's leave-renderable (flags & 0x1E) and Virtual_68 (flags & 1) hooks for the states it has entered.
    void Unknown82131A88(::cNonGameBase* pObject, unsigned int nFlags);

    unsigned char m_Unknown00[0x120];
    cPersistenceController m_aPersistenceControllers[2]; // +0x120 PROVISIONAL
    unsigned char m_Unknown260[0x270 - 0x260];
    sPersistenceSettings m_PersistenceSettings;                   // +0x270 PROVISIONAL
    unsigned char m_Unknown304[0x509 - 0x304];
    bool m_bUnknown509;                                           // +0x509 PROVISIONAL name: spawns get streaming priorities
    static cActivityManager* ms_pActivityManager;        // retail 82DE2338

    // Neither is decompiled. Used by cManagerBase::Spawn when the class has no free slot, and to do the spawn.
    ::cNonGameBase* Unknown821323C0(const Fun_Runtime::cClass& cls); // retail 821323C0
    void Unknown82131198(GOM::cSpawner& spawner);                    // retail 82131198
    void Unknown82131318();                                          // retail 82131318 (PROVISIONAL name)
    int Unknown82131278(char* pObject);                              // retail 82131278 (PROVISIONAL name)
};

} // namespace Activity

#endif // CACTIVITYMANAGER_H
