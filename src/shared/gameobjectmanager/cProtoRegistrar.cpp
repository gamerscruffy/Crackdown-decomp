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

// retail 82393670. noinline: without it LTCG inlines this into the registrar initialisers, which call it in retail.
__declspec(noinline) cProtoRegistrar::cProtoRegistrar(const Fun_Runtime::cClass& cls, SpawnFromPrototypeFn pSpawn)
{
    RetSpawnFunctionTable().InsertInline(&cls, pSpawn);
}

} // namespace GOM
