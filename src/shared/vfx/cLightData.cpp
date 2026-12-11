// z:\rtw\depts\prog\libraries\shared\vfx\cLightData.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cLightData.h"
#include "cGlobalLightManager.h"
#include "rwlegacy/src/plcore/bastream.h"

// retail 8259F2E8
RWS::CAttributeHandler* cLightData::MakeNew(const RWS::CAttributePacket& attr)
{
    return new((eMemType)0x10, __FILE__, 0x26) cLightData(attr);
}

// retail 8259F420
RWS::CAttributeHandler* cBillboardLightData::MakeNew(const RWS::CAttributePacket& attr)
{
    return new((eMemType)0x10, __FILE__, 0x9D) cBillboardLightData();
}

// retail 8259F5C0
RWS::CAttributeHandler* cAfterLightData::MakeNew(const RWS::CAttributePacket& attr)
{
    return new((eMemType)0x10, __FILE__, 0xE9) cAfterLightData(attr);
}

// retail 82B40530: static initialiser registering the class with the RWS class factory (object 83194EA5).
RWS_REGISTERCLASS(cLightData, 0x140);

// retail 82B40580: static initialiser registering the class with the RWS class factory (object 83194EA6).
// retail 825BCB00
void cBillboardLightData::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cBillboardLightData";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            m_strUnknown18.assign(Fun_Runtime::cString(reinterpret_cast<const char*>(&cursor.m_pEntry->m_Data[0])));
            break;
        case 1:
        {
            unsigned int nValue = *reinterpret_cast<const unsigned int*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&nValue, 4);
            m_bUnknown34 = nValue != 0;
            break;
        }
        case 2:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[0] = fValue;
            break;
        }
        case 3:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[1] = fValue;
            break;
        }
        case 4:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[6] = -(fValue * (1.0f / 90.0f));
            break;
        }
        case 5:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[7] = fValue;
            break;
        }
        case 6:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[4] = fValue;
            break;
        }
        case 7:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[5] = fValue;
            break;
        }
        case 8:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[2] = fValue;
            break;
        }
        case 9:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[3] = fValue;
            break;
        }
        case 10:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[8] = fValue;
            break;
        }
        case 11:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[9] = fValue;
            break;
        }
        case 12:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[10] = fValue;
            break;
        }
        case 13:
        {
            float fValue = *reinterpret_cast<const float*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&fValue, 4);
            m_fUnknown38[11] = fValue;
            break;
        }
        case 14:
        {
            unsigned int nValue = *reinterpret_cast<const unsigned int*>(&cursor.m_pEntry->m_Data[0]);
            RwMemNative32(&nValue, 4);
            m_bUnknown68 = nValue != 0;
            break;
        }
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    if (g_pLightSlots != 0)
    {
        // Retail builds this narrow copy and never uses it (the consumer was compiled out); not dead code to remove.
        char acName[100];
        const wchar_t* pSource = m_strUnknown18.c_str();
        int i = 0;
        while (*pSource != 0 && i < 99)
        {
            acName[i++] = static_cast<char>(*pSource++);
        }
        acName[i] = 0;
    }
}

RWS_REGISTERCLASS(cBillboardLightData, 0x6C);

// retail 82B405D0: static initialiser registering the class with the RWS class factory (object 83194EA7).
RWS_REGISTERCLASS(cAfterLightData, 0x110);
