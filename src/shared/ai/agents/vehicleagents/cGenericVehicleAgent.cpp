// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cGenericVehicleAgent.cpp (part: exposed enum only so far)
#include "script/cExposeObject.h"

// PROVISIONAL class name: the exposed enum "eVehicleInoperableContexts" (one cExposeObject subclass per enum).
class cExposedEnum_eVehicleInoperableContexts : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821A1870 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821AA1F0
};

const char* cExposedEnum_eVehicleInoperableContexts::RetName() const { return "eVehicleInoperableContexts"; }

void cExposedEnum_eVehicleInoperableContexts::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nTyreBurst", 10, 3.0f);
    ExposeSetTableNumber(this, L, "nTargetUnreachable", 18, 4.0f);
    ExposeSetTableNumber(this, L, "nStuckOffRoad", 13, 1.0f);
    ExposeSetTableNumber(this, L, "nStuckOnRoad", 12, 2.0f);
    ExposeSetTableNumber(this, L, "nStuckLost", 10, 6.0f);
    ExposeSetTableNumber(this, L, "nReachedTarget", 14, 5.0f);
    ExposeSetTableNumber(this, L, "nWillExplode", 12, 7.0f);
    ExposeSetTableNumber(this, L, "nFallenBelowRoute", 17, 8.0f);
    ExposeSetTableNumber(this, L, "nDriverDead", 11, 9.0f);
    ExposeSetTableNumber(this, L, "nCantMove", 9, 10.0f);
}

#include "fundamental/Vector.h"
using namespace Fun_Runtime;

extern void* Linear_8215FF50(void* pThis, int nOwner); // cAgent base constructor
extern void sub_82AB6918(char* pDst, const char* pSrc, int nLen); // bounded string copy
extern char Vtbl_8207EBA0[];
extern char g_Unknown8207B734[];

// retail 821AA328 - PROVISIONAL name: cGenericVehicleAgent constructor (name string "cGenericVehicleAgent" copied into +8).
char* AI_cGenericVehicleAgent_Construct_821AA328(char* pThis, int nOwner)
{
    Linear_8215FF50(pThis, nOwner);
    *(int*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x70) = 0;
    *(void**)pThis = Vtbl_8207EBA0;
    *(int*)(pThis + 0x80) = 0;
    *(void**)(pThis + 0x74) = g_Unknown8207B734;
    *(int*)(pThis + 0x84) = 0;
    *(int*)(pThis + 0x88) = 0;
    *(int*)(pThis + 0x8C) = 0;
    *(int*)(pThis + 0x94) = 0;
    *(int*)(pThis + 0x98) = 0;
    pThis[0x9C] = 0;
    pThis[0x9D] = 0;
    *(float*)(pThis + 0xA0) = g_vZero8306F480.m_Vector.x;
    *(float*)(pThis + 0xA4) = g_vZero8306F480.m_Vector.y;
    *(float*)(pThis + 0xA8) = g_vZero8306F480.m_Vector.z;
    *(float*)(pThis + 0xAC) = 1.0f;
    *(int*)(pThis + 0xB0) = 0;
    sub_82AB6918(pThis + 8, "cGenericVehicleAgent", 0x1D);
    pThis[0x25] = 0;
    return pThis;
}
