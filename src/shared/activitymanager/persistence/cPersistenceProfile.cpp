// z:\rtw\depts\prog\libraries\shared\activitymanager\persistence\cPersistenceProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cPersistenceProfile.h"
#include "activitymanager/cActivityManager.h"

// retail 82138440 (no .pdata)
const char* cPersistenceProfile::RetName() const
{
    return "cPersistenceProfile";
}

// retail 82AF97E0: static initialiser registering the class with the RWS class factory (object 82DE6D46).
RWS_REGISTERCLASS(cPersistenceProfile, 0x18);

static unsigned int ReadLittleEndianInt(unsigned int nRaw)
{
    return (nRaw >> 24) | ((nRaw >> 8) & 0xFF00) | ((nRaw & 0xFF00) << 8) | (nRaw << 24);
}

static float ReadLittleEndianFloat(float fRaw)
{
    unsigned int nSwapped = ReadLittleEndianInt(*reinterpret_cast<unsigned int*>(&fRaw));
    return *reinterpret_cast<float*>(&nSwapped);
}

// retail 82138450
void cPersistenceProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    Activity::cActivityManager& manager = Activity::cActivityManager::RetActivityManager();
    Activity::sPersistenceSettings& settings = manager.m_PersistenceSettings;
    Activity::sPersistenceSet* pSet2 = &settings.m_aSets[2];
    Activity::sPersistenceSet* pSet0 = &settings.m_aSets[0];
    Activity::sPersistenceSet* pSet1 = &settings.m_aSets[1];
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cPersistenceProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const RWS::CAttributePacket* pEntry = cursor.m_pEntry;
        switch (pEntry->m_nType)
        {
        case 1:
            pSet2->m_Slots.SetMaximum(ReadLittleEndianInt(*(const unsigned int*)pEntry->m_Data), 1);
            break;
        case 0:
            pSet2->m_Slots.SetMaximum(ReadLittleEndianInt(*(const unsigned int*)pEntry->m_Data), 0);
            break;
        case 2:
            pSet2->m_fScale = ReadLittleEndianFloat(*(const float*)pEntry->m_Data) * 0.01f;
            break;
        case 4:
            pSet0->m_Slots.SetMaximum(ReadLittleEndianInt(*(const unsigned int*)pEntry->m_Data), 1);
            break;
        case 3:
            pSet0->m_Slots.SetMaximum(ReadLittleEndianInt(*(const unsigned int*)pEntry->m_Data), 0);
            break;
        case 5:
            pSet0->m_fScale = ReadLittleEndianFloat(*(const float*)pEntry->m_Data) * 0.01f;
            break;
        case 7:
            pSet1->m_Slots.SetMaximum(ReadLittleEndianInt(*(const unsigned int*)pEntry->m_Data), 1);
            break;
        case 6:
            pSet1->m_Slots.SetMaximum(ReadLittleEndianInt(*(const unsigned int*)pEntry->m_Data), 0);
            break;
        case 8:
            pSet1->m_fScale = ReadLittleEndianFloat(*(const float*)pEntry->m_Data) * 0.01f;
            break;
        }
        cursor.m_pEntry = (const RWS::CAttributePacket*)((const char*)pEntry + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
