// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeManager.h (part)
// cAmbientCrimeManager: cNonGameBase-derived (constructor 821F7C80, destructor 821F7E20; instance layout not
// modelled). Its script library (exposure 821F77D0) is static functions working on static containers of crime
// records (82E03CA0..82E03CC8). Container and member names are PROVISIONAL; script names are noted per function.
#ifndef AI_CAMBIENTCRIMEMANAGER_H
#define AI_CAMBIENTCRIMEMANAGER_H

#include "fundamental/Memory.h"
#include "cAmbientCrimeInstanceInfo.h"
#include <vector>
#include <list>

class cAmbientCrimeInstance;
class cAmbientCrimeType;

class cAmbientCrimeManager
{
public:
    // retail 821F7EE8, script "NewType": creates a crime type named pName and adds it to ms_Types.
    static cAmbientCrimeType* NewType(const char* pName);
    // retail 821F7FE0, script "DeleteType": ends queued instances, drops pType's instance records, deletes pType.
    static void DeleteType(cAmbientCrimeType* pType);
    // retail 821F81E0 (no .pdata). PROVISIONAL name: the type named pName, or null.
    static cAmbientCrimeType* RetType(const char* pName);
    // retail 821F8290, script "RegisterNewInstance": records a crime instance that script may start later.
    static void RegisterNewInstance(const char* pTypeName, const char* pName, const char* pInfoName, int nUnknown);
    // retail 821F8318, script "NewInstance": starts the nIndex'th registered instance at its cInfo's position.
    static cAmbientCrimeInstance* NewInstance(unsigned int nIndex);
    // retail 821F83E8, script "SetHasEnded": queues the record for EndInstance (once).
    static void SetHasEnded(const char* pName);
    // retail 821F84C0 (no .pdata). PROVISIONAL name: the record named pName, or null.
    static cAmbientCrimeInstanceInfo* RetInstanceInfo(const char* pName);
    // retail 821F8570 PROVISIONAL name: has the record's type destroy its instance, then drops the instance.
    static void EndInstance(cAmbientCrimeInstanceInfo* pInfo);
    // retail 821F87B0 PROVISIONAL name: runs EndInstance on every queued record and empties the queue.
    static void EndQueuedInstances();
    // retail 821F8CF8, script "RetInstanceIndex".
    static int RetInstanceIndex(const char* pName);
    // retail 821F91B8, script "RetDoBossAndFinaleCrimeChecks".
    static bool RetDoBossAndFinaleCrimeChecks();

    typedef std::list<cAmbientCrimeType*, Fun_Runtime::cAllocator<cAmbientCrimeType*, eMem_AI> > cTypeList;
    typedef std::vector<cAmbientCrimeInstanceInfo*, Fun_Runtime::cAllocator<cAmbientCrimeInstanceInfo*, eMem_AI> >
        cInstanceInfoVector;
    typedef std::list<cAmbientCrimeInstance*, Fun_Runtime::cAllocator<cAmbientCrimeInstance*, eMem_AI> > cInstanceList;
    typedef std::list<cAmbientCrimeInstanceInfo*, Fun_Runtime::cAllocator<cAmbientCrimeInstanceInfo*, eMem_AI> >
        cInstanceInfoList;

    static cTypeList ms_Types;                       // retail 82E03C94 (insert 821F9BC8)
    static cInstanceInfoVector ms_InstanceInfos;     // retail 82E03CA0 (push_back 821F98C0)
    static cInstanceList ms_Instances;               // retail 82E03CB0 (insert 821F9DC8)
    static cInstanceInfoList ms_EndedInstanceInfos;  // retail 82E03CBC (insert 821F9EA8, clear 821F9B40)
    static int RetNumActiveInstances();     // retail 821F7030 (script)
    static int RetNumInstances();           // retail 821F7040 (script)
    static void SetNumberOfNPCSlots(int nSlots); // retail 821F7EC8 (script), stores 82D3339C
    static unsigned int Unknown821F7070(); // retail 821F7070 PROVISIONAL name: number of registered types (ms_Types size)
    static void Unknown821F7ED8(int nCount); // retail 821F7ED8 PROVISIONAL name: sets the number of records checked per call (82D33394)
    static void Unknown821F91A0(int nIndex, int nValue); // retail 821F91A0 PROVISIONAL name: stores nValue at index nIndex of the table at 82D33370 (the per-type limit read by the instance check)
    static int ms_anUnknown82D30F84[9];              // retail 82D30F84, per m_nUnknown50: sum of live m_nUnknown40
    static int ms_nUnknown82D33398;                  // retail 82D33398, sum of live records' m_nUnknown40
    static int ms_nUnknown82D333A0;                  // retail 82D333A0, reset by RegisterNewInstance
};

#endif // AI_CAMBIENTCRIMEMANAGER_H
