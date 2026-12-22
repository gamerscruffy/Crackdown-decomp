// Spawns an object of a class at a transform; owner module unknown (file named after its header).
#include "gameobjectmanager/SpawnClassAtMatrix.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cSpawner.h"
#include "fundamental/cClass.h"

// retail 8213B9D8 PROVISIONAL name. An empty name spawns nothing. The prototype is looked up by name under the class's
// spawnable base class (the null class when it has none); the spawner's owner (+0x0C) is the 'a' argument.
cNonGameBase* SpawnClassAtMatrix(Fun_Runtime::cClass* pClass, const char* pName, const Fun_Runtime::Mtx& m, int a,
    bool b, int c, int d, int e, float f)
{
    if (pName == 0 || *pName == '\0')
    {
        return 0;
    }
    GOM::cGameObjectManager* pGOM = GOM::g_pGameObjectManager;
    const Fun_Runtime::cClass* pBase = pGOM->SpawnableBaseClassOf(*pClass);
    if (pBase == 0)
    {
        pBase = &Fun_Runtime::cClass::ms_NullClass;
    }
    GOM::cSpawner spawner;
    spawner.m_pPrototype = pGOM->FindPrototype(pName, *pBase);
    spawner.m_pObject = 0;
    spawner.m_pLocation = &m;
    spawner.m_pOwner = (cNonGameBase*)a;
    spawner.m_nUnknown10 = e;
    spawner.m_nUniqueID = c;
    spawner.m_fUnknown18 = f;
    spawner.m_bUnknown1C = false;
    spawner.m_bUnknown1D = b;
    return pGOM->Spawn(spawner);
}
