// z:\rtw\depts\prog\libraries\shared\script\cScriptFile.h
// A file opened from Lua (class ID 1010, size 0x28): a cScriptHost wrapping a Fun_Runtime::cFile at +0x1C.
// cScriptHost's other primary vtable slots (cScriptFile overrides slot 1 with 825609D0) are not modelled yet.
#ifndef CSCRIPTFILE_H
#define CSCRIPTFILE_H

#include "script/cScriptHost.h"
#include "fundamental/cFile.h"

extern Fun_Runtime::cClass* g_pClass_cScriptFile; // retail 830BEA34, defined in cScriptFile.cpp

class cScriptFile : public cScriptHost
{
public:
    virtual ~cScriptFile(); // retail 82562B98 (deleting; no separate complete destructor, cFile's inlined)

    // retail 82562AF0. Builds the class descriptor on first use: class ID 1010, size 0x28.
    static Fun_Runtime::cClass* StaticCreateClass();

    virtual const Fun_Runtime::cClass& RetClass() const { return *g_pClass_cScriptFile; } // retail 82560950 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; } // +0x04 retail 825609D0 (no .pdata)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C638A4 PROVISIONAL name. Declared only.
    virtual bool IsA(const Fun_Runtime::cClass& TestClass) const // retail 82560960 (no .pdata)
    {
        return g_pClass_cScriptFile->IsA(TestClass);
    }

    bool Open(const char* pFileName, bool bCreate); // retail 82562C28 PROVISIONAL name

    Fun_Runtime::cFile m_File; // +0x1C
};

#endif // CSCRIPTFILE_H
