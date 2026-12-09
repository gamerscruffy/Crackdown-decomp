// XUI runtime (statically linked xuirunltcg): per-class XuiRegisterClass wrappers, Xui::CXuiClassBase<T>::Register.
// Symbol names come from the XDK's xuirun libraries; the element classes are declared only as far as Register needs.
#include <xtl.h>
#include <xui.h>

namespace Xui
{

template<class T> class CXuiClassBase
{
public:
    static HRESULT Register()
    {
        XUIClass cls;
        memset(&cls, 0, sizeof(cls));
        cls.szClassName = T::GetXuiClassName();
        cls.szBaseClassName = T::GetXuiBaseClassName();
        cls.Methods.CreateInstance = (PFN_CREATEINST)CreateInstance;
        cls.Methods.DestroyInstance = (PFN_DESTROYINST)DestroyInstance;
        cls.Methods.ObjectProc = (PFN_OBJECT_PROC)_ObjectProc;
        cls.pPropDefs = T::_GetPropDef(&cls.dwPropDefCount);

        HRESULT hr = XuiRegisterClass(&cls, &s_hClass);
        if (FAILED(hr))
            return hr;
        return S_OK;
    }

    static HRESULT APIENTRY CreateInstance(HXUIOBJ hObj, void** ppvObj);
    static HRESULT APIENTRY DestroyInstance(void* pvObj);
    static HRESULT APIENTRY _ObjectProc(HXUIOBJ hObj, XUIMessage* pMessage, void* pvThis);
    static HXUICLASS s_hClass;
};

class XuiTextElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiText"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiTextElement>::Register(); // 826DA3B0

class XuiFigureElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiFigure"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiFigureElement>::Register(); // 826DA500

class XuiControlElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiControl"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiControlElement>::Register(); // 826DA5A8

class XuiSceneElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiScene"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiSceneElement>::Register(); // 826DA6F8

class XuiNavButtonElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiNavButton"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiButton"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiNavButtonElement>::Register(); // 826DA8C0

class XuiTextPresenterElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiTextPresenter"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiTextPresenterElement>::Register(); // 826DACF8

class XuiSoundElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiSound"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiSoundElement>::Register(); // 826DAE48

class XuiListItemElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiListItem"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiCheckbox"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiListItemElement>::Register(); // 826DAF98

class XuiCommonListElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCommonList"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiList"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiCommonListElement>::Register(); // 826DB2C0

class XuiProgressBarElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiProgressBar"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiProgressBarElement>::Register(); // 826DB368

class XuiSliderElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiSlider"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiSliderElement>::Register(); // 826DB410

class XuiEditElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiEdit"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiEditElement>::Register(); // 826DB4B8

class XuiImagePresenterElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiImagePresenter"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiImagePresenterElement>::Register(); // 826DB6B0

class XuiImageElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiImage"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiImageElement>::Register(); // 826DB758

class XuiTabSceneElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiTabScene"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiScene"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiTabSceneElement>::Register(); // 826DB800

class XuiNineGridElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiNineGrid"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
};
template HRESULT CXuiClassBase<XuiNineGridElement>::Register(); // 826DB8A8

class XuiCanvasElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCanvas"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiCanvasElement>::Register(); // 826DA308

class XuiLabelElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiLabel"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiLabelElement>::Register(); // 826DA458

class XuiVisualElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiVisual"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiVisualElement>::Register(); // 826DA650

class XuiBackButtonElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiBackButton"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiButton"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiBackButtonElement>::Register(); // 826DA968

class XuiRadioGroupElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiRadioGroup"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiRadioGroupElement>::Register(); // 826DAC50

class XuiGroupElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiGroup"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiGroupElement>::Register(); // 826DADA0

class XuiTransitionElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiTransition"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiTransitionElement>::Register(); // 826DAEF0

class XuiCaretElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCaret"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiCaretElement>::Register(); // 826DB560

class XuiMessageBoxElement
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiMessageBox"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiScene"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
};
template HRESULT CXuiClassBase<XuiMessageBoxElement>::Register(); // 826DB608

} // namespace Xui
