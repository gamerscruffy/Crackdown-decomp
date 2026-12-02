// GOM::cSpawner (Burn: spawn request handed to cGameObjectManager::Spawn). PROVISIONAL: only the member the
// manager reads is known.
#ifndef CSPAWNER_H
#define CSPAWNER_H

namespace GOM
{

class cObjectPrototype;

class cSpawner
{
public:
    unsigned char m_Unknown00[4];
    cObjectPrototype* m_pPrototype; // +0x04 PROVISIONAL name: Spawn returns null without it and picks the factory from its class
};

} // namespace GOM

#endif // CSPAWNER_H
