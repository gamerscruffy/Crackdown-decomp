#include "fundamental/Memory.h"
#include "gameobjectmanager/cGameBase.h"

// Crowd threat manager (Crowd/Crowd/crowdThreatRTW.cpp). The class is not modeled yet.
extern char* g_pCrowdThreatManager_82DE2614;                  // retail 82DE2614 (lazily created singleton, 0x183D0 bytes)
extern void* sub_82335D98(void* pMem);                        // retail 82335D98 (constructor), declared only

// retail 82335F28 - PROVISIONAL name: creates the crowd threat manager singleton if it does not exist yet.
char* CrowdThreatManager_Create_82335F28()
{
    if (g_pCrowdThreatManager_82DE2614 == 0)
    {
        void* pMem = Fun_Runtime::FunMalloc(0x183D0, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x4E);
        if (pMem == 0)
            g_pCrowdThreatManager_82DE2614 = 0;
        else
            g_pCrowdThreatManager_82DE2614 = static_cast<char*>(sub_82335D98(pMem));
    }
    return g_pCrowdThreatManager_82DE2614;
}

// retail 82335D50 - PROVISIONAL name: vtable 82096B80 (crowd threat manager) slot 3; clears the first four words of the object.
void CrowdThreatManager_Unknown82335D50(int* pThis)
{
    pThis[0] = 0;
    pThis[1] = 0;
    pThis[2] = 0;
    pThis[3] = 0;
}

// retail 82335D88 - PROVISIONAL name: vtable 82096B80 slot 4; returns the class name string at 82096724.
const char* CrowdThreatManager_RetName_82335D88()
{
    return "Crowd Threat Manager";
}
