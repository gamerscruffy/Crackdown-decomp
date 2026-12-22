// z:\rtw\depts\prog\libraries\shared\xuifrontend\XUI/XUIFE_XUI_cElement.cpp (raw-offset pass)
#include "fundamental/Memory.h"
#include "fundamental/cString.h"
#include <xtl.h>
#include <xui.h>
#include <string>

extern int sub_826D8C50(int hObj, int* pOut);
extern void XuiGetClass(int a);
extern int sub_82AB9D98(const wchar_t* a, const wchar_t* b); // wide string compare, 0 when equal
extern const wchar_t Glob_820DD668[];                        // L"XuiImage"
extern char Glob_820E6B7C[]; // vtable, 12-byte wrapper
extern char Glob_820E6B88[]; // vtable, 8-byte wrapper
extern char* Glob_835AA6C4;
extern void* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pThis, HXUIOBJ hObj);
extern void sub_823839D0(void* pOutIter, void* pMap, void* pKey); // map find, iterator out
extern int Linear_8269B820(int p0, int p1);

// retail 8261DB68: PROVISIONAL name; wrap a XUI object: XuiImage objects get the 8-byte wrapper, others the 12-byte one
void* XUIFE_XUI_cElement_CreateWrapper_8261DB68(int hObj)
{
    int aInfo[2];
    int r = sub_826D8C50(hObj, aInfo);
    XuiGetClass(r);
    if (sub_82AB9D98((const wchar_t*)aInfo[1], Glob_820DD668) == 0)
    {
        void** p = (void**) new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cElement.cpp", 0x43) char[0xC];
        if (p == 0)
            return 0;
        p[1] = (void*)hObj;
        p[0] = Glob_820E6B7C;
        return p;
    }
    void** p = (void**) new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cElement.cpp", 0x46) char[0x8];
    if (p == 0)
        return 0;
    p[1] = (void*)hObj;
    p[0] = Glob_820E6B88;
    return p;
}

// retail 82624280
void* XUIFE_XUI_cElement_FindTab_82624280(char* pThis, int nTab)
{
    Fun_Runtime::cString sName = Fun_Runtime::cString::Format(L"Tab%d", nTab);
    HXUIOBJ hChild;
    XuiElementGetChildById(*(HXUIOBJ*)(pThis + 4), sName.c_str(), &hChild);
    return sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
}

// retail 82690F68: forward declared; defined below in address order
void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);

// retail 8263FF00: binds the "Button" child of pElem into pOut; hides it when not enabled (owner class unknown)
void* XUIFE_BindButton_8263FF00(void** pOut, char* pElem, char* pInfo)
{
    std::wstring sName(L"Button");
    *pOut = XUIFE_XUI_cElement_FindChild_82690F68(pElem, sName);
    pOut[1] = pInfo;
    bool bShow;
    if (Glob_835AA6C4[0x29C])
        bShow = true;
    else if (Glob_835AA6C4[0x2C0])
        bShow = true;
    else
        bShow = pInfo[0x90] != 0;
    if (!bShow)
        Linear_8269B820(*(int*)(pElem + 4), 0);
    return pOut;
}

// retail 8264E048: finds the "Title" child of the element at this+0x84 (owner class unknown)
void* XUIFE_GetTitleElement_8264E048(char* pThis)
{
    std::wstring sName(L"Title");
    HXUIOBJ hChild;
    XuiElementGetChildById(*(HXUIOBJ*)(*(char**)(pThis + 0x84) + 4), sName.c_str(), &hChild);
    return sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
}

// retail 82651C00: lazily caches the "video" child element (owner class unknown)
void* XUIFE_GetVideoElement_82651C00(char* pThis)
{
    if (*(void**)(pThis + 0x12C) == 0)
    {
        std::wstring sName(L"video");
        *(void**)(pThis + 0x12C) = XUIFE_XUI_cElement_FindChild_82690F68(*(char**)(pThis + 0x84), sName);
    }
    return *(void**)(pThis + 0x12C);
}

// retail 82690F68: PROVISIONAL name; find the child element of pThis named rName and return the registered wrapper
// for it (the stored node pointer minus 8), or 0
void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName)
{
    HXUIOBJ hChild;
    XuiElementGetChildById(*(HXUIOBJ*)(pThis + 4), rName.c_str(), &hChild);
    hChild = hChild;
    XUIFE_SingletonInstance_82692260();
    char* pMgr = (char*)XUIFE_SingletonInstance_82692260();
    int aIter[1];
    sub_823839D0(aIter, pMgr + 4, &hChild);
    int nNode = *(int*)(aIter[0] + 0x10);
    if (nNode == 0)
        return 0;
    return (void*)(nNode - 8);
}

// retail 82692EF8: PROVISIONAL name; true when pThis has a child element with the id rName
bool XUIFE_XUI_cElement_HasChild_82692EF8(char* pThis, const std::wstring& rName)
{
    HXUIOBJ hChild;
    XuiElementGetChildById(*(HXUIOBJ*)(pThis + 4), rName.c_str(), &hChild);
    return hChild != 0;
}
