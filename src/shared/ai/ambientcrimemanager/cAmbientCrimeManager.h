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

class cAmbientCrimeManager
{
public:
    // retail 821F8290, script "RegisterNewInstance": records a crime instance that script may start later.
    static void RegisterNewInstance(const char* pTypeName, const char* pName, const char* pInfoName, int nUnknown);
    // retail 821F8318, script "NewInstance": starts the nIndex'th registered instance at its cInfo's position.
    static cAmbientCrimeInstance* NewInstance(unsigned int nIndex);
    // retail 821F83E8, script "SetHasEnded": queues the record for EndInstance (once).
    static void SetHasEnded(const char* pName);
    // retail 821F84C0 (no .pdata). PROVISIONAL name: the record named pName, or null.
    static cAmbientCrimeInstanceInfo* RetInstanceInfo(const char* pName);
    // retail 821F8570 PROVISIONAL name: has the record's type destroy its instance, then drops the instance.
    static void EndInstance(cAmbientCrimeInstanceInfo* pInfo); // declared only
    // retail 821F87B0 PROVISIONAL name: runs EndInstance on every queued record and empties the queue.
    static void EndQueuedInstances();

    typedef std::vector<cAmbientCrimeInstanceInfo*, Fun_Runtime::cAllocator<cAmbientCrimeInstanceInfo*, eMem_AI> >
        cInstanceInfoVector;
    typedef std::list<cAmbientCrimeInstance*, Fun_Runtime::cAllocator<cAmbientCrimeInstance*, eMem_AI> > cInstanceList;
    typedef std::list<cAmbientCrimeInstanceInfo*, Fun_Runtime::cAllocator<cAmbientCrimeInstanceInfo*, eMem_AI> >
        cInstanceInfoList;

    static cInstanceInfoVector ms_InstanceInfos;     // retail 82E03CA0 (push_back 821F98C0)
    static cInstanceList ms_Instances;               // retail 82E03CB0 (insert 821F9DC8)
    static cInstanceInfoList ms_EndedInstanceInfos;  // retail 82E03CBC (insert 821F9EA8, clear 821F9B40)
    static int ms_nUnknown82D333A0;                  // retail 82D333A0, reset by RegisterNewInstance
};

#endif // AI_CAMBIENTCRIMEMANAGER_H
