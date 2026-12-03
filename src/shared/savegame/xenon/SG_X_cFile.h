// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cFile.h
// A save game file on a storage device (0x168 bytes, vtable 820C7D54, a second base with vtable 820C7D58 at
// +0x08; constructor 8254F5B0). Only the reference-counted base is modelled so far.
#ifndef SG_X_CFILE_H
#define SG_X_CFILE_H

#include "savegame/xenon/SG_X_cPtr.h"

namespace SaveGame
{

class cFile : public cPtrTarget
{
public:
    virtual ~cFile(); // retail 8254F500 (deleting)
};

} // namespace SaveGame

#endif // SG_X_CFILE_H
