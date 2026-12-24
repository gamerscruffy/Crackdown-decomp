// z:\rtw\depts\prog\libraries\shared\character\cCharacter.h (partial: only the virtuals cCharacterEntityIF calls)
#ifndef CCHARACTER_H
#define CCHARACTER_H

#include "fundamental/cUnmodelledVirtuals.h"

namespace CHARACTER
{
// The primary vtable of the character a cCharacterEntityIF drives. Only declared: the speed names are PROVISIONAL
// (from the movement types that read them), the state accessors carry the Crackdown 2 decomp's names.
class cCharacter : public cUnmodelledVirtuals<0x488 / 4>
{
public:
    const char* RetName() const; // retail 822988E0 (non-virtual here: the base chain is unmodelled)
    virtual float RetIdleSpeed();                           // +0x488
    virtual float RetWalkSpeed();                           // +0x48C
    virtual float RetMinJogSpeed();                         // +0x490
    virtual float RetMaxJogSpeed();                         // +0x494
    virtual float RetMinRunSpeed();                         // +0x498
    virtual float RetMaxRunSpeed();                         // +0x49C
    virtual void Unmodelled4A0();                           // +0x4A0
    virtual void Unmodelled4A4();                           // +0x4A4
    virtual void SetCharacterState(unsigned int nState);    // +0x4A8
    virtual unsigned int RetCharacterState();               // +0x4AC
};
} // namespace CHARACTER

#endif // CCHARACTER_H
