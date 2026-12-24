// z:\rtw\depts\prog\libraries\shared\ai\action\ccharacteraction.cpp (source_paths.txt:319)
// 0x180-byte object: base 82A11E98 at +0, cNetRoleObject sub-object at +0x10, sub-object 8213E4F8 at +0x70,
// attribute pointers at +0x120..+0x128, a fixed pointer array at +0x130 (begin/end cursor), floats at +0x160..+0x16C.
// Layout is raw (base chain and members unmodelled).
#ifndef CCHARACTERACTION_H
#define CCHARACTERACTION_H

namespace AI
{

class cCharacterAction
{
public:
    cCharacterAction(); // retail 8215D008 (408 B)

    unsigned char m_Raw[0x180]; // raw storage; offsets documented above
};

cCharacterAction* CreateAiNode_8215CFC0(); // retail 8215CFC0: allocate 0x180 via pool and construct

} // namespace AI

#endif // CCHARACTERACTION_H
