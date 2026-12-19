// Z:\RTW\Depts\Prog\Libraries\Shared\NetworkCarWars/cCWLive.h (part; only what retail 823C36E0 shows)
#ifndef CCWLIVE_H
#define CCWLIVE_H

// PROVISIONAL name (from the source paths of 823C36E0). A 4-byte polymorphic singleton (vtable 820AD3EC,
// first slot 8245E708); the 0x200-byte wide buffer is the same global cCWSystemLink uses.
class cCWLive
{
public:
    virtual void Virtual_00(); // retail 8245E708 PROVISIONAL (not decompiled)
    static void Create();      // retail 823C36E0 PROVISIONAL name
    static cCWLive* ms_pInstance; // retail 82DE3E94
};

#endif // CCWLIVE_H
