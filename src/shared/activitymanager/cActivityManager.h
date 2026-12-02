// z:\rtw\depts\prog\libraries\shared\activitymanager\cActivityManager.h (path from Burn's PDB / retail string in 821324A8)
// ONLY what cNonGameBase::Term needs; layout and the member names marked PROVISIONAL are guesses from the call
// shapes. Burn's cActivityManager derives GDb::cDebugPageHandler and owns m_ActivityVolumeMgr (0x40) and
// m_PersistenceMgr (0x110); CD1's layout differs (the persistence controllers Term touches sit at +0x120, 0xA0 apart).
#ifndef CACTIVITYMANAGER_H
#define CACTIVITYMANAGER_H

class cNonGameBase;

namespace Activity
{

// PROVISIONAL name: one entry of the array at cActivityManager+0x120, indexed by persistence type (bit i of
// cNonGameBase+0xF4 says the object is held by entry i). Burn has a vehicle and a prop persistence controller.
class cPersistenceController
{
public:
    void RemovePersistingObject(cNonGameBase* pObject); // retail 821300D0 PROVISIONAL name
    unsigned char m_Unknown00[0xA0];
};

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

    unsigned char m_Unknown00[0x120];
    cPersistenceController m_aPersistenceControllers[2]; // +0x120 PROVISIONAL
    static cActivityManager* ms_pActivityManager;        // retail 82DE2338
};

} // namespace Activity

#endif // CACTIVITYMANAGER_H
