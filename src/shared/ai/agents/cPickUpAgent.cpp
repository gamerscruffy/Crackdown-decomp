// cPickUpAgent (evidenced by the RetName string "PickUpAgent"; agent base unmodelled)

#include <new>
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cActionFinishedEvents.h"
#include "player/cPlayer.h"

extern void* sub_82A11B20(void* pThis, void* pKey);   // retail 82A11B20
extern void sub_821645E8(void* pComp, void* pItem);   // retail 821645E8
extern char g_AIComponentKey_82DED2DC[];
extern int g_nUnknown830A33AC;

// retail 821993E8 (no .pdata): RetName virtual of cPickUpAgent (PROVISIONAL free-function form)
const char* cPickUpAgent_RetName_821993E8(void* pThis)
{
    return "PickUpAgent";
}

// retail 821993F8 (no .pdata) - PROVISIONAL name: cPickUpAgent state-checksum virtual (bumps the counter at +0x4A by 1 and adds the byte at +0x68
// into the double at +0x38).
void cPickUpAgent_Checksum_821993F8(char* pThis)
{
    unsigned char b68 = (unsigned char)pThis[0x68];
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 1;
    *(double*)(pThis + 0x38) = (double)b68 + *(double*)(pThis + 0x38);
}

// retail 82199428 - PROVISIONAL name: cPickUpAgent virtual that clears the agent's +0x68 flag and sets the owning brain's +0x7E flag.
void AI_cPickUpAgent_SetBrainFlag_82199428(char* pThis)
{
    char* pBrain = *(char**)(pThis + 0x58);
    pThis[0x68] = 0;
    pBrain[0x7E] = 1;
}

// PROVISIONAL helper: queue a pick-up-finished event for the brain (inlined at every post site)
static __forceinline void PostPickUpFinished(cAIEventManager* pManager, char* pBrain, bool bFlag)
{
    if (pManager->RetNumQueuedEvents() < cAIEventManager::kMaxQueuedEvents)
    {
        cPickUpFinishedEvent* pEvent = (cPickUpFinishedEvent*)g_AIEventPool.Allocate(sizeof(cPickUpFinishedEvent));
        if (pEvent != 0)
        {
            ::new (pEvent) cPickUpFinishedEvent((cScriptHost*)(pBrain != 0 ? pBrain + 0x20 : 0), bFlag);
        }
        pManager->Post(pEvent);
    }
}

static __forceinline char* BrainCharacter(char* pBrain)
{
    char* pRef = *(char**)(pBrain + 0x124);
    return pRef != 0 ? pRef - 0x20 : 0;
}

static __forceinline void* CharacterItem(char* pCharacter)
{
    void* pHolder = *(void**)(pCharacter + 0x1420);
    typedef void* (*tFn)(void*);
    return (*(tFn**)pHolder)[16](pHolder);
}

// retail 82199440: vtable 8207DF40 slot 7 (PROVISIONAL name)
void cPickUpAgent_Slot7_82199440(char* pThis)
{
    if (!pThis[0x68])
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        unsigned char nFlags = *(unsigned char*)(BrainCharacter(pBrain) + 0x18C3);
        if (!((nFlags & 0x80) != 0 || (nFlags & 0x10) != 0))
        {
            void* pItem = CharacterItem(BrainCharacter(pBrain));
            if (pItem == 0)
            {
                PostPickUpFinished(g_pAIEventManager, pBrain, false);
                pThis[0x68] = 1;
            }
            else if (*(void**)(BrainCharacter(pBrain) + 0x15D4) == pItem)
            {
                PostPickUpFinished(g_pAIEventManager, pBrain, true);
                pThis[0x68] = 1;
            }
            else
            {
                sub_821645E8(sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC), pItem);
            }
        }
    }

    char* pPlayer = *(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x34;
    typedef bool (*tIsType)(void*, int);
    if ((*(tIsType**)pPlayer)[1](pPlayer, g_nUnknown830A33AC))
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(int*)(BrainCharacter(pBrain) + 0x13E8) == 1 || *(int*)(BrainCharacter(pBrain) + 0x13EC) == 1)
        {
            pBrain[0x14F8] = 0;
            ((cPlayer*)pBrain)->SetAITargeting((unsigned char)pBrain[0x14F9]);
        }
    }
}

// retail 82199670: vtable 8207DF40 slot 10 - action event handler (PROVISIONAL name)
void cPickUpAgent_Slot10_82199670(char* pThis, int nA, int nB, int nC)
{
    if (nA != 3)
    {
        return;
    }

    if (nB == 4 && nC == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pCharacter = BrainCharacter(pBrain);
        bool bPickedUp = false;
        if ((pCharacter[0x1551] & 0x20) != 0 && *(void**)(pCharacter + 0x15D4) != 0)
        {
            char* pHeld = BrainCharacter(pBrain);
            void* pItem = (pHeld[0x1551] & 0x20) != 0 ? *(void**)(pHeld + 0x15D4) : 0;
            if (pItem == CharacterItem(BrainCharacter(pBrain)))
            {
                bPickedUp = true;
            }
        }
        PostPickUpFinished(g_pAIEventManager, pBrain, bPickedUp);
        pThis[0x68] = 1;
    }
    else if ((nB == 4 && nC == 2) || (nB == 6 && nC == 3))
    {
        cAIEventManager* pManager = g_pAIEventManager;
        PostPickUpFinished(pManager, *(char**)(*(char**)(pThis + 0x58) + 0xC0), false);
        pThis[0x68] = 1;
    }
}
