// z:\rtw\depts\prog\libraries\shared\audioengine\AudioInterface.cpp (raw-offset pass)
#include <string.h>
#include "fundamental/Memory.h"

extern char g_b82BAA55F;                                        // audio engine initialised
extern char sub_82258440(char* szName, int* pOut1, int* pOut2); // parses "name" into two values
extern int sub_822584D0(unsigned nValue, const char* szRest);

// retail 8224DE40: PROVISIONAL name; parses an "<name>\t<rest>" audio reference ("Silence" yields -10)
void AudioInterface_ParseReference_8224DE40(const char* szRef, int* pResult, int* pOut1, int* pOut2)
{
    if (g_b82BAA55F == 0)
    {
        *pResult = -10;
        *pOut1 = -6;
        *pOut2 = -6;
        return;
    }
    if (szRef == 0)
        return;
    const char* pTab = strchr(szRef, 9);
    if (pTab == 0)
        return;
    int nLen = pTab - szRef;
    if (strncmp(szRef, "Silence", 7) == 0)
    {
        *pResult = -10;
        return;
    }
    char* pName = new ((eMemType)0x3B, "z:\\rtw\\depts\\prog\\libraries\\shared\\audioengine\\AudioInterface.cpp", 0xC7) char[nLen + 1];
    memcpy(pName, szRef, nLen);
    pName[nLen] = 0;
    char bOk = sub_82258440(pName, pOut1, pOut2);
    if (pName != 0)
    {
        Fun_Runtime::cMemoryBlock block(pName, (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
    }
    if (bOk != 0)
    {
        if ((unsigned)*pOut1 < 0x46)
            *pResult = sub_822584D0(*pOut1, pTab + 1);
        else
            *pResult = -6;
    }
}
