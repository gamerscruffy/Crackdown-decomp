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
