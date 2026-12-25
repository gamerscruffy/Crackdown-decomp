// z:/rtw/depts/prog/libraries/shared/script/exposure/cExposeObject.h (PROVISIONAL file/class names)
// A registrable expose object: the base ctor 82564DB0 appends `this` to the cExposeManager's third registry.
// Subclasses (one per exposed enum) override RetName (vtable slot 1) and Expose (slot 2).
#ifndef CEXPOSEOBJECT_H
#define CEXPOSEOBJECT_H

#include <stddef.h>

struct lua_State;

class cExposeObject
{
public:
    cExposeObject();                           // retail 82564DB0
    virtual ~cExposeObject();                  // vtable 820C9288 (first slot 821EBD70)
    virtual const char* RetName() const = 0;   // slot 1 PROVISIONAL name: the enum's script name
    void CreateReadOnly(lua_State* L);         // retail 82564E10 PROVISIONAL name: runs the global "CreateReadOnly" on this object's Expose table and stores the result under RetName
    virtual void Expose(lua_State* L) = 0;     // slot 2 PROVISIONAL name: pushes the enum's values (CreateReadOnly, 82564E10, calls it)
};

// retail 82564F98 PROVISIONAL name: sets field pKey of the table on top of the stack to fValue.
void ExposeSetTableNumber(const cExposeObject* pOwner, lua_State* L, const char* pKey, size_t nLen, float fValue);

#endif // CEXPOSEOBJECT_H
