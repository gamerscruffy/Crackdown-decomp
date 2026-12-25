// z:\rtw\depts\prog\libraries\shared\savegame\cLoadStream.h
// Reads a save game image in chunks (CD2/Burn: SaveGame::cLoadStream). Retail's class is script-visible
// (cScriptHost base, vtable 820C7CC0, size 0x4C); member names follow Burn's/CD2's header, offsets retail's.
// Burn's version fields (m_nVersion, m_CurrentChunk, m_nType...) do not exist in CD1.
#ifndef SAVEGAME_CLOADSTREAM_H
#define SAVEGAME_CLOADSTREAM_H

#include "script/cScriptHost.h"
#include "fundamental/cString.h"

namespace SaveGame
{

class cLoadStream : public cScriptHost
{
public:
    cLoadStream(const Fun_Runtime::cString& filename);      // retail 8254C760
    cLoadStream(const void* pData, unsigned int nSize);     // retail 8254C940
    virtual ~cLoadStream();                                 // retail 8254CA58 (deleting: 8254C8D8)

    // retail 8254CAD8: checks the next chunk's header and checksum, returns its ID (0 and unloads on failure).
    int StartChunk(unsigned int* pSize);
    void EndChunk();                                        // retail 8254CC80
    const bool Read(void* pData, unsigned int nSize);       // retail 8254CCE0
    // retail 8254CD98. Every retail caller passes max 5, so LTCG folded it into the body.
    const bool ReadInt8(signed char& value, const signed char min, const signed char max);
    const bool ReadString(Fun_Runtime::cString& string, const unsigned int nMaxLength); // retail 8254CE10

    // Script-exposed readers (cFunctorFactory names, retail 8254C600); a failed read flags the save corrupt.
    float ReadAndRetReal();                                 // retail 8254CFD8
    bool ReadAndRetBool();                                  // retail 8254D048
    const char* ReadAndRetString();                         // retail 8254CEE0

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 8254D0B0
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C635E0 PROVISIONAL name. Declared only.

    bool m_bLoaded;                         // +0x1C
    unsigned int m_nBufferSize;              // +0x20
    unsigned char* m_pBuffer;                // +0x24
    unsigned int m_nNextChunk;               // +0x28 end of the current chunk
    unsigned int m_nCurrentSize;             // +0x2C read cursor
    Fun_Runtime::cStringc m_sTempNarrowString; // +0x30
};

} // namespace SaveGame

#endif // SAVEGAME_CLOADSTREAM_H
