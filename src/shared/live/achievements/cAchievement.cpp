// cAchievement (live/Achievements/cAchievement.cpp). Raw offsets; class layout only partly known.
#include "fundamental/Memory.h"
#include <string>
#include <string.h>

// retail 82445360 - PROVISIONAL name: copy from another achievement, deep-copying the 16 KB picture buffer at +0x70.
void cAchievement_CopyFrom_82445360(char* pThis, const char* pOther)
{
    *(int*)(pThis + 8) = *(const int*)(pOther + 8);
    ((std::wstring*)(pThis + 0xc))->assign(*(const std::wstring*)(pOther + 0xc), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x28))->assign(*(const std::wstring*)(pOther + 0x28), 0, std::wstring::npos);
    *(int*)(pThis + 0x44) = *(const int*)(pOther + 0x44);
    pThis[0x75] = pOther[0x75];
    char bUnlocked = pOther[0x76];
    pThis[0x76] = bUnlocked;
    if (bUnlocked)
        ((std::wstring*)(pThis + 0x48))->assign(*(const std::wstring*)(pOther + 0x48), 0, std::wstring::npos);
    if (*(void* const*)(pOther + 0x70))
    {
        void* pPicture = Fun_Runtime::FunMalloc(0x4000, 0, (eMemType)0, false, Fun_Runtime::eMemCtorType_None, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\Achievements/cAchievement.cpp", 0x93);
        *(void**)(pThis + 0x70) = pPicture;
        memcpy(pPicture, *(void* const*)(pOther + 0x70), 0x4000);
        pThis[0x74] = pOther[0x74];
    }
    else
    {
        *(void**)(pThis + 0x70) = 0;
        pThis[0x74] = pOther[0x74];
    }
}

#include <xtl.h>
#include <time.h>
#include <wchar.h>

extern void sub_82744D58(void* pFileTime, void* pTm); // retail 82744D58 (file time -> broken-down time)

// retail 82445440 - PROVISIONAL name: formats an achieved file time as L"%d/%m/%y".
std::wstring cAchievement_FormatDate_82445440(unsigned __int64 nFileTime)
{
    struct tm tmValue;
    sub_82744D58(&nFileTime, &tmValue);
    std::wstring sFormat(L"%d/%m/%y");
    wchar_t aBuffer[0x400];
    wcsftime(aBuffer, 0x400, sFormat.c_str(), &tmValue);
    return std::wstring(aBuffer);
}

// retail 82445188 - PROVISIONAL name: constructs an achievement from an XACHIEVEMENT_DETAILS record (id, label, description,
// unachieved text, image id +0x14, achieved file time +0x18, flags +0x20) and the picture-slot value.
char* cAchievement_Construct_82445188(char* pThis, const char* pRecord, int nPicture)
{
    unsigned char bUnlocked;
    *(int*)pThis = 0x820ACBF8; // vtable
    *(int*)(pThis + 4) = 0;
    new (pThis + 0xC) std::wstring();
    new (pThis + 0x28) std::wstring();
    new (pThis + 0x48) std::wstring();
    *(int*)(pThis + 0x70) = 0;
    *(int*)(pThis + 8) = *(const int*)pRecord;
    ((std::wstring*)(pThis + 0xC))->assign(std::wstring(*(const wchar_t* const*)(pRecord + 4)), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x28))->assign(std::wstring(*(const wchar_t* const*)(pRecord + 8)), 0, std::wstring::npos);
    *(int*)(pThis + 0x44) = *(const int*)(pRecord + 0x14);
    unsigned int nFlags = *(const unsigned int*)(pRecord + 0x20);
    bUnlocked = (unsigned char)((nFlags >> 0x11) & 1);
    pThis[0x75] = bUnlocked;
    if (bUnlocked == 0 || (*(const unsigned short*)(pRecord + 0x20) & 1) == 0)
    {
        pThis[0x76] = 0;
    }
    else
    {
        pThis[0x76] = 1;
        ((std::wstring*)(pThis + 0x48))->assign(cAchievement_FormatDate_82445440(*(const unsigned __int64*)(pRecord + 0x18)), 0, std::wstring::npos);
        unsigned __int64 nAchieved = *(const unsigned __int64*)(pRecord + 0x18);
        unsigned __int64 nNow;
        GetSystemTimeAsFileTime((FILETIME*)&nNow);
        unsigned __int64 nElapsed = nNow - nAchieved;
        if (nNow <= nAchieved)
            nElapsed = 0;
        *(unsigned __int64*)(pThis + 0x68) = nElapsed / 864000000000ULL; // days since achieved
    }
    *(int*)(pThis + 0x70) = nPicture;
    unsigned char bVisible = 0;
    if (pThis[0x75] != 0 || (*(const unsigned int*)(pRecord + 0x20) & 8) != 0)
        bVisible = 1;
    pThis[0x74] = bVisible;
    return pThis;
}

// PROVISIONAL name: maps an achievement kind index to a localized string id.
// Only called from XUIFE_S_ROH_cAchievement_FindSlot_82649AB0.
int cAchievement_KindToStringId_82445548(int* pOutId, int nKind)
{
    switch (nKind)
    {
    case 0:    *pOutId = 0x7D; return 1;
    case 1:    *pOutId = 0x7B; return 1;
    case 2:    *pOutId = 0x7C; return 1;
    case 3:    *pOutId = 0x7A; return 1;
    case 4:    *pOutId = 0x7E; return 1;
    case 7:    *pOutId = 0x5E; return 1;
    case 0xB:  *pOutId = 0x61; return 1;
    case 0xC:  *pOutId = 0x62; return 1;
    case 0xD:  *pOutId = 0x63; return 1;
    case 0xE:  *pOutId = 0x64; return 1;
    case 0xF:  *pOutId = 0x65; return 1;
    case 0x12: *pOutId = 0x78; return 1;
    case 0x1C: *pOutId = 0x79; return 1;
    default:   *pOutId = 0x9B; return 0;
    }
}
