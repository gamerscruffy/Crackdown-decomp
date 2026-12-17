// GOM::cSpawner (Burn: spawn request handed to cGameObjectManager::Spawn; CD1's layout differs from Burn's 0x70 bytes).
// PROVISIONAL: members as far as the manager's spawn code (retail 823926E0) reads or writes them.
#ifndef CSPAWNER_H
#define CSPAWNER_H

namespace Fun_Runtime
{
class Mtx;
}

class cNonGameBase;

namespace GOM
{

class cObjectPrototype;

class cSpawner
{
public:
    cNonGameBase* m_pObject;        // +0x00 PROVISIONAL name: the object the spawn code built (output)
    cObjectPrototype* m_pPrototype; // +0x04 PROVISIONAL name: Spawn returns null without it and picks the factory from its class
    const Fun_Runtime::Mtx* m_pLocation; // +0x08 where to put the object (null: identity); the assert string in retail reads "!pSpawner->m_pLocation || ..."
    cNonGameBase* m_pOwner;         // +0x0C PROVISIONAL name: passed to SetOwner
    int m_nUnknown10;               // +0x10 copied to the object's +0xE0 (m_UnknownE0)
    unsigned int m_nUniqueID;       // +0x14 PROVISIONAL name: copied to the object's m_nUniqueID when non-zero
    float m_fUnknown18;             // +0x18 0.0f in every spawner retail builds (820722DC)
    bool m_bUnknown1C;              // +0x1C stored in the global at 82DE2684
    bool m_bUnknown1D;              // +0x1D set to true by the spawners retail builds

    float Unknown82134978();        // retail 82134978 (not decompiled)
};

} // namespace GOM

#endif // CSPAWNER_H
