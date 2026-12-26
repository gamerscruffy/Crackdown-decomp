// z:\rtw\depts\prog\libraries\shared\ai\cInfo.cpp (part: only the RWS class registration so far)
#include "ai/cInfo.h"
#include "rws/attributes.h"
#include "fundamental/cHashTable.h"
#include <ctype.h>
#include <string.h>
#include "ai/AIUtil.h"
#include "ai/cCharacterEntityIF.h"
#include "activitymanager/cActivityManager.h"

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

// retail 8270E340 (PROVISIONAL): the packet has a first word and its second word is 0x20000000
bool sub_8270E340(const RWS::CAttributePacket& attr)
{
    const unsigned int* p = reinterpret_cast<const unsigned int*>(&attr);
    return p[0] != 0 && p[1] == 0x20000000;
}
extern Fun_Runtime::Mtx sub_8213BB60(const RWS::CAttributePacket& entry); // retail 8213BB60 (the entry's payload as a matrix)
extern void sub_82185FF0(Fun_Runtime::Mtx& m);                            // retail 82185FF0
extern unsigned int g_nLongestName_82DE2378;                              // retail 82DE2378
extern unsigned int g_nNameBytes_82DE237C;                                // retail 82DE237C

static float SwapInfoFloat(const unsigned int* pData)
{
    const unsigned char* p = reinterpret_cast<const unsigned char*>(pData);
    union
    {
        unsigned int n;
        float f;
    } u;
    u.n = (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
    return u.f;
}

// retail 8215A6A8
void cInfo::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cInfo";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
        {
            if (!sub_8270E340(attr))
                Unregister();
            const char* pSource = reinterpret_cast<const char*>(cursor.m_pEntry->m_Data);
            const size_t nSize = strlen(pSource) + 1;
            char* pName = static_cast<char*>(operator new(nSize, (eMemType)0x11, __FILE__, 135));
            m_pName = pName;
            if (nSize != 0)
            {
                strncpy(pName, pSource, nSize - 1);
                pName[nSize - 1] = 0;
            }
            const unsigned int nLength = strlen(pSource);
            if (g_nLongestName_82DE2378 < nLength)
                g_nLongestName_82DE2378 = nLength;
            g_nNameBytes_82DE237C += strlen(pSource);
            if (strlen(m_pName) != 0)
                _strupr(const_cast<char*>(m_pName));
            unsigned int nHash = 0x811C9DC5;
            for (const unsigned char* p = reinterpret_cast<const unsigned char*>(m_pName); *p; ++p)
                nHash = (nHash * 0x01000193) ^ *p;
            const unsigned int nKey = nHash;
            cInfo*& pSlot = ms_Infos[nKey];
            if (pSlot != 0)
            {
                delete pSlot;
                pSlot = 0;
            }
            ms_Infos[nKey] = this;
            break;
        }
        case 1:
            m_fUnknown24 = SwapInfoFloat(cursor.m_pEntry->m_Data);
            break;
        case 2:
            m_fUnknown28 = SwapInfoFloat(cursor.m_pEntry->m_Data);
            break;
        case 3:
            m_fUnknown2C = SwapInfoFloat(cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        if (cursor.m_pEntry->m_nType == 1)
        {
            Fun_Runtime::Mtx mWorld = sub_8213BB60(*cursor.m_pEntry);
            sub_82185FF0(mWorld);
            *reinterpret_cast<XMVECTOR*>(m_vPosition) = mWorld.m_Matrix.r[3];
            m_Rotation = Fun_Runtime::Quat(mWorld);
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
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

// retail 8215A638 PROVISIONAL name: unregisters the info, frees its name buffer (memory type 2) and then the info itself (memory type 1).
void cInfo::Destroy()
{
    Unregister();
    if (m_pName != 0)
    {
        Fun_Runtime::cMemoryBlock nameBlock(const_cast<char*>(m_pName), (Fun_Runtime::eMemCtorType)2);
        nameBlock.Deallocate();
        m_pName = 0;
    }
    Fun_Runtime::cMemoryBlock block(this, (Fun_Runtime::eMemCtorType)1);
    block.Deallocate();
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

// retail 8215B5B0 PROVISIONAL name: the info's position as a vector with w = 1 (hidden return pointer).
Fun_Runtime::Vec3 cInfo::RetPosition() const
{
    Fun_Runtime::Vec3 vPos(m_vPosition[0], m_vPosition[1], m_vPosition[2]);
    vPos.m_Vector.w = 1.0f;
    return vPos;
}

// retail 8215B720 PROVISIONAL name: true when vPos is within +-m_fUnknown2C in height and m_fUnknown28 horizontally.
bool cInfo::IsPositionWithinRange28(Fun_Runtime::Vec3 vPos) const
{
    if (fabsf(vPos.Y() - m_vPosition[1]) > m_fUnknown2C)
        return false;
    float fDX = vPos.X() - m_vPosition[0];
    float fDZ = vPos.Z() - m_vPosition[2];
    return sqrtf(fDZ * fDZ + fDX * fDX) <= m_fUnknown28;
}

// retail 8215B788 PROVISIONAL name: as 8215B720 but the horizontal limit is m_fUnknown24.
bool cInfo::IsPositionWithinRange24(Fun_Runtime::Vec3 vPos) const
{
    if (fabsf(vPos.Y() - m_vPosition[1]) > m_fUnknown2C)
        return false;
    float fDX = vPos.X() - m_vPosition[0];
    float fDZ = vPos.Z() - m_vPosition[2];
    return sqrtf(fDZ * fDZ + fDX * fDX) <= m_fUnknown24;
}

// retail 8215B638 ("RetHeading"): the yaw of the info's flattened facing direction, in degrees.
float cInfo::RetHeading() const
{
    return AI::VecToYaw(RetRooftopDirection(this));
}

// retail 8215B6A8 ("IsInsideAnyActivityVolume")
bool cInfo::IsInsideAnyActivityVolume() const
{
    return Activity::cActivityManager::RetActivityManager().m_aPersistenceControllers[0].IsPositionInside(
        Fun_Runtime::Vec3(m_vPosition[0], m_vPosition[1], m_vPosition[2]));
}

// retail 8215AE70 (PROVISIONAL name): the info whose position is nearest to *pPosition (squared distance, vsubfp + vmsum3fp)
__declspec(noinline) cInfo* sub_8215AE70(const Fun_Runtime::Vec3* pPosition)
{
    cInfo* pNearest = 0;
    double dBest = 3.4028234663852886e+38;
    for (cInfo::cInfoMap::iterator it = cInfo::ms_Infos.begin(); it != cInfo::ms_Infos.end(); ++it)
    {
        cInfo* pInfo = it->second;
        Fun_Runtime::Vec3 vInfo(pInfo->m_vPosition[0], pInfo->m_vPosition[1], pInfo->m_vPosition[2]);
        __vector4 vDelta = __vsubfp(pPosition->m_Vector, vInfo.m_Vector);
        float fDistSq = __vmsum3fp(vDelta, vDelta).x;
        if ((double)fDistSq < dBest)
        {
            dBest = fDistSq;
            pNearest = pInfo;
        }
    }
    return pNearest;
}
// retail 8215AF78 (PROVISIONAL name): nearest info with non-zero size whose height is within range, by horizontal distance
__declspec(noinline) cInfo* sub_8215AF78(const Fun_Runtime::Vec3* pPosition)
{
    cInfo* pNearest = 0;
    double dBest = 3.4028234663852886e+38;
    for (cInfo::cInfoMap::iterator it = cInfo::ms_Infos.begin(); it != cInfo::ms_Infos.end(); ++it)
    {
        cInfo* pInfo = it->second;
        float fDX = pPosition->X() - pInfo->m_vPosition[0];
        float fDZ = pPosition->Z() - pInfo->m_vPosition[2];
        if (0.0 < (double)pInfo->m_fUnknown28 && fabsf(pPosition->Y() - pInfo->m_vPosition[1]) < pInfo->m_fUnknown2C)
        {
            double dDist = (double)(fDZ * fDZ + fDX * fDX);
            if (dDist < dBest)
            {
                dBest = dDist;
                pNearest = pInfo;
            }
        }
    }
    return pNearest;
}

// retail 8215B520 ("FindInfoNearest")
cInfo* cInfo::FindInfoNearest(Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Vec3 aPosition(vecPosition.X(), vecPosition.Y(), vecPosition.Z());
    return sub_8215AE70(&aPosition);
}

// retail 8215B568 ("FindInfoNearest_NoZeroSize")
cInfo* cInfo::FindInfoNearest_NoZeroSize(Fun_Runtime::Vec3 vecPosition)
{
    Fun_Runtime::Vec3 aPosition(vecPosition.X(), vecPosition.Y(), vecPosition.Z());
    return sub_8215AF78(&aPosition);
}

// retail 8215B518 (PROVISIONAL name; no .pdata, no direct callers): tail-calls cInfo::RetInfoByName
cInfo* cInfo_RetInfoByNameThunk_8215B518(const char* pName)
{
    return cInfo::RetInfoByName(pName);
}
