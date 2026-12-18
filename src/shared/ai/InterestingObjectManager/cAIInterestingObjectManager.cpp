// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cAIInterestingObjectManager.cpp (part: only the singleton pointer so far)
#include "cAIInterestingObjectManager.h"
#include "physics/vehiclepartnames.h"

cAIInterestingObjectManager* cAIInterestingObjectManager::ms_pInstance; // retail 82DE23BC

#include "script/cExposeObject.h"

// PROVISIONAL class name and owner file (address 821FC228 follows this file's 821FBxxx functions): the exposed enum
// "eNotifyPriority" (one cExposeObject subclass per enum).
class cExposedEnum_eNotifyPriority : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821FACF0 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821FC228
};

const char* cExposedEnum_eNotifyPriority::RetName() const { return "eNotifyPriority"; }

void cExposedEnum_eNotifyPriority::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "eNP_Lowest", 10, 0.0f);
    ExposeSetTableNumber(this, L, "eNP_Low", 7, 1.0f);
    ExposeSetTableNumber(this, L, "eNP_Normal", 10, 2.0f);
    ExposeSetTableNumber(this, L, "eNP_AboveNormal", 15, 3.0f);
    ExposeSetTableNumber(this, L, "eNP_High", 8, 4.0f);
    ExposeSetTableNumber(this, L, "eNP_Critical", 12, 5.0f);
}
