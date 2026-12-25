// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Training/XUIFE_S_T_cTraining.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82658D78 allocates with this assert path (L"footer1", L"video"); the member below follows it

extern int Linear_82658CF8(int p0, int p1);  // retail 82658CF8
extern int sub_826E04C8(int hObj);           // retail 826E04C8

// retail 826590B8: PROVISIONAL name; returns the first 0x44-byte entry of the list at +0x8C whose element is enabled, or 0
char* XUIFE_S_T_cTraining_FindEnabledEntry_826590B8(char* pThis)
{
    char* pList = *(char**)(pThis + 0x8C);
    char* pEnd = *(char**)(pList + 0x10);
    for (char* pIt = *(char**)(pList + 0xC); pIt != pEnd; pIt += 0x44)
    {
        if (sub_826E04C8(*(int*)(Linear_82658CF8((int)pThis, (int)pIt) + 4)) != 0)
            return pIt;
        pEnd = *(char**)(*(char**)(pThis + 0x8C) + 0x10);
    }
    return 0;
}
