#include <string.h>
#include <wchar.h>
// z:\rtw\depts\prog\libraries\shared\xuifrontend\XUI/XUIFE_XUI_cApplication.cpp (raw-offset pass)
extern int sub_826E41D0(void* pTypeface, int nFlag); // XUI: register typeface

extern char Glob_820A5A34[]; // vtable of the typeface descriptor
extern const wchar_t Glob_820DD5F0[]; // typeface name (L"Arial Unicode MS")

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void* sub_823818E0(unsigned nSize, unsigned nFlags);
extern void* sub_82692580(); // XUIFE_SingletonInstance
extern void* sub_82282BA0(); // XUIFE_SingletonInstance
extern void* sub_82ABDF90(void* pDst, const void* pSrc, unsigned n); // memcpy
extern void* sub_82ABDE40(void* pDst, int nVal, unsigned n);         // memset
extern int sub_8270A818(void* pOut);
extern int sub_8269C120(void* pThis, int n);
extern void sub_8270A9A0();
extern void sub_8213BF98(void* pStr, const void* pInit);  // std::basic_string ctor
extern void sub_8213BFF8(void* pStr, int a, int b);       // std::basic_string::_Tidy
extern const void* sub_82381AA8();
extern int sub_826D48E8(void* pObj, const void* pStr);
extern int sub_826D9D08(void* pObj, const void* pStr);
extern void sub_826DDF58();
extern void sub_827066E0();
extern int sub_826E20A8(const wchar_t* pStr, int n);
extern void sub_826C42F8(int nOwner, void* pObj);
extern void sub_8261B660();
extern int XUIFE_XUI_cApplication_RegisterFont_8269C0A8(char* pThis);
extern void* g_p82DE4F60;
extern char g_b82BAA3A3;
extern void** g_p82DE291C;
extern void (*g_pfn82DE21B4)();
extern const char Glob_820DD5A0[]; // z:\...\XUI/XUIFE_XUI_cApplication.cpp
extern void* g_vt820E62E8[];
extern void* g_vt820A868C[];
extern const wchar_t Glob_820DD628[];

// retail 8261BF00 (PROVISIONAL name): application start-up. this+0x78 = owner handle, +0x7C = 0x84-byte init block,
// +0x80 = 0x148-byte object ('b s 3 D' magic 0x44337362).
void XUIFE_XUI_cApplication_Init_8261BF00(char* pThis, int nOwner, const void* pInitData, int a4, int a5)
{
    char local80[0x80];
    char str[0x20]; // std::basic_string: +4 buffer/pointer, +0x18 capacity
    *(int*)(pThis + 0x78) = nOwner;
    void** pSing = (void**)sub_82692580();
    ((void (*)(void*))(*(void***)pSing)[0])(pSing);
    int* pBlock = (int*)sub_82381650(0x84, 0x34, Glob_820DD5A0, 0x138);
    if (pBlock != 0)
    {
        pBlock[1] = nOwner;
        pBlock[0] = (int)g_vt820E62E8;
        sub_82ABDF90(pBlock + 2, pInitData, 0x7C);
    }
    *(int**)(pThis + 0x7C) = pBlock;
    int r = sub_8270A818(local80);
    if (r >= 0 && sub_8269C120(pThis, 0) < 0)
    {
        sub_8270A9A0();
    }
    void** pSing2 = (void**)sub_82692580();
    ((void (*)(void*))(*(void***)pSing2)[3])(pSing2);
    sub_8213BF98(str, sub_82381AA8());
    const void* pStr = (*(unsigned*)(str + 0x18) < 8) ? (const void*)(str + 4) : *(const void**)(str + 4);
    if (sub_826D48E8(g_p82DE4F60, pStr) != 0 && sub_826D9D08(g_p82DE4F60, pStr) >= 0)
    {
        sub_826DDF58();
    }
    if (g_b82BAA3A3 != 0)
    {
        void** pObj = (void**)sub_82381650(8, 0x34, Glob_820DD5A0, 0x14D);
        g_p82DE291C = pObj;
        if (pObj != 0)
            *pObj = g_vt820A868C;
        sub_827066E0();
    }
    XUIFE_XUI_cApplication_RegisterFont_8269C0A8((char*)sub_82282BA0());
    sub_82282BA0();
    sub_826E41D0(local80, 0);
    char* pSingleton = (char*)sub_82282BA0();
    if (sub_826E20A8(Glob_820DD628, 0) >= 0)
    {
        *(int*)(pSingleton + 0x30) = 1;
    }
    int nOwnerHandle = *(int*)(pThis + 0x78);
    g_pfn82DE21B4 = sub_8261B660;
    int* pObj80 = (int*)sub_823818E0(0x27B0, 0x24800000);
    if (pObj80 != 0)
    {
        sub_82ABDE40(pObj80, 0, 0x148);
        pObj80[1] = 1;
        pObj80[3] = 1;
        pObj80[2] = nOwnerHandle;
        pObj80[0] = 0x44337362;
        sub_826C42F8(nOwnerHandle, pObj80);
    }
    *(int**)(pThis + 0x80) = pObj80;
    sub_8213BFF8(str, 1, 0);
}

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

// retail 826D48E8 (PROVISIONAL name): wcscmp-style compare of the current string at 82DE4F60 with pStr, treating null as smallest.
// The first argument is ignored (retail reloads the global).
int sub_826D48E8(void* pObj, const void* pStr)
{
    const wchar_t* pCur = (const wchar_t*)g_p82DE4F60;
    if (pCur == 0)
    {
        if (pStr != 0)
            return -1;
        return 0;
    }
    if (pStr == 0)
        return 1;
    return wcscmp(pCur, (const wchar_t*)pStr);
}
