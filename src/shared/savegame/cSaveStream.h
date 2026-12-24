// z:\rtw\depts\prog\libraries\shared\savegame\cSaveStream.h
// Builds a save game image in memory and writes it to a file on destruction (CD2/Burn: SaveGame::cSaveStream).
// Retail's class is script-visible (cScriptHost base, vtable 820C7D00, size 0x50); member names follow
// Burn's/CD2's header, offsets retail's. Burn's m_nVersion, m_CurrentChunk and m_nType do not exist in CD1.
#ifndef SAVEGAME_CSAVESTREAM_H
#define SAVEGAME_CSAVESTREAM_H

#include "script/cScriptHost.h"
#include "fundamental/cString.h"

namespace SaveGame
{

class cSaveStream : public cScriptHost
{
public:
    cSaveStream();                                     // retail 8254D288
    virtual ~cSaveStream();                             // retail 8254D330 (deleting: 8254D220)

    // retail 8254D4A0: chunk header ('CRAK', 4, the chunk ID, checksum and size placeholders), not counted in the chunk size.
    void StartChunk(unsigned int nChunk);
    void EndChunk();                                   // retail 8254D558 PROVISIONAL name: XOR checksum and size into the chunk header
    void Write(const void* pData, unsigned int nSize); // retail 8254D5E8
    void WriteUInt16(unsigned short value)             // inlined
    {
        if (m_bValid)
        {
            Write_Direct(&value, sizeof(value));
            m_nChunkSize += sizeof(value);
        }
    }
    void WriteUInt64(unsigned __int64 value)           // PROVISIONAL name; inlined
    {
        if (m_bValid)
        {
            Write_Direct(&value, sizeof(value));
            m_nChunkSize += sizeof(value);
        }
    }
    template<class T> void WriteValue(T value)         // PROVISIONAL name; inlined
    {
        if (m_bValid)
        {
            Write_Direct(&value, sizeof(value));
            m_nChunkSize += sizeof(value);
        }
    }
    void WriteBool(const bool value);                  // retail 8254D738
    void WriteReal(float value);                       // retail 8254D788
    void WriteString(const Fun_Runtime::cString& string); // retail 8254D7D8
    void WriteStringFromScript(const char* pString);   // retail 8254D898

    Fun_Runtime::cString m_sFilename; // +0x1C
    bool m_bFile;                     // +0x38 write the image to m_sFilename on destruction
    unsigned char* m_pBuffer;         // +0x3C
    unsigned int m_nBufferSize;       // +0x40
    unsigned int m_nTotalSize;        // +0x44
    unsigned int m_nChunkSize;        // +0x48
    bool m_bValid;                    // +0x4C

private:
    void Write_Direct(const void* pData, unsigned int nSize); // retail 8254D638
};

} // namespace SaveGame

#endif // SAVEGAME_CSAVESTREAM_H
