// z:\rtw\depts\prog\libraries\shared\gameobjectmanager (header name PROVISIONAL)
// GOM::cProtoRegistrar (Burn's PDB: size 1, ctor (const Fun_Runtime::cClass&, cNonGameBase* (*)(GOM::cObjectPrototype*,
// void*))). Each spawnable class has one static instance, Burn names it <cls>SpawningRegistrar; its constructor
// stores {class ID, bucket, &class, spawn function} in the GOM's class -> spawn function hash table (Burn:
// Fun_Runtime::cHashTable<const cClass*, cNonGameBase* (*)(cObjectPrototype*, void*), 10, 2048, classptrhash>, got
// from retail 823935F8), or replaces the function of an existing entry.
// The spawn functions are Burn's static <cls>::SpawnFromPrototype(GOM::cObjectPrototype*, void*): placement-new of
// the class on the given memory (retail: if (pMem) return new(pMem) cls(pProto); return 0;). They have no .pdata,
// so they are only declared here.
#ifndef GOM_CPROTOREGISTRAR_H
#define GOM_CPROTOREGISTRAR_H

#include <functional>
#include "fundamental/cClass.h"
#include "fundamental/cHashTable.h"

class cNonGameBase;

namespace GOM
{

class cObjectPrototype;

typedef cNonGameBase* (*SpawnFromPrototypeFn)(cObjectPrototype* pProto, void* pMem); // PROVISIONAL typedef name

// Burn's name: hash of a class pointer in the spawn function table = the class ID.
struct classptrhash
{
    unsigned int operator()(const Fun_Runtime::cClass* pClass) const { return pClass->RetID(); }
};

typedef Fun_Runtime::cHashTable<const Fun_Runtime::cClass*, SpawnFromPrototypeFn, 10, 2048, classptrhash,
                                std::equal_to<const Fun_Runtime::cClass*> > cSpawnFunctionTable; // PROVISIONAL typedef name

// retail 823935F8 (PROVISIONAL name): the function-local static table, built (and an atexit destructor registered)
// on first use.
cSpawnFunctionTable& RetSpawnFunctionTable();

struct cProtoRegistrar
{
    cProtoRegistrar(const Fun_Runtime::cClass& cls, SpawnFromPrototypeFn pSpawn); // retail 82393670
    // Retail registers an atexit destructor (an empty function, e.g. 82B52FD0) for every instance, so CD1's
    // registrar has a user-defined empty destructor (Burn's has none).
    ~cProtoRegistrar() {}
};

} // namespace GOM

// PROVISIONAL macro name; the object and handler names follow Burn's PDB.
#define GOM_REGISTER_SPAWNABLE(cls) \
    GOM::cProtoRegistrar cls##SpawningRegistrar(*cls::StaticCreateClass(), cls::SpawnFromPrototype)

#endif // GOM_CPROTOREGISTRAR_H
