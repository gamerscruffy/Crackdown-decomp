// z:\rtw\depts\prog\libraries\shared\xuifrontend\XUI/XUIFE_XUI_cApplication.cpp (raw-offset pass)
extern int sub_826E41D0(void* pTypeface, int nFlag); // XUI: register typeface

extern char Glob_820A5A34[]; // vtable of the typeface descriptor
extern const wchar_t Glob_820DD5F0[]; // typeface name (L"Arial Unicode MS")

// retail 8269C0A8: PROVISIONAL name; register the Arial Unicode MS typeface, set this->0x34 on success
int XUIFE_XUI_cApplication_RegisterFont_8269C0A8(char* pThis)
{
    struct
    {
        void* pVtbl;
        const wchar_t* pName;
        int nUnknown58;
        float fScale;
        int nUnknown60;
    } tf;
    tf.pVtbl = Glob_820A5A34;
    tf.pName = Glob_820DD5F0;
    tf.nUnknown58 = 0;
    tf.fScale = 0.0f;
    tf.nUnknown60 = 0;
    int r = sub_826E41D0(&tf, 1);
    if (r >= 0)
    {
        *(int*)(pThis + 0x34) = 1;
        r = 0;
    }
    return r;
}
