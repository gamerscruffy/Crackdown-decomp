#include "fundamental/Memory.h"

// PROVISIONAL name: per-glyph-run scale record (x/y scale, user value, valid flag)
struct sFontScaleRecord { float m_fScaleX; float m_fScaleY; int m_nValue; bool m_bValid; sFontScaleRecord() : m_bValid(false) {} };

// retail 8240AAD0 (r3-r5/r7 unused)
int cFontRendering_CreateScaleRecord(float fSize, int, int, int nValue, int, sFontScaleRecord** ppOut)
{
    float fScale = fSize * 0.0625f;
    sFontScaleRecord* pRec = new((eMemType)0, "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\Hud\\Font\\cFontRendering.cpp", 0x81) sFontScaleRecord;
    // ORIGINAL BUG: pRec is written without a null check when the allocation fails
    pRec->m_fScaleX = fScale;
    pRec->m_fScaleY = fScale;
    pRec->m_nValue = nValue;
    pRec->m_bValid = true;
    *ppOut = pRec;
    return 0;
}
