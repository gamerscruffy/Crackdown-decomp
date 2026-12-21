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
