// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/XUIFE_S_S_cSplash.cpp (raw-offset pass)
extern int Glob_82BA6ED8[]; // retail 82BA6ED8, splash id list, 10-terminated
extern int Glob_82BA6EF0[]; // retail 82BA6EF0, alternate list, 10-terminated
extern unsigned char g_b82DE44BA; // selects the alternate list
extern bool sub_82B67024();

// retail 826542E8: PROVISIONAL name; first entry of the active list that may be shown (entry 2 only when
// sub_82B67024 is false), or the terminator 10
int XUIFE_S_S_cSplash_FirstId_826542E8()
{
    int* pList = Glob_82BA6ED8;
    if (g_b82DE44BA != 0)
        pList = Glob_82BA6EF0;
    int i = 0;
    if (pList[0] != 10)
    {
        do
        {
            if (pList[i] != 2)
                break;
            if (sub_82B67024())
                break;
            i++;
        } while (pList[i] != 10);
    }
    return pList[i];
}
