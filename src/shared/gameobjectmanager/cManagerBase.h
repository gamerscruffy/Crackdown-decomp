// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cManagerBase.h (path from the string in retail 8239ABA8's allocation,
// which names cManagerBase.cpp line 0x160; the class descriptor of RetClass 8239A198 is "cManagerBase", size 0x44).
// This is Burn's GOM::cGOMFactory (size 0x78 there): one manager per spawnable class that owns the memory block pool, the
// live object list and the prototype list of that class. cGameObjectManager keeps them in its m_Factories vector. The
// evidence for the identity: the 0x44-byte size matches this layout (memory block list vector at +0x34), and the 0x34-byte
// vtable 820A18B8 of the functions below starts right behind cManagerBase::RetClass in the address space.
// PROVISIONAL layout and virtual names where marked.
#ifndef CMANAGERBASE_H
#define CMANAGERBASE_H

#include <vector>
#include "fundamental/cClass.h"
#include "fundamental/cVector.h"
#include "fundamental/Vector.h"
#include "fundamental/result.h"

class cNonGameBase;

// Shared by cGameObjectManager.cpp and cManagerBase.cpp: while a manager ticks an object, that object is recorded here and
// a request to destroy it is only flagged (cGameObjectManager::DestroyGameObject); the manager deletes it after the call.
extern cNonGameBase* g_pProtectedObject82DE2688; // retail 82DE2688 PROVISIONAL name
extern bool g_bDeleteDeferred82DE2685;           // retail 82DE2685 PROVISIONAL name
extern bool g_bUnknown82DE2684;                  // retail 82DE2684, set from the spawner's +0x1C flag before each spawn

// PROVISIONAL: the object behind the pointer at 82DE3EEC, as far as cManagerBase::Virtual_34 reads it (an axis-aligned
// box, likely the playable world's bounds: spawns more than 30 units outside it are refused).
struct sWorldBoundsPlaceholder
{
    unsigned char m_Unknown00[0x390];
    Fun_Runtime::Vec3 m_vMin; // +0x390
    Fun_Runtime::Vec3 m_vMax; // +0x3A0
};
extern sWorldBoundsPlaceholder* g_pWorldBounds82DE3EEC; // retail 82DE3EEC PROVISIONAL name

namespace GOM
{

class cObjectPrototype;
class cSpawner;
struct tDeleteArgs;

// Burn: GOM::cMemoryBlock (size 8).
struct cMemoryBlock
{
    cMemoryBlock() : bFree(true), pMemory(0) {}
    ~cMemoryBlock() {} // retail's block arrays carry the element count

    bool bFree;                       // +0x00 cleared when an object is built in the block, set when its deletion is requested
    unsigned char m_Unknown01[3];
    void* pMemory;                    // +0x04
};

// Burn: GOM::cMemoryBlockList (0x10 bytes there; CD1's is 0xC: retail 8239ABA8 allocates 0xC): a pool of blocks of one size.
// Only the destructor's visible part and the fields the code reads are known.
struct cMemoryBlockList
{
    __declspec(noinline) cMemoryBlockList(unsigned int nBlocks); // retail 82297498
    void Init(unsigned int nBlockSize, eMemType nMemType);  // retail 82297560 (Burn's name and signature)
    ~cMemoryBlockList() // retail inlines it into cManagerBase::ClearMemoryBlocks: frees the block array, leaves m_pData alone
    {
        delete[] m_pListHead;
        m_pListHead = 0;
    }

    cMemoryBlock* m_pListHead;  // +0x00 array of m_nSize blocks (array new)
    unsigned int m_nSize;       // +0x04 number of blocks (GetMemoryBlock loops over it)
    unsigned char* m_pData;     // +0x08 PROVISIONAL position
};

inline cMemoryBlockList::cMemoryBlockList(unsigned int nBlocks) : m_nSize(nBlocks)
{
    m_pListHead = new((eMemType)3, __FILE__, 124) cMemoryBlock[nBlocks];
}

} // namespace GOM

// retail 82391C30 PROVISIONAL name (owner unknown; two callers outside the game object manager, and cManagerBase's
// RegisterGameObject tail-calls it): inserts into the pointer-sorted object list at its lower bound.
void InsertSortedObject(Fun_Runtime::cVector<cNonGameBase*, Fun_Runtime::cAllocator<cNonGameBase*, eMem_Game> >& list, cNonGameBase* pObject);

class cManagerBase
{
public:
    typedef Fun_Runtime::cVector<cNonGameBase*, Fun_Runtime::cAllocator<cNonGameBase*, eMem_Game> > tObjectList;
    typedef Fun_Runtime::cVector<GOM::cObjectPrototype*, Fun_Runtime::cAllocator<GOM::cObjectPrototype*, eMem_Game> > tPrototypeList;
    typedef Fun_Runtime::cVector<GOM::cMemoryBlockList*, Fun_Runtime::cAllocator<GOM::cMemoryBlockList*, eMem_Game> > tMemoryBlockListVec;

    // retail 8239A198. Builds the class descriptor on first use: class ID 1949478750, size 0x44. (PROVISIONAL accessor name.)
    static Fun_Runtime::cClass* StaticCreateClass();

    virtual Fun_Runtime::cClass* Virtual_00();                             // +0x00 PROVISIONAL (retail 8215CEC0, Burn's virtual RetClass)
    virtual bool Virtual_04(const Fun_Runtime::cClass& testClass);  // +0x04 PROVISIONAL (retail 8215CED0, Burn's IsA)
    virtual ~cManagerBase();                                  // +0x08 retail 8239A2C0 (deleting), body 8239A328
    virtual void Virtual_0C();                                // +0x0C PROVISIONAL (82299000, Burn's Init)
    virtual void Reset();                                     // +0x10 PROVISIONAL name: ResetGameObjectManager calls it after despawning everything (82299000, Burn's Term)
    virtual void InitMemoryBlocks();                          // +0x14 Burn's name; retail 8239ABA8
    virtual void PreTickUpdate(float fTime);                  // +0x18 Burn's order: cGameObjectManager::HandleEvents calls it for iMsgRunningPreTick; retail 8239A3E0
    virtual void TickUpdate(float fTime);                     // +0x1C iMsgRunningTick; retail 8239A4F8
    virtual void PostTickUpdate(float fTime);                 // +0x20 iMsgRunningPostTick; retail 824EEC88
    virtual void PreRenderTickUpdate(float fTime);            // +0x24 PROVISIONAL name (Burn has DebugPauseTickUpdate here): iMsgPreRenderTick; retail 8239A648
    virtual cNonGameBase* Spawn(GOM::cSpawner& spawner);      // +0x28 cGameObjectManager::Spawn forwards here; retail 8239A748
    virtual void Virtual_2C(GOM::cSpawner& spawner);          // +0x2C PROVISIONAL (retail 8239A830); the activity manager spawns through it
    virtual void DeleteGameObject(cNonGameBase* pObject);     // +0x30 cGameObjectManager's delete path forwards here; retail 8239A868 (no .pdata)
    virtual Fun_Runtime::RetVal Virtual_34(GOM::cSpawner* pSpawner); // +0x34 PROVISIONAL name (retail 8239A930): whether the spawn may go ahead
    virtual Fun_Runtime::RetVal Virtual_38(GOM::cSpawner* pSpawner, cNonGameBase* pObject); // +0x38 PROVISIONAL name (retail 8239AA98): stores the object in the spawner and finishes the spawn (owner, net info)
    virtual void RegisterGameObject(cNonGameBase* pObject);   // +0x3C Burn's name; retail 8239A878
    virtual void UnRegisterGameObject(cNonGameBase* pObject); // +0x40 Burn's name; retail 8239A880
    virtual GOM::cMemoryBlock* GetMemoryBlock(const Fun_Runtime::cClass* pClass); // +0x44 Burn's name; retail 8239AB50
    virtual void Virtual_48();                                // +0x48 PROVISIONAL (retail 8239BE50)

    void ClearMemoryBlocks(); // retail 8239AC30 (Burn's name): deletes every memory block list, then empties the vector

    unsigned int m_nCapacity;                       // +0x04 (cGameObjectManager::RetCapacity reads it)
    const Fun_Runtime::cClass* m_pSpawnableClass;   // +0x08 PROVISIONAL name: what IsSpawnableBaseClass / RegisterGameObject match
    tObjectList m_Objects;                          // +0x0C (begin +0x10, end +0x14)
    const Fun_Runtime::cClass* m_pClass;            // +0x1C PROVISIONAL name: what RetFactoryIndex matches
    unsigned char m_Unknown20[4];                   // +0x20
    tPrototypeList m_Prototypes;                    // +0x24 (begin +0x28, end +0x2C)
    tMemoryBlockListVec m_MemoryBlockLists;         // +0x34 (begin +0x38, end +0x3C)
};

#endif // CMANAGERBASE_H
