// z:\rtw\depts\prog\libraries\shared\savegame\cSaveGame.cpp
// Retail 8254D8F0..8254E940. Not yet written: the save 8254E1A0 (reads the Live player singleton).
#include "savegame/cSaveGame.h"
#include "savegame/xenon/SG_X_cFile.h"
#include "savegame/xenon/SG_X_cDevice.h"
#include "savegame/cLoadStream.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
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

// retail 8254D9F8 (LTCG folded the only caller's nPlayer, 0, into it)
void cSaveGame::Load(const void* pData, unsigned int nSize, bool bSecondPass, int nPlayer)
{
    cLoadStream* pStream = new(eMem_System, __FILE__, 82) cLoadStream(pData, nSize);

    int nID = pStream->StartChunk(0);
    while (nID != 0 && nID != 1)
    {
        cHandlerMap::iterator itGame = m_Handlers.find(nID);
        cHandlerMap::iterator itSecondPass = m_SecondPassHandlers.find(nID);
        cPlayerHandlerMap::iterator itPlayer = m_aPlayerHandlers[nPlayer].find(nID);
        cLoadSaveObject* pObject = 0;
        if (itGame != m_Handlers.end() && !bSecondPass)
            pObject = itGame->second;
        else if (itSecondPass != m_SecondPassHandlers.end() && bSecondPass)
            pObject = itSecondPass->second;

        if (pObject)
        {
            pObject->Load(pStream);
            if (pStream->m_nCurrentSize != pStream->m_nNextChunk)
                cDeviceIO::SignalCorruptSave(); // the handler did not read its whole chunk
            pStream->m_nCurrentSize = pStream->m_nNextChunk;
        }
        else if (itPlayer != m_aPlayerHandlers[nPlayer].end() && !bSecondPass)
        {
            itPlayer->second->Load(pStream, nPlayer);
            pStream->EndChunk();
        }
        else
        {
            pStream->m_nCurrentSize = pStream->m_nNextChunk; // nobody reads this chunk on this pass
        }
        nID = pStream->StartChunk(0);
    }
    delete pStream;
}

// retail 8254DBF8 (LTCG folded the only caller's nPlayer, 1, into it)
void cSaveGame::LoadPlayer(const void* pData, unsigned int nSize, bool bSecondPass, int nPlayer)
{
    cLoadStream* pStream = new(eMem_System, __FILE__, 140) cLoadStream(pData, nSize);

    int nID = pStream->StartChunk(0);
    while (nID != 0 && nID != 1)
    {
        cPlayerHandlerMap::iterator it = m_aPlayerHandlers[nPlayer].find(nID);
        if (it != m_aPlayerHandlers[nPlayer].end() && !bSecondPass)
        {
            it->second->Load(pStream, nPlayer);
            if (pStream->m_nCurrentSize != pStream->m_nNextChunk)
                cDeviceIO::SignalCorruptSave(); // the handler did not read its whole chunk
        }
        pStream->m_nCurrentSize = pStream->m_nNextChunk;
        nID = pStream->StartChunk(0);
    }
    delete pStream;
}

// retail 8254DD50
void cSaveGame::LoadChunk(int nChunk, cLoadSaveObject* pObject)
{
    LoadChunk(cPtr<cFile>(cCurrentSave::RetInstance()->m_pFile).operator->(), nChunk, pObject);
}

// retail 8254DDC8
void cSaveGame::LoadPlayerChunk(int nChunk, cPlayerLoadSaveObject* pObject)
{
    LoadPlayerChunk(cPtr<cFile>(cCurrentSave::RetInstance()->m_pFile).operator->(), nChunk, pObject, 0);
}

// retail 8254DE40
void cSaveGame::LoadChunk(cFileInterface* pFile, int nChunk, cLoadSaveObject* pObject)
{
    cLoadStream* pStream;
    if (pFile->HasData())
    {
        unsigned int nSize;
        const void* pData = pFile->GetData(nSize);
        pStream = new(eMem_System, __FILE__, 198) cLoadStream(pData, nSize);
    }
    else
    {
        if (!pFile->IsOpen())
            return;
        Fun_Runtime::cString path(pFile->GetPath());
        pStream = new(eMem_System, __FILE__, 203) cLoadStream(path);
    }

    int nID = pStream->StartChunk(0);
    while (nID != 0 && nID != 1)
    {
        if (nID == nChunk)
        {
            pObject->Load(pStream);
            pStream->EndChunk();
            break;
        }
        pStream->m_nCurrentSize = pStream->m_nNextChunk; // skip the chunk
        nID = pStream->StartChunk(0);
    }
    delete pStream;
}

// retail 8254DFF0 (LTCG folded the only caller's nPlayer, 0, into the Load call)
void cSaveGame::LoadPlayerChunk(cFileInterface* pFile, int nChunk, cPlayerLoadSaveObject* pObject, int nPlayer)
{
    cLoadStream* pStream;
    if (pFile->HasData())
    {
        unsigned int nSize;
        const void* pData = pFile->GetData(nSize);
        pStream = new(eMem_System, __FILE__, 250) cLoadStream(pData, nSize);
    }
    else
    {
        if (!pFile->IsOpen())
            return;
        Fun_Runtime::cString path(pFile->GetPath());
        pStream = new(eMem_System, __FILE__, 255) cLoadStream(path);
    }

    int nID = pStream->StartChunk(0);
    while (nID != 0 && nID != 1)
    {
        if (nID == nChunk)
        {
            pObject->Load(pStream, nPlayer);
            pStream->EndChunk();
            break;
        }
        pStream->m_nCurrentSize = pStream->m_nNextChunk; // skip the chunk
        nID = pStream->StartChunk(0);
    }
    delete pStream;
}

// retail 8254E728
bool cSaveGame::Verify(cFileInterface* pFile)
{
    cLoadStream* pStream;
    if (pFile->HasData())
    {
        unsigned int nSize;
        const void* pData = pFile->GetData(nSize);
        pStream = new(eMem_System, __FILE__, 430) cLoadStream(pData, nSize);
    }
    else
    {
        if (!pFile->IsOpen())
            return false;
        Fun_Runtime::cString path(pFile->GetPath());
        pStream = new(eMem_System, __FILE__, 435) cLoadStream(path);
    }

    // StartChunk returns 0 for a damaged chunk and 1 for the end marker.
    bool bIntact;
    for (;;)
    {
        int nID = pStream->StartChunk(0);
        if (nID == 0)
        {
            bIntact = false;
            break;
        }
        if (nID == 1)
        {
            bIntact = true;
            break;
        }
        pStream->m_nCurrentSize = pStream->m_nNextChunk;
    }
    delete pStream;
    return bIntact;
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
