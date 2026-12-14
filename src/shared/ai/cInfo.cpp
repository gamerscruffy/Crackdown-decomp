// z:\rtw\depts\prog\libraries\shared\ai\cInfo.cpp (part: only the RWS class registration so far)
#include "ai/cInfo.h"
#include "fundamental/cHashTable.h"
#include <ctype.h>

// retail 82AFC858: static initialiser registering the class with the RWS class factory (object 82DEC6E6).
RWS_REGISTERCLASS(cInfo, 0x30);

cInfo::cInfoMap cInfo::ms_Infos;
char cInfo::ms_acNameBuffer[256];
int cInfo::ms_nNumInfos;

// retail 8215A4F0: the info is parsed into a new cInfo, which registers itself; no handler object is returned.
RWS::CAttributeHandler* cInfo::MakeNew(const RWS::CAttributePacket& attr)
{
    cInfo* pInfo = new((eMemType)0x11, __FILE__, 50) cInfo();
    pInfo->HandleAttributes(attr);
    return 0;
}

// retail 8215A590: drops the info from the name table (the hash does not lower-case, unlike RetInfoByName's).
void cInfo::Unregister()
{
    unsigned int nHash = 0x811C9DC5;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(m_pName); *p; ++p)
    {
        nHash = (nHash * 0x01000193) ^ *p;
    }
    const unsigned int nKey = nHash;
    cInfoMap::iterator it = ms_Infos.find(nKey);
    if (it != ms_Infos.end())
    {
        ms_Infos.erase(it);
    }
}

// retail 8215AD88: the info registered under the case-insensitive name, or null.
cInfo* cInfo::RetInfoByName(const char* pName)
{
    int nLength = 0;
    while (pName[nLength] != 0)
    {
        ms_acNameBuffer[nLength] = (char)tolower(pName[nLength]);
        ++nLength;
    }
    ms_acNameBuffer[nLength] = 0;
    cInfoMap::iterator it = ms_Infos.find(Fun_Runtime::cstrhash()(ms_acNameBuffer));
    if (it == ms_Infos.end())
    {
        return 0;
    }
    return it->second;
}

// retail 8215AC68: the rotation (a quaternion, converted with the usual 2*(..) terms done on the quaternion scaled by
// sqrt(2)) and position of the info as a matrix.
Fun_Runtime::Mtx cInfo::RetMatrix() const
{
    __vector4 vScale;
    vScale.x = vScale.y = vScale.z = vScale.w = 1.4142135f;
    __vector4 q = __vmulfp(m_Rotation.m_Vector, vScale);
    float x = q.x, y = q.y, z = q.z, w = q.w;
    Fun_Runtime::Mtx mtx;
    mtx.m_Matrix.r[0].x = 1.0f - y * y - z * z;
    mtx.m_Matrix.r[0].y = y * x + w * z;
    mtx.m_Matrix.r[0].z = z * x - w * y;
    mtx.m_Matrix.r[1].x = y * x - w * z;
    mtx.m_Matrix.r[1].y = 1.0f - x * x - z * z;
    mtx.m_Matrix.r[1].z = w * x + z * y;
    mtx.m_Matrix.r[2].x = w * y + z * x;
    mtx.m_Matrix.r[2].y = z * y - w * x;
    mtx.m_Matrix.r[2].z = 1.0f - x * x - y * y;
    mtx.m_Matrix.r[3].x = m_vPosition[0];
    mtx.m_Matrix.r[3].y = m_vPosition[1];
    mtx.m_Matrix.r[3].z = m_vPosition[2];
    return mtx;
}
