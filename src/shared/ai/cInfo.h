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
    static cInfo* RetInfoByName(const char* pName);                            // retail 8215AD88 PROVISIONAL name
    Fun_Runtime::Mtx RetMatrix() const;                                        // retail 8215AC68 PROVISIONAL name

    float m_vPosition[3];                // +0x00 PROVISIONAL name
    unsigned char m_Unknown0C[4];        // +0x0C
    Fun_Runtime::Quat m_Rotation;        // +0x10 PROVISIONAL name
    unsigned char m_Unknown20[0x10];     // +0x20

    // Memory type not checked yet.
    typedef std::map<unsigned int, cInfo*, std::less<unsigned int>,
                     Fun_Runtime::cAllocator<std::pair<const unsigned int, cInfo*>, eMem_Default_STL> > cInfoMap;

    static cInfoMap ms_Infos;            // retail 82DEC6FC PROVISIONAL name: infos by FNV-1 hash of the lowercased name
    static char ms_acNameBuffer[256];    // retail 82D32F68 PROVISIONAL name (size unknown): the lowercased lookup name
};

#endif // CINFO_H
