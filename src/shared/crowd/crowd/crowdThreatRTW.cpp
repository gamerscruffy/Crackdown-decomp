#include "fundamental/Memory.h"
#include "gameobjectmanager/cGameBase.h"
#include "script/cScriptHost.h"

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

extern unsigned char g_bUnknown82BAA3C9; // retail 82BAA3C9
extern void CrowdPhysicsManager_AddSample_82336020(char* pThis, __vector4 vPos, int nValue, unsigned char bQueue, float fValue); // retail 82336020

// retail 823374A8 - PROVISIONAL name: vtable 82096B80 slot 2. Events from the watched sender add a threat sample at
// their position; everything else goes to the script host.
void CrowdThreatManager_OnEvent_823374A8(char* pThis, char* pEvent)
{
    if (!g_bUnknown82BAA3C9)
        return;
    char* pWatched = *(char**)(pThis + 0x183C4);
    if (pWatched != 0 && *(int*)(pWatched + 0x34) == *(int*)(*(char**)(pEvent + 0x3C) + 0x34))
    {
        ((void (*)(void*))(*(void***)pEvent)[0x24 / 4])(pEvent);
        switch (*(int*)(pEvent + 0x28))
        {
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        {
            float vBuffer[3];
            const float* pPos = ((const float* (*)(float*, void*))(*(void***)pEvent)[0xC / 4])(vBuffer, pEvent);
            __vector4 vLeft = __lvlx(pPos, 0);
            __vector4 vRight = __lvrx(pPos, 12);
            __vector4 vPos = __vor(vLeft, __vsldoi(vRight, vRight, 4));
            CrowdPhysicsManager_AddSample_82336020(pThis, vPos, 0xBB8, 0, *(float*)(pEvent + 0x40));
            break;
        }
        }
    }
    else
        reinterpret_cast<cScriptHost*>(pThis)->cScriptHost::OnEvent(reinterpret_cast<cScriptHost*>(pEvent));
}
