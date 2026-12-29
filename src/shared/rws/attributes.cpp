#include "rws/attributes.h"
#include <string.h>

namespace RWS
{

// retail 8270E378: moves the cursor to the next entry whose command block carries m_pTag. nStep is non-zero when the
// cursor already stands on an entry that has been taken.
void CAttributeCursor::Step(unsigned int nStep)
{
    bool bFound = false;
    while (!IsFinished() && !bFound)
    {
        unsigned int nType = static_cast<unsigned int>(m_pEntry->m_nType);
        if (nType != 0x20000000 && nType != 0x40000000)
        {
            if (nType == 0x80000000)
            {
                nStep = strcmp(m_pTag, reinterpret_cast<const char*>(m_pEntry->m_Data)) == 0;
            }
            else if (static_cast<unsigned char>(nStep))
            {
                bFound = true;
                continue;
            }
        }
        m_pEntry = reinterpret_cast<const CAttributePacket*>(reinterpret_cast<const char*>(m_pEntry) +
                                                             m_pEntry->m_nNextOffset);
    }
}

// retail 821EBAB8 - PROVISIONAL name (see attributes.h): the entry's GUID at +0x08, each word byte-swapped.
RWSGUID ReadEntryGuid(const CAttributePacket& entry)
{
    RWSGUID guid = *reinterpret_cast<const RWSGUID*>(reinterpret_cast<const char*>(&entry) + 8);
    for (int i = 0; i < 4; ++i)
    {
        unsigned int n = guid.m_Data[i];
        guid.m_Data[i] = (n >> 24) | ((n >> 8) & 0xFF00) | ((n << 8) & 0xFF0000) | (n << 24);
    }
    return guid;
}

} // namespace RWS
