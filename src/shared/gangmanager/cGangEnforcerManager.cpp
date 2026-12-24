// Gang enforcer manager (GangManager/cGangEnforcerManager.cpp). Class not modeled; raw offsets.
#include "fundamental/cParser.h"
#include "fundamental/Memory.h"
#include "commandprocessor/cConsoleCommand.h"
#include "cGangEnforcerManager.h"
#include <new>
#include "graphicaldebug/console.h"

extern void ConsoleCmd_showenforcerrating(void* pObject, wchar_t* pArgs);
extern void sub_823C6740(void* pObject, wchar_t* pArgs); // "toggleEnforcerManager"
extern void ConsoleCmd_setenforcerrating_823C6758(void* pObject, wchar_t* pArgs); // "setenforcerrating"
extern Cmd::cConsoleCommand g_cmdShowEnforcerRating_8307F694;
extern Cmd::cConsoleCommand g_cmdToggleEnforcerManager_8307F654;
extern Cmd::cConsoleCommand g_cmdSetEnforcerRating_8307F674;
extern char* g_pGangEnforcerManager_82D85294;
extern void* g_pUnknown82DE27F4;
extern void sub_823CA378(void* pThis, float fRating);
namespace GDb { void ConsoleOutput(const wchar_t* fmt, ...); }

// retail 823C68B8
void cGangEnforcerManager_Create_823C68B8() // PROVISIONAL name
{
    g_cmdShowEnforcerRating_8307F694.Add(L"showenforcerrating", ConsoleCmd_showenforcerrating, 0, L"", L"GangEnforcers", false, 0);
    g_cmdToggleEnforcerManager_8307F654.Add(L"toggleEnforcerManager", sub_823C6740, 0, L"", L"GangEnforcers", false, 0);
    g_cmdSetEnforcerRating_8307F674.Add(L"setenforcerrating", ConsoleCmd_setenforcerrating_823C6758, 0, L"", L"GangEnforcers", false, 0);
    char* p = new((eMemType)3, "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\GangManager\\cGangEnforcerManager.cpp", 0x51) char[0x38];
    if (p)
    {
        new (p + 0x10) Fun_Runtime::cQList<sGangEnforcerEntry, 10, 0>;
        new (p + 0x24) Fun_Runtime::cQList<sGangEnforcerRef, 10, 0>;
        *(int*)(p + 0) = 0;
        g_pGangEnforcerManager_82D85294 = p;
        *(int*)(p + 4) = 0;
        *(int*)(p + 8) = 0;
        *(int*)(p + 0xc) = 0;
    }
    else
        g_pGangEnforcerManager_82D85294 = 0;
}

// retail 823C6FD0
QLIST_WITH_POOL_CTOR(sGangEnforcerEntry, 10)

extern char Glob_820A1900[]; // cQList vtable
extern void sub_823C7310(void* pPool, void* pNode); // pool: give a node back

// retail 823C70B8: cQList<sGangEnforcerEntry, 10, 0> destructor body (raw offsets: pool at +4, head at +8, tail +0xC,
// count +0x10): hands every node back to the pool, clears the pool's owner (+0x1C), then deletes the pool through
// its virtual deleting destructor.
void sub_823C70B8(int* pThis)
{
    pThis[0] = (int)Glob_820A1900;
    int* pPool = (int*)pThis[1];
    if (pPool != 0)
    {
        int* pNode = (int*)pThis[2];
        if (pNode != 0)
        {
            int* pNext;
            do
            {
                pNext = (int*)pNode[1];
                sub_823C7310((void*)pThis[1], pNode);
                pNode = pNext;
            } while (pNext != 0);
        }
        pThis[4] = 0;
        pThis[3] = 0;
        pThis[2] = 0;
        ((int*)pThis[1])[7] = 0;
    }
    pPool = (int*)pThis[1];
    if (pPool != 0)
    {
        typedef void (*tDtor)(void* pObj, int nFlags);
        ((tDtor)(*(void***)pPool)[0])(pPool, 1);
        pThis[1] = 0;
    }
    pThis[3] = 0;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[1] = 0;
}

// retail 823C7158
QLIST_WITH_POOL_CTOR(sGangEnforcerRef, 10)

// retail 823C6758
void ConsoleCmd_setenforcerrating_823C6758(void* pObject, wchar_t* pArgs) // PROVISIONAL name
{
    Fun_Runtime::cParser parser;
    parser.InitString(pArgs);
    int nValue = 0;
    if (parser.HaveInt32(&nValue))
    {
        int nGang = nValue + 0x24;
        nValue = 0;
        void* pGang = ((void**)g_pUnknown82DE27F4)[nGang];
        if (pGang && parser.HaveInt32(&nValue))
        {
            int nRating = nValue;
            sub_823CA378(((void**)g_pUnknown82DE27F4)[nGang], (float)nRating);
            GDb::ConsoleOutput(L"Enforcer rating of gang %S set to %d", (*(const char*(***)(void*))pGang)[4](pGang), nRating);
        }
    }
}

extern float g_afUnknown830A5B98[]; // retail 830A5B98: per-gang boss alive multiplier (PROVISIONAL name)

// retail 8250F798: console command "setbossalivemult" (<gang> <multiplier 0..1>).
void ConsoleCmd_setbossalivemult(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    parser.InitString(pArgs);
    int nGang = 0;
    if (!parser.HaveInt32(&nGang))
        return;
    float fMultiplier = 1.0f;
    // ORIGINAL BUG: the gang number is not range checked
    char* pGang = ((char**)g_pUnknown82DE27F4)[nGang + 0x24];
    if (pGang == 0 || !parser.HaveFlint(&fMultiplier))
        return;
    float fClamped = fMultiplier >= 0.0f ? fMultiplier : 0.0f;
    fClamped = fClamped - 1.0f >= 0.0f ? 1.0f : fClamped;
    g_afUnknown830A5B98[nGang] = fClamped;
    const char* pName = ((const char* (*)(void*))(*(void***)pGang)[0x10 / 4])(pGang);
    GDb::ConsoleOutput(L"Population boss alive multiplier of gang %S set to %f", pName, fClamped);
}
