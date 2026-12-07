// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeType.h (part)
// cAmbientCrimeType (class ID 1026, size 0x38): a script-defined kind of ambient crime. cScriptHost at +0x00; the
// manager's update (821F89A0) asks its Lua table "CanSpawnInstance" then "CreateInstance", and the manager's
// instance removal (821F8570) calls "DestroyInstance". Vtables 8208276C / 82082784; its name at +0x1C.
#ifndef AI_CAMBIENTCRIMETYPE_H
#define AI_CAMBIENTCRIMETYPE_H

#include "script/cScriptHost.h"
#include "fundamental/cString.h"

extern Fun_Runtime::cClass* g_pClass_cAmbientCrimeType; // retail 82E03CC8

class cAmbientCrimeType : public cScriptHost
{
public:
    // Inlined into cAmbientCrimeManager::NewType 821F7EE8.
    __forceinline cAmbientCrimeType(const char* pName) { m_sName = pName; }
    virtual ~cAmbientCrimeType(); // retail 821F7680 (deleting 821F7768)

    // retail 821F7758 (no .pdata): returns 82BADCB0.
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual const Fun_Runtime::cClass& RetClass() const { return *g_pClass_cAmbientCrimeType; } // retail 821F76D8 (no .pdata)
    virtual bool IsA(const Fun_Runtime::cClass& TestClass) const // retail 821F76E8 (no .pdata)
    {
        return g_pClass_cAmbientCrimeType->IsA(TestClass);
    }

    // retail 821F9258. Builds the class descriptor on first use: class ID 1026, size 0x38.
    static Fun_Runtime::cClass* StaticCreateClass();

    // The integer arguments reach Lua as numbers through an unsigned short (retail masks them to 16 bits); the
    // caller passes locals by reference. Parameter names are PROVISIONAL.
    bool CanSpawnInstance(const int& nArg1, const int& nArg2); // retail 821F93D8
    int CreateInstance(const int& nArg1);                       // retail 821F9570
    void DestroyInstance(const char* pInstanceName);            // retail 821F96E8

    Fun_Runtime::cStringc m_sName; // +0x1C matched against cAmbientCrimeInstanceInfo::m_sTypeName (821F7FE0)

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADCB0 (declared only)
};

#endif // AI_CAMBIENTCRIMETYPE_H
