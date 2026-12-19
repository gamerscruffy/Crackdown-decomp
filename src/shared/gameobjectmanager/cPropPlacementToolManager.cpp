// rtw\depts\prog\libraries\shared\gameobjectmanager\cPropPlacementToolManager.cpp (path string at retail 820A1AB0)
// PROVISIONAL: raw-offset, class layout not modeled. 0x40-byte object; +0 is a file handle opened on "D:\ppp.txt".
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void* sub_82AB6F80(const char* pPath, const char* pMode);
extern const char Glob_820A1AB0[], Glob_820A1B04[], Glob_820A1B08[];
extern int* g_f82DE2680;          // retail 82DE2680: the PPP tool manager instance
extern unsigned char g_f82DE2686; // retail 82DE2686: set when the instance exists

// retail 8239E408 - PROVISIONAL name: creates the PPP tool manager instance
void AI_cPropPlacementToolManager_Create_8239E408()
{
    int* p = (int*)sub_82381650(0x40, 3, Glob_820A1AB0, 0x10);
    if (p == 0)
    {
        g_f82DE2680 = 0;
    }
    else
    {
        p[0xD] = 0;
        p[0xE] = 0;
        p[0xF] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[0] = (int)sub_82AB6F80(Glob_820A1B08, Glob_820A1B04);
        p[9] = 0;
        p[0xB] = 0;
        g_f82DE2680 = p;
        *(unsigned char*)(p + 8) = 1;
        *((unsigned char*)p + 0x21) = 1;
        p[10] = -1;
    }
    g_f82DE2686 = (p != 0);
}
