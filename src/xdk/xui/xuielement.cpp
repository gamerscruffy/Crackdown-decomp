// XDK static library code: XUI element accessors. The XDK supplied with the project has no Xbox headers.
// PROVISIONAL names for the element layout, the class cookie and the handle lookup helper.
typedef unsigned long DWORD;
typedef long HRESULT;
typedef struct _HXUIOBJ* HXUIOBJ;
struct D3DXMATRIX;

namespace Xui
{
struct XuiElement
{
    void* m_pObject;
    const wchar_t* m_szId;
    unsigned char m_Unknown08[0x18 - 0x8];
    XuiElement* m_pFirstChild;
    DWORD m_Unknown1C;
    XuiElement* m_pNext;
    DWORD m_Unknown24;
    XuiElement* m_pParent;

    HRESULT GetFullXForm(D3DXMATRIX* pXForm);
};

XuiElement* _GetObject(HXUIOBJ hObj, DWORD dwClass);
HXUIOBJ _GetHandle(void* pObject); // retail 826D99B0
}

extern DWORD g_XuiElementClass; // retail 835AAB48

// retail 826E18B8
extern "C" HRESULT XuiElementGetParent(HXUIOBJ hObj, HXUIOBJ* phObj)
{
    *phObj = 0;
    Xui::XuiElement* pElement = Xui::_GetObject(hObj, g_XuiElementClass);
    if (pElement == 0)
        return 0x80300016;
    *phObj = pElement->m_pParent != 0 ? Xui::_GetHandle(pElement->m_pParent->m_pObject) : 0;
    return 0;
}

// retail 826E1928
extern "C" HRESULT XuiElementGetFirstChild(HXUIOBJ hObj, HXUIOBJ* phObj)
{
    *phObj = 0;
    Xui::XuiElement* pElement = Xui::_GetObject(hObj, g_XuiElementClass);
    if (pElement == 0)
        return 0x80300016;
    *phObj = pElement->m_pFirstChild != 0 ? Xui::_GetHandle(pElement->m_pFirstChild->m_pObject) : 0;
    return 0;
}

// retail 826E1998
extern "C" HRESULT XuiElementGetNext(HXUIOBJ hObj, HXUIOBJ* phObj)
{
    *phObj = 0;
    Xui::XuiElement* pElement = Xui::_GetObject(hObj, g_XuiElementClass);
    if (pElement == 0)
        return 0x80300016;
    *phObj = pElement->m_pNext != 0 ? Xui::_GetHandle(pElement->m_pNext->m_pObject) : 0;
    return 0;
}

// retail 826E1CA8
extern "C" HRESULT XuiElementGetId(HXUIOBJ hObj, const wchar_t** pszId)
{
    *pszId = 0;
    Xui::XuiElement* pElement = Xui::_GetObject(hObj, g_XuiElementClass);
    if (pElement == 0)
        return 0x80300016;
    *pszId = pElement->m_szId;
    return 0;
}

// retail 826E1A78
extern "C" HRESULT XuiElementGetFullXForm(HXUIOBJ hObj, D3DXMATRIX* pXForm)
{
    Xui::XuiElement* pElement = Xui::_GetObject(hObj, g_XuiElementClass);
    if (pElement == 0)
        return 0x80300016;
    return pElement->GetFullXForm(pXForm);
}
