// z:\rtw\depts\prog\libraries\shared\gamemanager\TimeTrial\cTimeTrialGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cTimeTrialGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"

Fun_Runtime::cClass* cTimeTrialGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 30) Fun_Runtime::cClass(258, "cTimeTrialGame", 0x2E0);
    return s_pClass;
}

// retail 82B208E0: static initialiser caching the class descriptor in 83071100 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cTimeTrialGame = cTimeTrialGame::StaticCreateClass();

// retail 82B20970: static initialiser registering the class with the RWS class factory (object 83071104).
RWS_REGISTERCLASS_FN(cTimeTrialGame, cTimeTrialGame::MakePrototype, 0x2E0);

// retail 82B209C0: static initialiser registering the class's spawn function with the GOM (object 83071105).
GOM_REGISTER_SPAWNABLE(cTimeTrialGame);

// retail 82B20908: cTimeTrialGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cTimeTrialGame_cGameManager(*cTimeTrialGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

cTimeTrialGame::~cTimeTrialGame() // retail 8238FCC8
{
}

// retail 8238FA00 (no .pdata)
const Fun_Runtime::cClass& cTimeTrialGame::RetClass() const
{
    return *g_pClass_cTimeTrialGame;
}

// retail 8238FA10 (no .pdata)
bool cTimeTrialGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cTimeTrialGame->IsA(testClass);
}

// retail 8238FB00 (no .pdata)
const char* cTimeTrialGame::RetName() const
{
    return "cTimeTrialGame";
}

// retail 8238FB10
cNonGameBase* cTimeTrialGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    return new (pMem) cTimeTrialGame(*reinterpret_cast<const RWS::CAttributePacket*>(pProto));
}

extern char* g_pUnknown82DE3F3C;                                        // retail 82DE3F3C (local player)
// retail 823900A8 (PROVISIONAL name): the clamped elapsed time. The 64-bit value at +0x2C8 is seeded with (game timer +0x20 minus the start stamp at +0x2C4) while it is 0,
// capped at 86,400,000 (0x5265C00) and written back; returns 0 while the start stamp is 0.
unsigned __int64 sub_823900A8(cTimeTrialGame* pGame)
{
    char* p = reinterpret_cast<char*>(pGame);
    unsigned __int64 nElapsed = *reinterpret_cast<unsigned __int64*>(p + 0x2C8);
    if (nElapsed == 0)
        nElapsed = (unsigned)(*reinterpret_cast<int*>(*reinterpret_cast<char**>(p + 0x274) + 0x20) - *reinterpret_cast<int*>(p + 0x2C4));
    const unsigned __int64 nMax = 0x5265C00;
    if (nElapsed >= nMax)
        *reinterpret_cast<unsigned __int64*>(p + 0x2C8) = nMax;
    if (*reinterpret_cast<int*>(p + 0x2C4) == 0)
        return 0;
    if (nElapsed > nMax)
        return nMax;
    return nElapsed;
}
extern void* HUD_SingletonInstance_823FAE40();                          // retail 823FAE40
extern void sub_823FAC28(void* pHud, double fA, double fB, int n4, int n5, long long n6); // retail 823FAC28 (callee reads only r3,r6; r4/r5 are stray passthrough in retail)

// retail 8238FC00
void cTimeTrialGame::Unknown8238FC00()
{
    if (static_cast<unsigned int>(m_nUnknown2C4) == 0)
        m_nUnknown2C4 = *reinterpret_cast<int*>(reinterpret_cast<char*>(m_pGameTimer) + 0x20);
}

// retail 8238FD70 (vtable +0x134): after the base, shows the elapsed time and the player's target time for the current track.
void cTimeTrialGame::Virtual_134()
{
    cGameManager::Virtual_134();
    if (g_pUnknown82DE3F3C != 0)
    {
        unsigned int nTarget = *(unsigned int*)(*(int*)(g_pUnknown82DE3F3C + 0x1318) + *(int*)(m_nUnknown2C0 + 0x20) * 4);
        float fElapsed = (float)(double)sub_823900A8(this);
        sub_823FAC28(HUD_SingletonInstance_823FAE40(), fElapsed, (float)nTarget, 0, 0, 0);
    }
}

extern void sub_8238FCC8(void* pThis, unsigned nFlags); // retail 8238FCC8 (cTimeTrialGame scalar deleting destructor)

// retail 82390AE8 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cTimeTrialGame_Slot0_82390AE8(char* pThis, unsigned nFlags)
{
    sub_8238FCC8(pThis - 0x20, nFlags);
}

// retail 82390AF0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cTimeTrialGame_Slot0_82390AF0(char* pThis, unsigned nFlags)
{
    sub_8238FCC8(pThis - 0x40, nFlags);
}

// retail 82390B60 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void cTimeTrialGame_Slot0_82390B60(char* pThis, unsigned nFlags)
{
    sub_8238FCC8(pThis - 0x100, nFlags);
}

// retail 82390C00 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cTimeTrialGame::IsA
bool cTimeTrialGame_IsA_82390C00(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cTimeTrialGame*>(pThis - 0xCC)->cTimeTrialGame::IsA(testClass);
}

// retail 82390C20 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cTimeTrialGame::RetClass
const Fun_Runtime::cClass& cTimeTrialGame_RetClass_82390C20(char* pThis)
{
    return reinterpret_cast<const cTimeTrialGame*>(pThis - 0xCC)->cTimeTrialGame::RetClass();
}

// retail 82390C48 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cTimeTrialGame_Slot0_82390C48(char* pThis, unsigned nFlags)
{
    sub_8238FCC8(pThis - 0x18, nFlags);
}

// retail 82390090: cTimeTrialGame vtable 8209FC20 slot 92 (PROVISIONAL name)
int cTimeTrialGame_Slot92_82390090()
{
    const unsigned char* pGame = reinterpret_cast<const unsigned char*>(g_pUnknown82DE27E4);
    const unsigned char* pObject = *reinterpret_cast<unsigned char* const*>(pGame + 0x4DC);
    return *reinterpret_cast<const int*>(pObject + 0x190);
}

extern char* XUIFE_SingletonInstance_8232EAB8();
extern char* XUIFE_SingletonInstance_8268DA10();
extern char* XUIFE_SingletonInstance_823508F8();
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c);
extern void* g_pUnknown82DE267C; // retail 82DE267C (object manager instance)
extern char* sub_8213BD68(void* pMgr, int nType); // returns object with vector begin at +4, end at +8
extern int g_n830A33AC;                // retail 830A33AC
extern unsigned char* g_pUnknown82D85298; // retail 82D85298
extern char* g_82DE27E4;               // retail 82DE27E4

static bool TimeTrialUpdateBest(unsigned int* pBest, int nIndex, unsigned long long nTime)
{
    unsigned int nBest = pBest[nIndex];
    bool bNew = nBest == 0 || nTime < nBest;
    if (bNew)
        pBest[nIndex] = (unsigned int)nTime;
    return bNew;
}

// retail 8238FE78 (vtable +0x124): finishes the time trial: records the best times and opens the results screen.
void cTimeTrialGame::Virtual_124()
{
    char* pThis = reinterpret_cast<char*>(this);
    unsigned long long& nElapsed = *reinterpret_cast<unsigned long long*>(pThis + 0x2C8);
    if (nElapsed == 0)
        nElapsed = (unsigned int)(*(unsigned int*)(*(char**)(pThis + 0x274) + 0x20) - *(unsigned int*)(pThis + 0x2C4));
    unsigned long long nTime = nElapsed;
    if (nTime > 86400000)
        nTime = 86400000;
    nElapsed = nTime;
    char* pGlobal = g_82DE27E4;
    char* pFirst = *(char**)(pGlobal + 0x418) ? *(char**)(*(char**)(pGlobal + 0x418) + 0x1DC) : 0;
    bool bNewBest = TimeTrialUpdateBest(*reinterpret_cast<unsigned int**>(pFirst + 0x1318),
                                        *(int*)(*(char**)(pThis + 0x2C0) + 0x20), nTime);
    char* pSecondOwner = *(char**)(pGlobal + 0x41C);
    if (pSecondOwner != 0)
    {
        char* pSecond = *(char**)(pSecondOwner + 0x1DC);
        if (pSecond != 0)
            TimeTrialUpdateBest(*reinterpret_cast<unsigned int**>(pSecond + 0x1318),
                                *(int*)(*(char**)(pThis + 0x2C0) + 0x20), nElapsed);
    }
    unsigned long long nResult = nElapsed;
    int nTrial = *(int*)(pThis + 0x2C0);
    if (XUIFE_SingletonInstance_8232EAB8()[4] != 0)
    {
        *(int*)(XUIFE_SingletonInstance_8268DA10() + 4) = nTrial;
        *(unsigned long long*)(XUIFE_SingletonInstance_8268DA10() + 8) = nResult;
        *(XUIFE_SingletonInstance_8268DA10() + 0x10) = bNewBest;
        sub_82628918((int)XUIFE_SingletonInstance_823508F8(), 0x34, 0, 0, 0);
    }
    char* pList = sub_8213BD68(g_pUnknown82DE267C, g_n830A33AC);
    for (int* p = *reinterpret_cast<int**>(pList + 4); *reinterpret_cast<int**>(pList + 8) != p; ++p)
    {
        char* pObj = (char*)*p;
        if (pObj != 0 && *(int*)(pObj + 0x124) != 0 && *(int*)(pObj + 0x124) != 0x20)
        {
            char* pTarget = *(int*)(pObj + 0x124) ? (char*)(*(int*)(pObj + 0x124) - 0x20) : 0;
            *(unsigned char*)(pTarget + 0x234E) |= 0x20;
        }
    }
    if (g_pUnknown82D85298 != 0)
        g_pUnknown82D85298[0x48] = 0;
}
