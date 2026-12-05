// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.cpp (part)
// Retail 8238B4F0..8238B6E0: the game prototype's constructor, deleting destructor and destructor. Its
// factory (82387418) is inline in cGameManager.h in retail; see cGamePrototype.h.
#include "cGamePrototype.h"
#include "rws/attributes.h"
#include "rwlegacy/src/plcore/bastream.h"

// retail 8238B4F0
cGamePrototype::cGamePrototype(const RWS::CAttributePacket& attr) : GOM::cNonGameBasePrototype(attr)
{
}

// retail 8238B610 (deleting destructor 8238B5A8). The strings go last to first, then the inline
// cNonGameBasePrototype destructor (vptr reset) and cObjectPrototype's (82393738).
cGamePrototype::~cGamePrototype()
{
}

// Reads a string entry: the payload is a narrow C string.
static inline const char* RetEntryString(const RWS::CAttributePacket* pEntry)
{
    return reinterpret_cast<const char*>(pEntry->m_Data);
}

// Reads a 16-bit entry, stored little-endian.
static inline unsigned short RetEntryUInt16(const RWS::CAttributePacket* pEntry)
{
    unsigned short nValue = *reinterpret_cast<const unsigned short*>(pEntry->m_Data);
    RwMemNative16(&nValue, sizeof(nValue));
    return nValue;
}

// retail 8238B6E0
void cGamePrototype::HandleAttributes(const RWS::CAttributePacket& attr)
{
    CollectResources(attr);
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cGameManager";
    cursor.Step(0);
    const RWS::CAttributePacket* pEntry = &attr;
    while (pEntry->m_nNextOffset != 0)
    {
        switch (pEntry->m_nType)
        {
        case 0:
            m_sString0 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 1:
            m_sString1 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 2:
            m_nSetting0 = RetEntryUInt16(pEntry);
            break;
        case 3:
            m_sString2 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 4:
            m_nSetting1 = RetEntryUInt16(pEntry);
            break;
        case 5:
            m_sString3 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 6:
            m_nSetting2 = RetEntryUInt16(pEntry);
            break;
        case 7:
            m_sString4 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 8:
            m_nSetting3 = RetEntryUInt16(pEntry);
            break;
        case 9:
            m_sString5 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 10:
            m_nSetting4 = RetEntryUInt16(pEntry);
            break;
        case 11:
            m_sString6 = Fun_Runtime::cString(RetEntryString(pEntry));
            break;
        case 12:
            m_nSetting5 = RetEntryUInt16(pEntry);
            break;
        }
        pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 82387418 (cGameManager.h line 110)
GOM::cObjectPrototype* cGamePrototype::MakePrototype(const RWS::CAttributePacket& attr)
{
    return new(eMem_Prototype, __FILE__, 110) cGamePrototype(attr);
}
