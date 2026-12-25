// z:/rtw/depts/prog/libraries/shared/ai/cInfo.h (file name assumed)
#ifndef CINFO_H
#define CINFO_H

#include "rws/classfactory.h"
#include "fundamental/Memory.h"
#include "fundamental/Matrix.h"
#include "fundamental/Quat.h"
#include <map>

class cInfo
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8215A4F0
    // retail 8215A4F0 inlines this (the only caller).
    cInfo()
    {
        m_vPosition[0] = 0.0f;
        m_vPosition[1] = 0.0f;
        m_vPosition[2] = 0.0f;
        m_fUnknown24 = 10.0f;
        m_fUnknown28 = 20.0f;
        m_fUnknown2C = 4.0f;
        ++ms_nNumInfos;
    }
    // retail 8215A6A8 PROVISIONAL name: walks the packet's "cInfo" attributes (RWS attribute iterator 8270E378).
    void HandleAttributes(const RWS::CAttributePacket& attr);
    static cInfo* RetInfoByName(const char* pName);                            // retail 8215AD88 PROVISIONAL name
    void Unregister();                                                          // retail 8215A590 PROVISIONAL name
    void Destroy();                                                             // retail 8215A638 PROVISIONAL name
    float RetHeading() const;                                                  // retail 8215B638
    bool IsInsideAnyActivityVolume() const;                                    // retail 8215B6A8
    static cInfo* FindInfoNearest(Fun_Runtime::Vec3 vecPosition);            // retail 8215B520
    static cInfo* FindInfoNearest_NoZeroSize(Fun_Runtime::Vec3 vecPosition); // retail 8215B568
    Fun_Runtime::Vec3 RetPosition() const;                                     // retail 8215B5B0 PROVISIONAL name (w = 1)
    bool IsPositionWithinRange28(Fun_Runtime::Vec3 vPos) const;                // retail 8215B720 PROVISIONAL name
    bool IsPositionWithinRange24(Fun_Runtime::Vec3 vPos) const;                // retail 8215B788 PROVISIONAL name
    Fun_Runtime::Mtx RetMatrix() const;                                        // retail 8215AC68 PROVISIONAL name

    float m_vPosition[3];                // +0x00 PROVISIONAL name
    unsigned char m_Unknown0C[4];        // +0x0C
    Fun_Runtime::Quat m_Rotation;        // +0x10 PROVISIONAL name
    const char* m_pName;                 // +0x20 PROVISIONAL name: the name the info is registered under
    float m_fUnknown24;                  // +0x24 starts as 10
    float m_fUnknown28;                  // +0x28 starts as 20
    float m_fUnknown2C;                  // +0x2C starts as 4

    // Memory type not checked yet.
    typedef std::map<unsigned int, cInfo*, std::less<unsigned int>,
                     Fun_Runtime::cAllocator<std::pair<const unsigned int, cInfo*>, eMem_Default_STL> > cInfoMap;

    static cInfoMap ms_Infos;            // retail 82DEC6FC PROVISIONAL name: infos by FNV-1 hash of the lowercased name
    static int ms_nNumInfos;             // retail 82DE2374 PROVISIONAL name: the constructor counts instances
    static char ms_acNameBuffer[256];    // retail 82D32F68 PROVISIONAL name (size unknown): the lowercased lookup name
};

#endif // CINFO_H
