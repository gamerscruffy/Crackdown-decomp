// z:\rtw\depts\prog\libraries\shared\savegame\cSaveGame.cpp
// Retail 8254D8F0..8254E940. Not yet written: every function that news a cLoadStream (8254D9F8, 8254DBF8,
// 8254DE40, 8254DFF0, 8254E728; cLoadStream's class virtuals are not modelled yet), their wrappers 8254DD50 and
// 8254DDC8, and the save 8254E1A0 (reads the Live player singleton).
#include "savegame/cSaveGame.h"
#include "savegame/xenon/SG_X_cFile.h"
#include "savegame/xenon/SG_X_cDevice.h"
#include "fundamental/Memory.h"
#include <string.h>

namespace SaveGame
{

void cSaveGame::CopyCurrentSaveData(void*& pData, unsigned int& nSize)
{
    unsigned int nDataSize;
    const void* pSource = cPtr<cFile>(cCurrentSave::RetInstance()->m_pFile)->GetData(nDataSize);
    void* pCopy = Fun_Runtime::AllocateNormal(nDataSize, 16, eMem_System);
    memcpy(pCopy, pSource, nDataSize);
    pData = pCopy;
    nSize = nDataSize;
}

void cSaveGame::Unregister(unsigned int nChunk, cLoadSaveObject* pObject)
{
    cHandlerMap::iterator it = m_Handlers.find(nChunk);
    if (it != m_Handlers.end())
        m_Handlers.erase(it);
}

void cSaveGame::Unregister(unsigned int nChunk, cPlayerLoadSaveObject* pObject, int nPlayer)
{
    cPlayerHandlerMap::iterator it = m_aPlayerHandlers[nPlayer].find(nChunk);
    if (it != m_aPlayerHandlers[nPlayer].end())
        m_aPlayerHandlers[nPlayer].erase(it);
}

} // namespace SaveGame
