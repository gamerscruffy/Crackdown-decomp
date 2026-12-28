// z:\rtw\depts\prog\libraries\shared\networkcarwars\cCWNetManager.cpp (part; path from retail string at 820AD2B8; raw-offset pass, classes not modelled)
#include "fundamental/Memory.h"
#include "fundamental/result.h"

#define CWNETMANAGER_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcarwars\\cCWNetManager.cpp"

extern char* sub_82460250();                       // retail 82460250 (XUIFE singleton instance; +0xC = the local-player/session object)
extern int* cQList_Ctor_8246D828(int* pThis);      // retail 8246D828
extern void* sub_82470DF0(void* pThis);            // retail 82470DF0 (0x360-byte network object constructor, variant A)
extern void* sub_82471080(void* pThis);            // retail 82471080 (0x360-byte network object constructor, variant B)
extern char Vtbl_820ADEB4[];                       // retail 820ADEB4
extern char Vtbl_820AD400[];                       // retail 820AD400
// retail 82460C88 is declared in cNetworkCommsIF.cpp with a shorter (PROVISIONAL) prototype; call it with the real register set here.
extern void cNetworkCommsIF_StartComms_82460C88(Fun_Runtime::RetVal* pResult, int nState, bool bComms, void* pUnknown);

extern char* g_pCWNetManager_82D98EE0;             // retail 82D98EE0
extern char* g_pCWNetManagerAlias_82D98EFC;        // retail 82D98EFC
extern char* g_pCWNetSession_82DE3EA0;             // retail 82DE3EA0 (session state; +0x14 = connection type, +0x340/+0x344 = copied settings)
extern int g_nCWNetMode_82DE3F90;                  // retail 82DE3F90

// Result of the host-info query: returned by hidden pointer; the flag at +0xF8 is 1 for a host.
struct sCWHostInfo
{
    sCWHostInfo(const sCWHostInfo&);
    char m_Data[0xF8];
    int m_nHostFlag;
};

// PROVISIONAL name: the object at singleton+0xC
class cCWLocalSession
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual sCWHostInfo GetHostInfo() = 0; // +0x08
};

// PROVISIONAL name: vtable shape shared by the manager (+0x0C = Init) and the 0x360-byte network objects (+0x24 = Connect)
class cCWNetObject
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual Fun_Runtime::RetVal Init() = 0; // +0x0C
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual Fun_Runtime::RetVal Connect(void* pParams) = 0; // +0x24
};

typedef void (*tStartComms)(Fun_Runtime::RetVal* pResult, void* pSession, int nState, bool bComms, int nOne, int nHost, int nOne2);

// ORIGINAL BUG: the 0x360-byte object is used without a null check when its allocation fails.
// retail 8245EF60 - PROVISIONAL name: creates the net manager, builds the transport object chosen by pSettings+0x15C
// (0..3) and starts comms. pSettings: +0x13C connect params, +0x15C type, +0x161 comms flag, +0x164/+0x168 copied to the session.
Fun_Runtime::RetVal sub_8245EF60(char* pSettings)
{
    int nHost = 0;
    if (*(char**)(sub_82460250() + 0xC) != 0)
    {
        cCWLocalSession* pLocal = *(cCWLocalSession**)(sub_82460250() + 0xC);
        if (pLocal->GetHostInfo().m_nHostFlag == 1)
            nHost = 1;
    }
    int* pManager = (int*)new((eMemType)0x3D, CWNETMANAGER_FILE, 0x5E) char[0x418];
    if (pManager == 0)
    {
        g_pCWNetManager_82D98EE0 = 0;
    }
    else
    {
        *(char**)pManager = Vtbl_820ADEB4;
        cQList_Ctor_8246D828(pManager + 1);
        *(char**)pManager = Vtbl_820AD400;
        g_pCWNetManagerAlias_82D98EFC = (char*)pManager;
        g_pCWNetManager_82D98EE0 = (char*)pManager;
    }
    Fun_Runtime::RetVal result = ((cCWNetObject*)g_pCWNetManager_82D98EE0)->Init();
    if (result.IsOK())
    {
        char* pSession;
        void* pObject;
        switch (*(int*)(pSettings + 0x15C))
        {
        case 0:
            pObject = new((eMemType)0x3D, CWNETMANAGER_FILE, 0x84) char[0x360];
            if (pObject != 0)
                pObject = sub_82470DF0(pObject);
            result = ((cCWNetObject*)pObject)->Connect(pSettings + 0x13C);
            pSession = g_pCWNetSession_82DE3EA0;
            if (!result.IsOK())
                return result;
            *(int*)(g_pCWNetSession_82DE3EA0 + 0x14) = 0;
            break;
        case 1:
            pObject = new((eMemType)0x3D, CWNETMANAGER_FILE, 0x8F) char[0x360];
            if (pObject != 0)
                pObject = sub_82471080(pObject);
            result = ((cCWNetObject*)pObject)->Connect(pSettings + 0x13C);
            pSession = g_pCWNetSession_82DE3EA0;
            if (!result.IsOK())
                return result;
            *(int*)(g_pCWNetSession_82DE3EA0 + 0x14) = 1;
            break;
        case 2:
            pObject = new((eMemType)0x3D, CWNETMANAGER_FILE, 0x6E) char[0x360];
            if (pObject != 0)
                pObject = sub_82470DF0(pObject);
            result = ((cCWNetObject*)pObject)->Connect(pSettings + 0x13C);
            pSession = g_pCWNetSession_82DE3EA0;
            if (!result.IsOK())
                return result;
            *(int*)(g_pCWNetSession_82DE3EA0 + 0x14) = 2;
            break;
        case 3:
            pObject = new((eMemType)0x3D, CWNETMANAGER_FILE, 0x79) char[0x360];
            if (pObject != 0)
                pObject = sub_82471080(pObject);
            result = ((cCWNetObject*)pObject)->Connect(pSettings + 0x13C);
            pSession = g_pCWNetSession_82DE3EA0;
            if (!result.IsOK())
                return result;
            *(int*)(g_pCWNetSession_82DE3EA0 + 0x14) = 3;
            break;
        default:
            pSession = g_pCWNetSession_82DE3EA0;
            break;
        }
        if (g_nCWNetMode_82DE3F90 != 2 && g_nCWNetMode_82DE3F90 != 4)
        {
            ((tStartComms)cNetworkCommsIF_StartComms_82460C88)(&result, pSession, *(int*)(pSettings + 0x15C),
                                                               *(bool*)(pSettings + 0x161), 1, nHost, 1);
            if (!result.IsOK())
                return result;
            pSession = g_pCWNetSession_82DE3EA0;
        }
        *(int*)(pSession + 0x340) = *(int*)(pSettings + 0x164);
        *(int*)(pSession + 0x344) = *(int*)(pSettings + 0x168);
    }
    return result;
}

extern int g_n8308DEBC; // retail 8308DEBC

// retail 8245E958: vtable 820AD400 slot 3 - resets the 1000-byte table at +0x20 and the state words of the settings block, then returns the global word at 8308DEBC through pResult (PROVISIONAL name)
void cCWNetManager_Slot3_8245E958(int* pResult, char* pBlock)
{
    *(unsigned char*)(pBlock + 0x414) = 0;
    *(int*)(pBlock + 0x18) = 1;
    *(int*)(pBlock + 0x1C) = 1000;
    for (int i = 0; i < 1000; ++i)
        *(unsigned char*)(pBlock + 0x20 + i) = 0;
    *(int*)(pBlock + 0x408) = 1;
    *pResult = g_n8308DEBC;
}

// retail 82462F28: vtable 820AD400 slot 8 - stores the global word at 8308DEBC into the result slot (PROVISIONAL name)
void cCWNetManager_Slot8_82462F28(int* pResult)
{
    *pResult = g_n8308DEBC;
}

// retail 82463D08: vtable 820ADEB4 slot 3 - same reset as 8245E958 without clearing the byte at +0x414 (PROVISIONAL name)
void cCWNetManager_Slot3_82463D08(int* pResult, char* pBlock)
{
    *(int*)(pBlock + 0x18) = 1;
    *(int*)(pBlock + 0x1C) = 1000;
    for (int i = 0; i < 1000; ++i)
        *(unsigned char*)(pBlock + 0x20 + i) = 0;
    *(int*)(pBlock + 0x408) = 1;
    *pResult = g_n8308DEBC;
}

extern int g_nUnknown8308DE8C;              // retail 8308DE8C
struct cCWNetHandle_82460C48 { int m_nValue; };

// retail 82460C48 (PROVISIONAL name): vtable 820ADEB4 slot 12; flags and drops the object held at +0x78, returns the
// current value of 8308DE8C
cCWNetHandle_82460C48 cCWNetManager_Release_82460C48(char* pEntry)
{
    char* pObject = *(char**)(pEntry + 0x78);
    if (pObject != 0)
    {
        pObject[0x258] = 1;
        *(char**)(pEntry + 0x78) = 0;
    }
    cCWNetHandle_82460C48 h;
    h.m_nValue = g_nUnknown8308DE8C;
    return h;
}

extern void* g_p82DE3E9C;   // retail 82DE3E9C
extern void* g_p82DE3EA0;   // retail 82DE3EA0
extern void* g_p82DE3EA4;   // retail 82DE3EA4
extern void* g_p82D98EF4;   // retail 82D98EF4

// retail 824648C8: cCWNetManager vtable 820ADEB4 slot 54 (PROVISIONAL name): makes this the active instance.
void cCWNetManager_Slot54_824648C8(void* pThis)
{
    g_p82DE3E9C = pThis;
    g_p82DE3EA0 = pThis;
    g_p82D98EF4 = pThis;
}

// retail 82468B70: cCWNetManager vtable 820ADEB4 slot 88 (PROVISIONAL name): makes this the active instance.
void cCWNetManager_Slot88_82468B70(void* pThis)
{
    g_p82DE3EA4 = pThis;
    g_p82D98EF4 = pThis;
    g_p82DE3EA0 = pThis;
}
