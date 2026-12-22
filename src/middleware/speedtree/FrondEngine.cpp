// FrondEngine.cpp (SpeedTreeRT, part)
#include "fundamental/Memory.h"

extern unsigned int sub_82390248(const void* pVector); // retail 82390248: vector size

class CIndexedGeometry
{
public:
    void AddStrip_8272EBB8(unsigned short nLod, const unsigned short* pIndices, unsigned short nCount); // retail 8272EBB8

    char m_Unknown00[0x1E];
    unsigned short m_nStrips;
};

// PROVISIONAL layout.
class CFrondEngine
{
public:
    void BuildStrips_82732618(unsigned short nLod, int nBase, const void* pProfile); // PROVISIONAL name

    CIndexedGeometry* m_pGeometry;
    char m_Unknown04[0x28 - 0x4];
    unsigned int m_nSegments;
};

// retail 82732618
void CFrondEngine::BuildStrips_82732618(unsigned short nLod, int nBase, const void* pProfile)
{
    if (m_pGeometry != 0)
    {
        for (unsigned int i = 0; i < m_nSegments; ++i)
        {
            unsigned short nCount = (unsigned short)(sub_82390248(pProfile) * 2);
            unsigned short* pIndices = (unsigned short*)new((eMemType)0x3e, "", 0x26e) char[nCount * 2];
            for (unsigned int j = 0; j < sub_82390248(pProfile) * 2; ++j)
                pIndices[j] = (unsigned short)(sub_82390248(pProfile) * i * 2 + j + nBase);
            m_pGeometry->AddStrip_8272EBB8(nLod, pIndices, nCount);
            // ORIGINAL BUG: pIndices is never freed here
            m_pGeometry->m_nStrips++;
        }
    }
}

struct sSpeedTreeStr2 // inlined MSVC8 std::string layout (0x1C), same as FileAccess.cpp
{
    int pad;
    union { char buf[16]; char* ptr; } u;
    unsigned int size;
    unsigned int cap;
};

extern sSpeedTreeStr2* sub_8213B778(sSpeedTreeStr2* pOut, const char* pSrc);
extern void* sub_8273F640(void* pMem, sSpeedTreeStr2* pStr);

// retail 8273A798: PROVISIONAL name; frond engine constructor (default values, builds the default BezierSpline)
char* CFrondEngine_Ctor_8273A798(char* pThis)
{
    *(int*)(pThis + 0x00) = 0;
    *(int*)(pThis + 0x08) = 0;
    *(int*)(pThis + 0x0C) = 0;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x18) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 1;
    *(int*)(pThis + 0x28) = 2;
    *(int*)(pThis + 0x30) = 4;
    *(int*)(pThis + 0x34) = 1;
    *(char*)(pThis + 0x38) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    *(int*)(pThis + 0x48) = 0;
    *(int*)(pThis + 0x50) = 0x3f800000;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 0x58) = 0;
    *(int*)(pThis + 0x4C) = 4;
    *(int*)(pThis + 0x5C) = 0x3d4ccccd;
    *(int*)(pThis + 0x60) = 2;
    *(int*)(pThis + 0x64) = 1;
    sSpeedTreeStr2 tmp;
    bool bBuilt = false;
    void* pSpline;
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\FrondEngine.cpp", 0x38) char[0x5C];
    if (pMem != 0)
    {
        bBuilt = true;
        pSpline = sub_8273F640(pMem, sub_8213B778(&tmp, "BezierSpline 0.0 1.0 0.0 { 3 0 0.00138887 0.337009 0.941501 0.132767 0.493215 0.998903 1 0.00102074 0.23702 1 -6.24607e-008 0.307222 -0.951638 0.126974 }"));
    }
    else
        pSpline = 0;
    *(void**)(pThis + 0x2C) = pSpline;
    if (bBuilt && tmp.cap >= 16)
        operator delete(tmp.u.ptr);
    return pThis;
}
