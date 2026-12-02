// z:\rtw\depts\prog\libraries\shared\gameobjectmanager (file name PROVISIONAL; see cProtoRegistrar.h). Retail 823935F8
// and 82393670, between cGameObjectManager's console commands and cObjectPrototype.
#include "gameobjectmanager/cProtoRegistrar.h"

namespace GOM
{

// retail 823935F8
cSpawnFunctionTable& RetSpawnFunctionTable()
{
    static cSpawnFunctionTable s_Table;
    return s_Table;
}

// TODO retail 82393670 (cProtoRegistrar::cProtoRegistrar, 200 bytes) is Insert(&cls, pSpawn) on the table, but defining it
// here makes LTCG inline it into the 73 registrar initialisers and un-match them (-71 matched); retail keeps it out of
// line. Blocker: no non-fake way found yet to keep it out of line (a compiler quirk of Insert's size under /GL).

} // namespace GOM
