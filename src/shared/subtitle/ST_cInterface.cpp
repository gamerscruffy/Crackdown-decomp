// z:\rtw\depts\prog\libraries\shared\subtitle\ST_cInterface.cpp
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void* sub_8256F4E8(); // subtitle interface ctor (PROVISIONAL: returns constructed object)

static const char s_ST_cInterface_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\subtitle\\ST_cInterface.cpp";

void* g_pSubtitleInterface = 0; // 82DE4058

// 8256F128
void ST_cInterface_Create()
{
    if (g_pSubtitleInterface == 0) {
        void* p = sub_82381650(0x3C, 0x23, s_ST_cInterface_File, 0x28);
        if (p)
            g_pSubtitleInterface = sub_8256F4E8();
        else
            g_pSubtitleInterface = 0;
    }
}
