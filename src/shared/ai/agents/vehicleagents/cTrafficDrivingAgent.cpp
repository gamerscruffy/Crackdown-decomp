// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cTrafficDrivingAgent.cpp (part: exposed state enum only so far)
#include "script/cExposeObject.h"

// PROVISIONAL class name: the exposed enum "eTrafficInternalStates" (one cExposeObject subclass per enum).
class cExposedEnum_eTrafficInternalStates : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821A1968 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821ABE58
};

const char* cExposedEnum_eTrafficInternalStates::RetName() const { return "eTrafficInternalStates"; }

void cExposedEnum_eTrafficInternalStates::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nParkOnCurb", 11, 10.0f);
    ExposeSetTableNumber(this, L, "nFlee", 5, 8.0f);
    ExposeSetTableNumber(this, L, "nFleeAway", 9, 8.0f);
    ExposeSetTableNumber(this, L, "nRest", 5, 11.0f);
    ExposeSetTableNumber(this, L, "nOvertake", 9, 13.0f);
    ExposeSetTableNumber(this, L, "nAuto", 5, 22.0f);
}

extern char* AI_cGenericVehicleAgent_Construct_821AA328(char* pThis, int nOwner);
extern void sub_82AB6918(char* pDst, const char* pSrc, int nLen); // bounded string copy
extern char Vtbl_8207EB48[];
extern char g_Unknown8207B734[];
extern float g_f82BAB4F8;
extern float g_f82BAB4FC;

// retail 821ABF30 - PROVISIONAL name: cTrafficDrivingAgent constructor.
char* AI_cTrafficDrivingAgent_Construct_821ABF30(char* pThis, int nOwner)
{
    AI_cGenericVehicleAgent_Construct_821AA328(pThis, nOwner);
    *(void**)pThis = Vtbl_8207EB48;
    *(float*)(pThis + 0xD0) = -g_f82BAB4FC;
    *(float*)(pThis + 0xD4) = g_f82BAB4F8;
    *(float*)(pThis + 0xD8) = -g_f82BAB4FC;
    *(float*)(pThis + 0xDC) = g_f82BAB4F8;
    *(float*)(pThis + 0xE0) = -g_f82BAB4FC;
    *(float*)(pThis + 0xE4) = g_f82BAB4F8;
    *(int*)(pThis + 0xF8) = 0;
    *(int*)(pThis + 0xFC) = 0;
    *(float*)(pThis + 0x100) = g_f82BAB4F8;
    *(int*)(pThis + 0x104) = 0;
    *(int*)(pThis + 0x114) = 0;
    *(void**)(pThis + 0x108) = g_Unknown8207B734;
    sub_82AB6918(pThis + 8, "cTrafficDrivingAgent", 0x1D);
    pThis[0x25] = 0;
    *(int*)(pThis + 0xF4) = 0;
    *(int*)(pThis + 0xEC) = 0;
    *(int*)(pThis + 0xF0) = 0;
    *(int*)(pThis + 0xE8) = 0;
    *(int*)(pThis + 0xC4) = 0x16;
    *(int*)(pThis + 0xC8) = 0x16;
    *(int*)(pThis + 0xCC) = 0x16;
    pThis[0xC0] = 0;
    return pThis;
}

// retail 821A1958 (no .pdata): RetName virtual of cTrafficDrivingAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cTrafficDrivingAgent_RetName_821A1958(void* pThis)
{
    return "TrafficDrivingAgent";
}

extern unsigned char* g_pUnknown82DE2368; // retail 82DE2368
extern void* sub_821BA3D0(void* pArg, void* pTarget);    // retail 821BA3D0
extern void* sub_821B0378(void* pThis, void* pEntry);    // retail 821B0378

// retail 821AC4E8 (no .pdata) - PROVISIONAL name: forwards (+0x84) and the object at (+0x80), adjusted by -0x20 (or null), to 821BA3D0.
void* cTrafficDrivingAgent_Forward_821AC4E8(char* pThis)
{
    char* p = *(char**)(pThis + 0x80);
    return sub_821BA3D0(*(void**)(pThis + 0x84), p ? p - 0x20 : 0);
}

// retail 821B0C10 (no .pdata) - PROVISIONAL name: looks up entry nIndex (8-byte entries, first word -1 = unused) in a table reached through
// the global 82DE2368 (+0x158 -> +0x50 -> +0x0) and forwards the entry (or null) to 821B0378.
void* cTrafficDrivingAgent_LookupAndForward_821B0C10(void* pThis, unsigned int nIndex)
{
    char* pTable = **(char***)(*(char**)(g_pUnknown82DE2368 + 0x158) + 0x50);
    char* pEntry = 0;
    if (nIndex < *(unsigned int*)(pTable + 0x28))
    {
        pEntry = *(char**)(pTable + 0x34) + nIndex * 8;
        if (*(int*)pEntry == -1)
            pEntry = 0;
    }
    return sub_821B0378(pThis, pEntry);
}
