// Game-side spew hook (retail 82320CE8, caller 82535460). Name and the globals' names are provisional: no
// symbol or string identifies them. It forwards every spew to G_Spew.Default_SpewHandler, which is its only
// caller in retail; that is what lets LTCG fold `this` to G_Spew inside cSpew's handlers.
#include "../shared/fundamental/cSpew.h"
#include <wchar.h>

// Object at *82DE290C: records the last warning text with the time it arrived.
struct sSpewWarningRecord
{
    unsigned char m_Unknown00[0x20];
    DWORD m_nTime;                    // +0x20
    bool m_bNew;                      // +0x24
    unsigned char m_Unknown25[0x0F];
    wchar_t m_szMessage[0x400];       // +0x34
};

sSpewWarningRecord* g_pSpewWarningRecord; // retail 82DE290C
bool g_bRecordSpewWarnings;               // retail 82DE2583
bool g_bUseFixedTime;                     // retail 82DE3FB0
DWORD g_nFixedTime;                       // retail 82D9912C

// retail 82320CE8
bool GameSpewHandler(const wchar_t* pFileW, const char* pFile, int nLine, const wchar_t* pCategory,
                     const wchar_t* pTypeName, Fun_Runtime::etSpewType eType, const wchar_t* pMessage)
{
    if (eType == Fun_Runtime::ev_WARN)
    {
        sSpewWarningRecord* pRecord = g_pSpewWarningRecord;
        if (pRecord != 0 && g_bRecordSpewWarnings)
        {
            wchar_t* pText = pRecord->m_szMessage;
            wcsncpy(pText, pMessage, 0x3ff);
            pText[0x3ff] = 0;
            pRecord->m_nTime = g_bUseFixedTime ? g_nFixedTime : GetTickCount();
            pRecord->m_bNew = true;
        }
    }
    return Fun_Runtime::G_Spew.Default_SpewHandler(pFileW, pFile, nLine, pCategory, pTypeName, eType, pMessage);
}
