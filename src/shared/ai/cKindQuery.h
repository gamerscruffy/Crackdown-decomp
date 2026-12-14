#ifndef CKINDQUERY_H
#define CKINDQUERY_H

#include "fundamental/cClass.h"

// PROVISIONAL interface: the query retail makes through the table at cGameBase +0x34 (slot +4).
class cKindQuery
{
public:
    virtual void Virtual_00();
    virtual bool IsA(const Fun_Runtime::cClass& TestClass);
};

#endif // CKINDQUERY_H
