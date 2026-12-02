// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\GOMFactory.h (Burn: GOM::cGOMFactory, path PROVISIONAL)
// One factory per spawnable class: owns the slot pool, the live object list and the prototype list of that class.
// PROVISIONAL layout and virtual names, from the cGameObjectManager code that drives it (retail 82391xxx..82393xxx):
// the vtable slots called there are +0x10, +0x28, +0x30, +0x3C and +0x40.
#ifndef CGOMFACTORY_H
#define CGOMFACTORY_H

#include <vector>
#include "fundamental/cClass.h"
#include "fundamental/cVector.h"

class cNonGameBase;

namespace GOM
{

class cObjectPrototype;
class cSpawner;
struct tDeleteArgs;

class cGOMFactory
{
public:
    typedef Fun_Runtime::cVector<cNonGameBase*, Fun_Runtime::cAllocator<cNonGameBase*, eMem_Game> > tObjectList;
    typedef Fun_Runtime::cVector<cObjectPrototype*, Fun_Runtime::cAllocator<cObjectPrototype*, eMem_Game> > tPrototypeList;

    virtual ~cGOMFactory();                                   // +0x00 PROVISIONAL
    virtual void Virtual_04();                                // +0x04 PROVISIONAL
    virtual void Virtual_08();                                // +0x08 PROVISIONAL
    virtual void Virtual_0C();                                // +0x0C PROVISIONAL
    virtual void Reset();                                     // +0x10 PROVISIONAL name: ResetGameObjectManager calls it after despawning everything
    virtual void Virtual_14();                                // +0x14 PROVISIONAL
    virtual void Virtual_18();                                // +0x18 PROVISIONAL
    virtual void Virtual_1C();                                // +0x1C PROVISIONAL
    virtual void Virtual_20();                                // +0x20 PROVISIONAL
    virtual void Virtual_24();                                // +0x24 PROVISIONAL
    virtual cNonGameBase* Spawn(cSpawner& spawner);           // +0x28 PROVISIONAL name: cGameObjectManager::Spawn forwards here
    virtual void Virtual_2C();                                // +0x2C PROVISIONAL
    virtual void DeleteGameObject(cNonGameBase* pObject);     // +0x30 PROVISIONAL name: cGameObjectManager's delete path forwards here
    virtual void Virtual_34();                                // +0x34 PROVISIONAL
    virtual void Virtual_38();                                // +0x38 PROVISIONAL
    virtual void RegisterGameObject(cNonGameBase* pObject);   // +0x3C PROVISIONAL name
    virtual void UnRegisterGameObject(cNonGameBase* pObject); // +0x40 PROVISIONAL name

    void FreeLists(); // retail 8239AC30 PROVISIONAL name: deletes the elements of the vector at +0x38, then the vector at +0x34

    unsigned int m_nCapacity;                       // +0x04 (cGameObjectManager::RetCapacity reads it)
    const Fun_Runtime::cClass* m_pSpawnableClass;   // +0x08 PROVISIONAL name: what IsSpawnableBaseClass / RegisterGameObject match
    tObjectList m_Objects;                          // +0x0C (begin +0x10, end +0x14)
    const Fun_Runtime::cClass* m_pClass;            // +0x1C PROVISIONAL name: what RetFactoryIndex matches
    unsigned char m_Unknown20[4];                   // +0x20
    tPrototypeList m_Prototypes;                    // +0x24 (begin +0x28, end +0x2C)
};

} // namespace GOM

#endif // CGOMFACTORY_H
