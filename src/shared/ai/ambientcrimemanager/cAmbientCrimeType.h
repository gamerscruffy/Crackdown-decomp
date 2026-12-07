// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeType.h (part)
// cAmbientCrimeType (class ID 1026, size 0x38): a script-defined kind of ambient crime. cScriptHost at +0x00; the
// manager's update (821F89A0) asks its Lua table "CanSpawnInstance" then "CreateInstance", and the manager's
// instance removal (821F8570) calls "DestroyInstance". Members past cScriptHost are not known yet.
#ifndef AI_CAMBIENTCRIMETYPE_H
#define AI_CAMBIENTCRIMETYPE_H

#include "script/cScriptHost.h"

class cAmbientCrimeType : public cScriptHost
{
public:
    // retail 821F9258. Builds the class descriptor on first use: class ID 1026, size 0x38.
    static Fun_Runtime::cClass* StaticCreateClass();

    // The integer arguments reach Lua as numbers through an unsigned short (retail masks them to 16 bits); the
    // caller passes locals by reference. Parameter names are PROVISIONAL.
    bool CanSpawnInstance(const int& nArg1, const int& nArg2); // retail 821F93D8
    int CreateInstance(const int& nArg1);                       // retail 821F9570
    void DestroyInstance(const char* pInstanceName);            // retail 821F96E8

    unsigned char m_Unknown1C[0x38 - 0x1C];
};

#endif // AI_CAMBIENTCRIMETYPE_H
