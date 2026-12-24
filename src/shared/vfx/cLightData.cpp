// z:\rtw\depts\prog\libraries\shared\vfx\cLightData.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cLightData.h"
#include <string>
#include "fundamental/inplace.h"
#include "cGlobalLightManager.h"
#include "rwlegacy/src/plcore/bastream.h"

extern void sub_825B9CE8(sLightSlots* pSlots, const char* szName, cLightData* pData); // retail 825B9CE8

// retail 8259F2E8
RWS::CAttributeHandler* cLightData::MakeNew(const RWS::CAttributePacket& attr)
{
    return new((eMemType)0x10, __FILE__, 0x26) cLightData(attr);
}

// retail 8259F350 (no .pdata)
const char* cLightData::RetName() const
{
    return "cLightData";
}

// retail 8259F420
const char* cBillboardLightData::RetName() const
{
    return "cBillboardLightData";
}

const char* cAfterLightData::RetName() const
{
    return "cAfterLightData";
}

RWS::CAttributeHandler* cBillboardLightData::MakeNew(const RWS::CAttributePacket& attr)
{
    return new((eMemType)0x10, __FILE__, 0x9D) cBillboardLightData();
}

// retail 825BBE68
cLightData::cLightData(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    new (p + 0x18) std::string;
    *(p + 0x34) = 0;
    *(p + 0x35) = 0;
    *(p + 0x68) = 0;
    *(p + 0x69) = 0;
    *(float*)(p + 0x38) = 0.0f;
    *(float*)(p + 0x3C) = 0.0f;
    *(float*)(p + 0x40) = 0.0f;
    *(float*)(p + 0x44) = 0.0f;
    *(float*)(p + 0x48) = 0.0f;
    *(float*)(p + 0x4C) = 0.0f;
    *(float*)(p + 0x50) = 0.0f;
    *(float*)(p + 0x54) = 0.0f;
    *(float*)(p + 0x58) = 0.0f;
    *(float*)(p + 0x5C) = 0.0f;
    *(float*)(p + 0x60) = 0.0f;
    *(float*)(p + 0x64) = 0.0f;
    float* f = (float*)(p + 0x70);
    f[0] = 1.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[4] = 0.0f;
    f[5] = 1.0f;
    f[6] = 0.0f;
    f[8] = 0.0f;
    f[9] = 0.0f;
    f[10] = 1.0f;
    f[12] = 0.0f;
    f[13] = 0.0f;
    f[14] = 0.0f;
    *(float*)(p + 0xB0) = 0.0f;
    *(float*)(p + 0xB4) = 0.0f;
    *(float*)(p + 0xB8) = 0.0f;
    *(float*)(p + 0xC0) = 0.0f;
    *(float*)(p + 0xC4) = 0.0f;
    *(float*)(p + 0xC8) = 0.0f;
    *(float*)(p + 0xD0) = 0.0f;
    *(float*)(p + 0xD4) = 0.0f;
    *(float*)(p + 0xD8) = 0.0f;
    *(float*)(p + 0x110) = 0.0f;
    *(float*)(p + 0x114) = 0.0f;
    *(float*)(p + 0x118) = 0.0f;
    *(float*)(p + 0x120) = 0.0f;
    *(float*)(p + 0x124) = 0.0f;
    *(float*)(p + 0x128) = 0.0f;
    *(float*)(p + 0x130) = 0.0f;
    *(float*)(p + 0x134) = 0.0f;
    *(float*)(p + 0x138) = 0.0f;
}

// retail 825BBFA0
void cLightData::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cLightData";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            *(Fun_Runtime::cString*)(p + 0x18) = Fun_Runtime::cString((const char*)cursor.m_pEntry->m_Data);
            break;
        case 1:
            *(bool*)(p + 0x34) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 2:
            *(bool*)(p + 0x35) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 3:
            *(float*)(p + 0x38) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 4:
            *(float*)(p + 0x3C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 5:
            *(float*)(p + 0x50) = -(SwapFloat(cursor.m_pEntry->m_Data) * (1.0f / 90.0f));
            break;
        case 6:
            *(float*)(p + 0x54) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 7:
            *(float*)(p + 0x48) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 8:
            *(float*)(p + 0x4C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 9:
            *(float*)(p + 0x40) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 10:
            *(float*)(p + 0x44) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 11:
            *(float*)(p + 0x58) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 12:
            *(float*)(p + 0x5C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 13:
            *(float*)(p + 0x60) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 14:
            *(float*)(p + 0x64) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 15:
            *(bool*)(p + 0x68) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 16:
            *(bool*)(p + 0x69) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 17:
            *(bool*)(p + 0x6A) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 18:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            unsigned int r = static_cast<unsigned char>(v.X() * 255.0f);
            unsigned int g = static_cast<unsigned char>(v.Y() * 255.0f);
            unsigned int b = static_cast<unsigned char>(v.Z() * 255.0f);
            *(unsigned int*)(p + 0x6C) = 0xFF000000 | (r << 16) | (g << 8) | b;
            break;
        }
        case 19:
            *(unsigned char*)(p + 0x10C) = static_cast<unsigned char>(SwapU32(cursor.m_pEntry->m_Data));
            break;
        case 20:
            *(Fun_Runtime::Vec3*)(p + 0x120) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 21:
            *(Fun_Runtime::Vec3*)(p + 0x110) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 22:
            *(Fun_Runtime::Vec3*)(p + 0x130) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 23:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            float* f = (float*)(p + 0xFC);
            f[0] = v.X();
            f[1] = v.Y();
            f[2] = v.Z();
            break;
        }
        case 24:
            *(float*)(p + 0xE0) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 25:
            *(Fun_Runtime::Vec3*)(p + 0xD0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 26:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            float* f = (float*)(p + 0xEC);
            f[0] = v.X();
            f[1] = v.Y();
            f[2] = v.Z();
            break;
        }
        case 27:
            *(float*)(p + 0xE4) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 28:
            *(Fun_Runtime::Vec3*)(p + 0xB0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 29:
            *(float*)(p + 0xE8) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 30:
            *(Fun_Runtime::Vec3*)(p + 0xC0) = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    const Fun_Runtime::Vec3& vScale = *(Fun_Runtime::Vec3*)(p + 0x120);
    const Fun_Runtime::Vec3& vRotation = *(Fun_Runtime::Vec3*)(p + 0x130);
    Fun_Runtime::Mtx mTranslate;
    mTranslate.GetPos() = *(Fun_Runtime::Vec3*)(p + 0x110);
    Fun_Runtime::Mtx mRotX;
    Fun_Runtime::Mtx mRotY;
    Fun_Runtime::Mtx mRotZ;
    mRotX.RotateSet(Fun_Runtime::Vec3(1.0f, 0.0f, 0.0f), vRotation.X());
    mRotY.RotateSet(Fun_Runtime::Vec3(0.0f, 1.0f, 0.0f), vRotation.Y());
    mRotZ.RotateSet(Fun_Runtime::Vec3(0.0f, 0.0f, 1.0f), vRotation.Z());
    Fun_Runtime::Mtx mResult(vScale.X(), 0.0f, 0.0f, 0.0f, vScale.Y(), 0.0f, 0.0f, 0.0f, vScale.Z());
    mResult.TransformPost(mRotZ);
    mResult.TransformPost(mRotY);
    mResult.TransformPost(mRotX);
    mResult.TransformPost(mTranslate);
    *(Fun_Runtime::Mtx*)(p + 0x70) = mResult;

    if (g_pLightSlots != 0)
    {
        char szName[100];
        const wchar_t* pName = ((Fun_Runtime::cString*)(p + 0x18))->c_str();
        int i = 0;
        while (pName[i] != 0 && i < 99)
        {
            szName[i] = static_cast<char>(pName[i]);
            ++i;
        }
        szName[i] = 0;
        sub_825B9CE8(g_pLightSlots, szName, this);
    }
}

// retail 825BCFB0
cAfterLightData::cAfterLightData(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    m_bUnknown34 = false;
    *(float*)(p + 0x80) = 0.0f;
    *(float*)(p + 0x84) = 0.0f;
    *(float*)(p + 0x88) = 0.0f;
    *(float*)(p + 0x90) = 0.0f;
    *(float*)(p + 0x94) = 0.0f;
    *(float*)(p + 0x98) = 0.0f;
    *(float*)(p + 0xA0) = 0.0f;
    *(float*)(p + 0xA4) = 0.0f;
    *(float*)(p + 0xA8) = 0.0f;
    *(p + 0xDC) = 0;
    *(float*)(p + 0xB0) = 0.0f;
    *(float*)(p + 0xE0) = 0.0f;
    *(float*)(p + 0xE4) = 0.0f;
    *(float*)(p + 0xE8) = 0.0f;
    *(float*)(p + 0xF0) = 0.0f;
    *(float*)(p + 0xF4) = 0.0f;
    *(float*)(p + 0xF8) = 0.0f;
    *(float*)(p + 0x100) = 0.0f;
    *(float*)(p + 0x104) = 0.0f;
    *(float*)(p + 0x108) = 0.0f;
    *(float*)(p + 0xB4) = 0.0f;
    *(float*)(p + 0xB8) = 0.0f;
}

// retail 825BD0B8
void cAfterLightData::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cAfterLightData";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            m_strName = Fun_Runtime::cString(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 1:
            m_bUnknown34 = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 2:
            m_nUnknownDC = static_cast<unsigned char>(SwapU32(cursor.m_pEntry->m_Data));
            break;
        case 3:
            m_vScale = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 4:
            m_vPosition = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 5:
            m_vRotation = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 6:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            m_fUnknownCC[0] = v.X();
            m_fUnknownCC[1] = v.Y();
            m_fUnknownCC[2] = v.Z();
            break;
        }
        case 7:
            m_fUnknownB0 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 8:
            m_vUnknownA0 = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 9:
        {
            Fun_Runtime::Vec3 v = RWS::ReadEntryVector(*cursor.m_pEntry);
            m_fUnknownBC[0] = v.X();
            m_fUnknownBC[1] = v.Y();
            m_fUnknownBC[2] = v.Z();
            break;
        }
        case 10:
            m_fUnknownB4 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 11:
            m_vUnknown80 = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        case 12:
            m_fUnknownB8 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 13:
            m_vUnknown90 = RWS::ReadEntryVector(*cursor.m_pEntry);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    Fun_Runtime::Mtx mTranslate;
    mTranslate.GetPos() = m_vPosition;
    Fun_Runtime::Mtx mRotX;
    Fun_Runtime::Mtx mRotY;
    Fun_Runtime::Mtx mRotZ;
    mRotX.RotateSet(Fun_Runtime::Vec3(1.0f, 0.0f, 0.0f), m_vRotation.X());
    mRotY.RotateSet(Fun_Runtime::Vec3(0.0f, 1.0f, 0.0f), m_vRotation.Y());
    mRotZ.RotateSet(Fun_Runtime::Vec3(0.0f, 0.0f, 1.0f), m_vRotation.Z());
    Fun_Runtime::Mtx mResult(m_vScale.X(), 0.0f, 0.0f, 0.0f, m_vScale.Y(), 0.0f, 0.0f, 0.0f, m_vScale.Z());
    mResult.TransformPost(mRotZ);
    mResult.TransformPost(mRotY);
    mResult.TransformPost(mRotX);
    mResult.TransformPost(mTranslate);
    m_mtx = mResult;

    if (g_pLightSlots != 0)
    {
        // Narrowed copy of the name; nothing reads it (the consumer compiled away).
        char szName[100];
        const wchar_t* pName = m_strName.c_str();
        int i = 0;
        while (pName[i] != 0 && i < 99)
        {
            szName[i] = static_cast<char>(pName[i]);
            ++i;
        }
        szName[i] = 0;
    }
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
