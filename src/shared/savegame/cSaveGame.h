// z:\rtw\depts\prog\libraries\shared\savegame\cSaveGame.h
// The save game's chunk handler registry (retail global 82DE3FB4; Burn/CD2's later version is cSaveGameManager).
// CD1 keeps its handlers in std::maps keyed by chunk ID: two for the whole game (read on the first and second
// load pass) and one per local player. PROVISIONAL names: cSaveGame, cPlayerLoadSaveObject, every method but
// Verify, the maps.
#ifndef SAVEGAME_CSAVEGAME_H
#define SAVEGAME_CSAVEGAME_H

#include <map>
#include "fundamental/Memory.h"

namespace SaveGame
{

class cLoadStream;
class cSaveStream;
class cFileInterface;

// Burn's interface: Load and Save, no destructor.
class cLoadSaveObject
{
public:
    virtual void Load(cLoadStream* pStream) = 0;
    virtual void Save(cSaveStream* pStream) = 0;
};

// A handler with one chunk per local player; the player index is passed through.
class cPlayerLoadSaveObject
{
public:
    virtual void Load(cLoadStream* pStream, int nPlayer) = 0;
    virtual void Save(cSaveStream* pStream, int nPlayer) = 0;
};

class cSaveGame
{
public:
    // Copies the current save's image into a new block (retail 8254D8F0).
    void CopyCurrentSaveData(void*& pData, unsigned int& nSize);
    // Hands each chunk of an image to its handler: the game's handlers (first or second pass) and player
    // nPlayer's (first pass only) (retail 8254D9F8).
    void Load(const void* pData, unsigned int nSize, bool bSecondPass, int nPlayer);
    // The same for an image holding only player nPlayer's chunks (retail 8254DBF8).
    void LoadPlayer(const void* pData, unsigned int nSize, bool bSecondPass, int nPlayer);
    // Reads one chunk of the current save into pObject (retail 8254DD50 / 8254DDC8).
    void LoadChunk(unsigned int nChunk, cLoadSaveObject* pObject);
    void LoadPlayerChunk(unsigned int nChunk, cPlayerLoadSaveObject* pObject);
    // Reads one chunk of pFile into pObject (retail 8254DE40 / 8254DFF0).
    void LoadChunk(cFileInterface* pFile, unsigned int nChunk, cLoadSaveObject* pObject);
    void LoadPlayerChunk(cFileInterface* pFile, unsigned int nChunk, cPlayerLoadSaveObject* pObject, int nPlayer);
    // Burn's name: true when every chunk of pFile is intact up to the end marker (retail 8254E728).
    bool Verify(cFileInterface* pFile);
    // retail 8254E8D8 / 8254E940; the object is not used.
    void Unregister(unsigned int nChunk, cLoadSaveObject* pObject);
    void Unregister(unsigned int nChunk, cPlayerLoadSaveObject* pObject, int nPlayer);

private:
    typedef std::map<unsigned int, cLoadSaveObject*, std::less<unsigned int>,
                     Fun_Runtime::cAllocator<std::pair<const unsigned int, cLoadSaveObject*>, eMem_System> > cHandlerMap;
    typedef std::map<unsigned int, cPlayerLoadSaveObject*, std::less<unsigned int>,
                     Fun_Runtime::cAllocator<std::pair<const unsigned int, cPlayerLoadSaveObject*>, eMem_System> >
        cPlayerHandlerMap;

    cHandlerMap m_Handlers;                 // +0x00
    cHandlerMap m_SecondPassHandlers;       // +0x0C
    cPlayerHandlerMap m_aPlayerHandlers[2]; // +0x18
};

} // namespace SaveGame

#endif // SAVEGAME_CSAVEGAME_H
