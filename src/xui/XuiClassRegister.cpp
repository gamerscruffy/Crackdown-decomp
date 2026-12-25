// XUI runtime (statically linked xuirunltcg): per-class XuiRegisterClass wrappers, Xui::CXuiClassBase<T>::Register.
// Symbol names come from the XDK's xuirun libraries; the element classes are declared only as far as Register needs.
#include <xtl.h>
#include <xui.h>
#include "../shared/fundamental/Memory.h"

// The game's operator delete, inlined into the runtime's element classes.
static __forceinline void XuiDelete(void* pUser)
{
    Fun_Runtime::cMemoryBlock block(pUser, (Fun_Runtime::eMemCtorType)0);
    block.Deallocate();
}

extern HXUICLASS g_hXuiElementClass; // retail 835AAB48; PROVISIONAL name (class looked up by the image presenter)
extern int g_nXuiRuntimeFlags; // retail 82DE4F68; PROVISIONAL name

namespace Xui
{

// Allocation attributes the runtime's element classes pass to XMemAlloc.
class CXuiElementAlloc
{
public:
    void* operator new(size_t nSize) { return XMemAlloc(nSize, 0x248E0000); }
    void operator delete(void* pUser) { XuiDelete(pUser); }
    HXUIOBJ m_hObj;
};

// Shared text members of the text elements (defaults and dtor in the runtime); size from XuiTextElement's layout.
class XuiTextCommon
{
public:
    static XUIElementPropVal* GetDefaultTextColor();
    static XUIElementPropVal* GetDefaultTextDropShadowColor();
    static XUIElementPropVal* GetDefaultPointSize();
    static XUIElementPropVal* GetDefaultStyleFlags();
    static XUIElementPropVal* GetDefaultLineSpacing();

    // XUIElementPropVal is only forward declared by xui.h; the value union is at +4.
    __forceinline XuiTextCommon()
    {
        m_dwTextColor = *(DWORD*)((char*)GetDefaultTextColor() + 4);
        m_dwDropShadowColor = *(DWORD*)((char*)GetDefaultTextDropShadowColor() + 4);
        m_fPointSize = *(float*)((char*)GetDefaultPointSize() + 4);
        m_p0C = NULL;
        m_p10 = NULL;
        m_dwStyleFlags = *(DWORD*)((char*)GetDefaultStyleFlags() + 4);
        m_nLineSpacing = *(DWORD*)((char*)GetDefaultLineSpacing() + 4);
    }
    ~XuiTextCommon(); // retail 826D19A8

    DWORD m_dwTextColor;
    DWORD m_dwDropShadowColor;
    float m_fPointSize;
    void* m_p0C;
    void* m_p10;
    DWORD m_dwStyleFlags;
    DWORD m_nLineSpacing;
};

// Only the flags word of the runtime's element implementation is modeled.
struct XuiElementImplFlags
{
    DWORD m_Unknown00[0xEC / 4];
    DWORD m_dwFlags;
};

// Image state of the image elements; ReleaseImage is in the runtime.
class XuiImageCommon
{
public:
    void ReleaseImage(); // retail 826F7938
    __forceinline XuiImageCommon()
    {
        m_p00 = NULL;
        m_78 = 1;
        m_74 = 0;
        m_84 = 0;
        m_04 = 0;
        m_08 = 0;
        m_7C = 0;
        m_80 = 0;
    }
    __forceinline ~XuiImageCommon()
    {
        ReleaseImage();
        if (m_p00)
            XuiDelete(m_p00);
    }
    void* m_p00;
    DWORD m_04;
    char m_08;
    DWORD m_Unknown0C[(0x74 - 0x0C) / 4];
    DWORD m_74;
    DWORD m_78;
    DWORD m_7C;
    DWORD m_80;
    DWORD m_84;
};

void* _GetObject(HXUIOBJ hObj, HXUICLASS hClass); // retail 826DDE80

// ORIGINAL layouts are unknown; members below are only the words the factory functions write.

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

    static HRESULT Unregister()
    {
        return XuiUnregisterClass(T::GetXuiClassName());
    }

    static HRESULT APIENTRY CreateInstance(HXUIOBJ hObj, void** ppvObj)
    {
        T* pThis = new T;
        if (!pThis)
            return E_OUTOFMEMORY;
        pThis->m_hObj = hObj;
        *ppvObj = pThis;
        return S_OK;
    }
    static HRESULT APIENTRY DestroyInstance(void* pvObj)
    {
        // Spelled out: a delete expression calls ??_G out of line, retail has it inlined.
        T* pThis = (T*)pvObj;
        if (pThis)
        {
            pThis->T::~T();
            T::operator delete(pThis);
        }
        return S_OK;
    }
    static HRESULT APIENTRY _ObjectProc(HXUIOBJ hObj, XUIMessage* pMessage, void* pvThis)
    {
        return ((T*)pvThis)->ObjectProc(pMessage);
    }
    static HXUICLASS s_hClass;
};

class XuiTextElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiText"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    __forceinline XuiTextElement() : m_p20(NULL) {}
    __forceinline ~XuiTextElement()
    {
        if (m_p20)
            XuiDelete(m_p20);
    }
    XuiTextCommon m_Text;
    void* m_p20;
};
template HRESULT CXuiClassBase<XuiTextElement>::Register(); // 826DA3B0
template HRESULT CXuiClassBase<XuiTextElement>::Unregister(); // 826DA448
template HRESULT APIENTRY CXuiClassBase<XuiTextElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DBE50

class XuiFigureElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiFigure"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04;
    DWORD m_08;
    DWORD m_0C;
    DWORD m_10;
    DWORD m_14;
    DWORD m_18;
    DWORD m_1C;
    DWORD m_20;
    DWORD m_24;
    DWORD m_28;
    DWORD m_2C;
    DWORD m_30;
    DWORD m_34;
    DWORD m_38;
    DWORD m_3C;
    DWORD m_40;
    DWORD m_44;
    DWORD m_48;
    DWORD m_4C;
    DWORD m_50;
    DWORD m_54;
    DWORD m_58;
    DWORD m_5C;
    DWORD m_60;
    DWORD m_64;
    DWORD m_68;
    DWORD m_6C;
    DWORD m_70;
    DWORD m_74;
    DWORD m_78;
    DWORD m_7C;
    DWORD m_80;
    DWORD m_84;
    DWORD m_88;
    DWORD m_8C;
    DWORD m_90;
    DWORD m_94;
    DWORD m_98;
    DWORD m_9C;
    DWORD m_A0;
    DWORD m_A4;
    DWORD m_A8;
    DWORD m_AC;
    DWORD m_B0;
    DWORD m_B4;
    DWORD m_B8;
    DWORD m_BC;
    DWORD m_C0;
    DWORD m_C4;
    DWORD m_C8;
    DWORD m_CC;
    DWORD m_D0;
    XuiFigureElement(); // retail 826D37D0
};
template HRESULT CXuiClassBase<XuiFigureElement>::Register(); // 826DA500
template HRESULT CXuiClassBase<XuiFigureElement>::Unregister(); // 826DA598
template HRESULT APIENTRY CXuiClassBase<XuiFigureElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DBF70

class XuiControlElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiControl"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04, m_08; int m_0C; DWORD m_10, m_14, m_18, m_1C, m_20, m_24; float m_28; DWORD m_2C; BYTE m_30; DWORD m_34;
    XuiControlElement() { m_28 = -1.0f; m_04 = 0; m_08 = 0; m_14 = 0; m_18 = 0; m_1C = 0; m_20 = 0; m_24 = 0; m_2C = 0; m_0C = -1; m_10 = 1; m_30 = 0xFF; m_34 = 0; }
    ~XuiControlElement(); // retail 826D3A68
};
template HRESULT CXuiClassBase<XuiControlElement>::Register(); // 826DA5A8
template HRESULT CXuiClassBase<XuiControlElement>::Unregister(); // 826DA640
template HRESULT APIENTRY CXuiClassBase<XuiControlElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC088

class XuiSceneElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiScene"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04;
    DWORD m_08;
    DWORD m_0C;
    DWORD m_10;
    DWORD m_14;
    DWORD m_18;
    DWORD m_1C;
    DWORD m_20;
    DWORD m_24;
    DWORD m_28;
    DWORD m_2C;
    DWORD m_30;
    DWORD m_34;
    DWORD m_38;
    DWORD m_3C;
    DWORD m_40;
    DWORD m_44;
    DWORD m_48;
    DWORD m_4C;
    DWORD m_50;
    __forceinline XuiSceneElement() { m_0C = 0; m_10 = 0; m_14 = 0; m_04 = 0; m_08 = 0; m_18 = 0; m_1C = 0; m_20 = 0; m_24 = 0; m_28 = 0; m_2C = 0; m_30 = 0; m_34 = 0; m_38 = 0; m_50 = 0; m_3C = 0; if (g_nXuiRuntimeFlags) m_38 = 8; m_40 = 0; m_44 = 0; m_48 = 0; m_4C = 0; }
    ~XuiSceneElement(); // retail 826D4060
};
template HRESULT CXuiClassBase<XuiSceneElement>::Register(); // 826DA6F8
template HRESULT CXuiClassBase<XuiSceneElement>::Unregister(); // 826DA790
template HRESULT APIENTRY CXuiClassBase<XuiSceneElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC240

// The classes below are modeled only as far as their Unregister wrapper needs (class-name string
// read from the retail wrapper); their Register/CreateInstance/ObjectProc are not written yet.
// NOTE: an Unregister wrapper sits directly AFTER the Register of its own class.
class XuiElementElement : public CXuiElementAlloc // PROVISIONAL C++ name; class string L"XuiElement" (826DA268 Register)
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiElement"; }
};
template HRESULT CXuiClassBase<XuiElementElement>::Unregister(); // 826DA2F8

class XuiButtonElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiButton"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
};
template HRESULT CXuiClassBase<XuiButtonElement>::Unregister(); // 826DA8B0

class XuiCheckboxElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCheckbox"; }
};
template HRESULT CXuiClassBase<XuiCheckboxElement>::Unregister(); // 826DAB20

class XuiRadioButtonElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiRadioButton"; }
};
template HRESULT CXuiClassBase<XuiRadioButtonElement>::Unregister(); // 826DAC40

class XuiScrollEndElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiScrollEnd"; }
};
template HRESULT CXuiClassBase<XuiScrollEndElement>::Unregister(); // 826DB190

class XuiListElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiList"; }
};
template HRESULT CXuiClassBase<XuiListElement>::Unregister(); // 826DB2B0

class XuiNavButtonElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiNavButton"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiButton"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    // Custom property get/set messages (PROVISIONAL meaning of 0x803 = get, 0x804 = set); pvData is a 4-word record.
    struct PropData { DWORD m_00; LPWSTR m_Text; DWORD m_Flag; DWORD m_0C; DWORD m_10; };
    HRESULT ObjectProc(XUIMessage* pMessage)
    {
        HRESULT hr = 0;
        if (pMessage->dwMessage == 0x803)
        {
            PropData* pData = (PropData*)pMessage->pvData;
            pMessage->bHandled = TRUE;
            pData->m_Text = m_p04;
            pData->m_Flag = m_08 & 1;
            pData->m_0C = m_0C;
            pData->m_10 = m_10;
        }
        else if (pMessage->dwMessage == 0x804)
        {
            PropData* pData = (PropData*)pMessage->pvData;
            pMessage->bHandled = TRUE;
            hr = XuiCopyString(&m_p04, pData->m_Text);
            if (SUCCEEDED(hr))
            {
                if (pData->m_Flag)
                    m_08 |= 1;
                else
                    m_08 &= ~1u;
                m_0C = pData->m_0C;
                m_10 = pData->m_10;
            }
        }
        return hr;
    }
    LPWSTR m_p04; DWORD m_08, m_0C, m_10;
    XuiNavButtonElement() { m_p04 = 0; m_08 = 0; m_0C = 0; m_10 = 0; }
    ~XuiNavButtonElement() { if (m_p04) XuiDelete(m_p04); }
};
template HRESULT CXuiClassBase<XuiNavButtonElement>::Register(); // 826DA8C0
template HRESULT CXuiClassBase<XuiNavButtonElement>::Unregister(); // 826DA958
template HRESULT APIENTRY CXuiClassBase<XuiNavButtonElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC4A8

class XuiTextPresenterElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiTextPresenter"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    __forceinline XuiTextPresenterElement() : m_20(-1.0f), m_24(0), m_28(0) {}
    XuiTextCommon m_Text;
    float m_20;
    DWORD m_24;
    DWORD m_28;
    __forceinline ~XuiTextPresenterElement() {}
};
template HRESULT CXuiClassBase<XuiTextPresenterElement>::Register(); // 826DACF8
template HRESULT CXuiClassBase<XuiTextPresenterElement>::Unregister(); // 826DAD90
template HRESULT APIENTRY CXuiClassBase<XuiTextPresenterElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC730

class XuiSoundElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiSound"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04;
    DWORD m_08;
    DWORD m_0C;
    XuiSoundElement(); // retail 826FBA98
};
template HRESULT CXuiClassBase<XuiSoundElement>::Register(); // 826DAE48
template HRESULT CXuiClassBase<XuiSoundElement>::Unregister(); // 826DAEE0
template HRESULT APIENTRY CXuiClassBase<XuiSoundElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC840

class XuiListItemElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiListItem"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiCheckbox"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04, m_08; float m_0C, m_10, m_14, m_18, m_1C, m_20;
    XuiListItemElement() { m_04 = 0; m_08 = 0; m_0C = 0.0f; m_10 = 0.0f; m_14 = 0.0f; m_18 = 0.0f; m_1C = 0.0f; m_20 = 0.0f; }
};
template HRESULT CXuiClassBase<XuiListItemElement>::Register(); // 826DAF98
template HRESULT CXuiClassBase<XuiListItemElement>::Unregister(); // 826DB030
template HRESULT APIENTRY CXuiClassBase<XuiListItemElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC9B0

class XuiCommonListElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCommonList"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiList"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04;
    DWORD m_08;
    DWORD m_0C;
    DWORD m_10;
    DWORD m_14;
    DWORD m_18;
    DWORD m_1C;
    DWORD m_20;
    DWORD m_24;
    DWORD m_28;
    DWORD m_2C;
    DWORD m_30;
    DWORD m_34;
    DWORD m_38;
    DWORD m_3C;
    XuiCommonListElement() { m_10 = 0; m_14 = 0; m_18 = 0; m_1C = 0; m_20 = 0; m_24 = 0; m_28 = 0; m_2C = 0; m_30 = 0; m_34 = 0; m_38 = 0; m_3C = 0; m_04 = 0; m_08 = 0; m_0C = 0; }
    ~XuiCommonListElement(); // retail 826D4F40
};
template HRESULT CXuiClassBase<XuiCommonListElement>::Register(); // 826DB2C0
template HRESULT CXuiClassBase<XuiCommonListElement>::Unregister(); // 826DB358
template HRESULT APIENTRY CXuiClassBase<XuiCommonListElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DCCD0

class XuiProgressBarElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiProgressBar"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04, m_08, m_0C, m_10; WORD m_14, m_16; DWORD m_18, m_1C, m_20, m_24, m_28;
    XuiProgressBarElement(); // defined by xuirun.lib:xuielemimp.obj
};
template HRESULT CXuiClassBase<XuiProgressBarElement>::Register(); // 826DB368
template HRESULT CXuiClassBase<XuiProgressBarElement>::Unregister(); // 826DB400
template HRESULT APIENTRY CXuiClassBase<XuiProgressBarElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DCD70

class XuiSliderElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiSlider"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04, m_08, m_0C, m_10, m_14, m_18, m_1C, m_20, m_24, m_28, m_2C; WCHAR m_30, m_32; DWORD m_34, m_38, m_3C, m_40, m_44, m_48;
    XuiSliderElement(); // defined by xuirun.lib:xuielemimp.obj
};
template HRESULT CXuiClassBase<XuiSliderElement>::Register(); // 826DB410
template HRESULT CXuiClassBase<XuiSliderElement>::Unregister(); // 826DB4A8
template HRESULT APIENTRY CXuiClassBase<XuiSliderElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DCE38

class XuiEditElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiEdit"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04;
    DWORD m_08;
    DWORD m_0C;
    DWORD m_10;
    DWORD m_14;
    DWORD m_18;
    DWORD m_1C;
    DWORD m_20;
    DWORD m_24;
    DWORD m_28;
    DWORD m_2C;
    DWORD m_30;
    DWORD m_34;
    DWORD m_38;
    DWORD m_3C;
    DWORD m_40;
    DWORD m_44;
    DWORD m_48;
    DWORD m_4C;
    DWORD m_50;
    DWORD m_54;
    DWORD m_58;
    DWORD m_5C;
    DWORD m_60;
    DWORD m_64;
    DWORD m_68;
    DWORD m_6C;
    DWORD m_70;
    DWORD m_74;
    DWORD m_78;
    DWORD m_7C;
    DWORD m_80;
    DWORD m_84;
    DWORD m_88;
    DWORD m_8C;
    DWORD m_90;
    DWORD m_94;
    DWORD m_98;
    DWORD m_9C;
    DWORD m_A0;
    DWORD m_A4;
    DWORD m_A8;
    DWORD m_AC;
    DWORD m_B0;
    DWORD m_B4;
    DWORD m_B8;
    DWORD m_BC;
    DWORD m_C0;
    DWORD m_C4;
    DWORD m_C8;
    DWORD m_CC;
    XuiEditElement(); // retail 826D5C28
    ~XuiEditElement(); // members freed by the retail ??_G, not modeled yet
};
// Its ??_G is too large to inline, so retail calls it.
template<> HRESULT CXuiClassBase<XuiEditElement>::DestroyInstance(void* pvObj)
{
    delete (XuiEditElement*)pvObj;
    return S_OK;
}
template HRESULT CXuiClassBase<XuiEditElement>::Register(); // 826DB4B8
template HRESULT CXuiClassBase<XuiEditElement>::Unregister(); // 826DB550
template HRESULT APIENTRY CXuiClassBase<XuiEditElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DCEE8

class XuiImagePresenterElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiImagePresenter"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);

    XuiImagePresenterElement(); // retail 826D62F8
    __forceinline ~XuiImagePresenterElement() {}
    XuiImageCommon m_Image;
    DWORD m_Unknown08[(0xD8 - 0x08) / 4];
};
// Also flags the object's element implementation.
template<> HRESULT APIENTRY CXuiClassBase<XuiImagePresenterElement>::CreateInstance(HXUIOBJ hObj, void** ppvObj)
{
    XuiImagePresenterElement* pThis = new XuiImagePresenterElement;
    if (!pThis)
        return E_OUTOFMEMORY;
    pThis->m_hObj = hObj;
    XuiElementImplFlags* pElement = (XuiElementImplFlags*)_GetObject(hObj, g_hXuiElementClass);
    if (pElement)
    {
        pElement->m_dwFlags |= 8;
        *ppvObj = pThis;
        return S_OK;
    }
    pThis->XuiImagePresenterElement::~XuiImagePresenterElement();
    XuiImagePresenterElement::operator delete(pThis);
    return 0x80300016;
}
template HRESULT CXuiClassBase<XuiImagePresenterElement>::Register(); // 826DB6B0
template HRESULT CXuiClassBase<XuiImagePresenterElement>::Unregister(); // 826DB748
template HRESULT APIENTRY CXuiClassBase<XuiImagePresenterElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DD180

class XuiImageElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiImage"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);

    __forceinline XuiImageElement() {}
    __forceinline ~XuiImageElement() {}
    XuiImageCommon m_Image;
};
// Also flags the object's element implementation.
template<> HRESULT APIENTRY CXuiClassBase<XuiImageElement>::CreateInstance(HXUIOBJ hObj, void** ppvObj)
{
    XuiImageElement* pThis = new XuiImageElement;
    if (!pThis)
        return E_OUTOFMEMORY;
    pThis->m_hObj = hObj;
    XuiElementImplFlags* pElement = (XuiElementImplFlags*)_GetObject(hObj, g_hXuiElementClass);
    if (pElement)
    {
        pElement->m_dwFlags |= 8;
        *ppvObj = pThis;
        return S_OK;
    }
    pThis->XuiImageElement::~XuiImageElement();
    XuiImageElement::operator delete(pThis);
    return 0x80300016;
}
template HRESULT CXuiClassBase<XuiImageElement>::Register(); // 826DB758
template HRESULT CXuiClassBase<XuiImageElement>::Unregister(); // 826DB7F0
template HRESULT APIENTRY CXuiClassBase<XuiImageElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DD300

class XuiTabSceneElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiTabScene"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiScene"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04, m_08; int m_0C; DWORD m_10, m_14;
    XuiTabSceneElement() { m_04 = 0; m_08 = 1; m_0C = -1; m_10 = 0; m_14 = 1; }
};
template HRESULT CXuiClassBase<XuiTabSceneElement>::Register(); // 826DB800
template HRESULT CXuiClassBase<XuiTabSceneElement>::Unregister(); // 826DB898
template HRESULT APIENTRY CXuiClassBase<XuiTabSceneElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DD3A0

class XuiNineGridElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiNineGrid"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount);
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04; char* m_p08; DWORD m_0C, m_10, m_14, m_18; void* m_p1C; DWORD m_20; DWORD m_aRest[112];
    XuiNineGridElement() { m_04 = 2; m_p08 = 0; m_p1C = 0; m_0C = 0; m_10 = 0; m_14 = 0; m_18 = 0; m_20 = 0; }
    __forceinline ~XuiNineGridElement()
    {
        if (m_p08)
            XuiDelete(m_p08);
        if (m_p1C)
            XuiDestroyBrush((HXUIBRUSH)m_p1C);
    }
};
template HRESULT CXuiClassBase<XuiNineGridElement>::Register(); // 826DB8A8
template HRESULT CXuiClassBase<XuiNineGridElement>::Unregister(); // 826DB940
template HRESULT APIENTRY CXuiClassBase<XuiNineGridElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DD4C8

class XuiCanvasElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCanvas"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);
    char* m_p04; char* m_p08;
    XuiCanvasElement() { m_p04 = 0; m_p08 = 0; }
    __forceinline ~XuiCanvasElement() { if (m_p04) XuiDelete(m_p04); if (m_p08) XuiDelete(m_p08); }
};
template HRESULT CXuiClassBase<XuiCanvasElement>::Register(); // 826DA308
template HRESULT CXuiClassBase<XuiCanvasElement>::Unregister(); // 826DA3A0

class XuiLabelElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiLabel"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);

};
template HRESULT CXuiClassBase<XuiLabelElement>::Register(); // 826DA458
template HRESULT CXuiClassBase<XuiLabelElement>::Unregister(); // 826DA4F0

class XuiVisualElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiVisual"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);
    char* m_p04;
    XuiVisualElement() { m_p04 = 0; }
    ~XuiVisualElement() { if (m_p04) XuiDelete(m_p04); }
};
template HRESULT CXuiClassBase<XuiVisualElement>::Register(); // 826DA650
template HRESULT CXuiClassBase<XuiVisualElement>::Unregister(); // 826DA6E8
template HRESULT APIENTRY CXuiClassBase<XuiVisualElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC108

class XuiBackButtonElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiBackButton"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiButton"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);

};
template HRESULT CXuiClassBase<XuiBackButtonElement>::Register(); // 826DA968
template HRESULT CXuiClassBase<XuiBackButtonElement>::Unregister(); // 826DAA00

class XuiRadioGroupElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiRadioGroup"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);
    char* m_p04; char* m_p08;
    XuiRadioGroupElement() { m_p04 = 0; m_p08 = 0; }
    ~XuiRadioGroupElement() { if (m_p04) XuiDelete(m_p04); if (m_p08) XuiDelete(m_p08); }
};
template HRESULT CXuiClassBase<XuiRadioGroupElement>::Register(); // 826DAC50
template HRESULT CXuiClassBase<XuiRadioGroupElement>::Unregister(); // 826DACE8
template HRESULT APIENTRY CXuiClassBase<XuiRadioGroupElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC618

class XuiGroupElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiGroup"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);

};
template HRESULT CXuiClassBase<XuiGroupElement>::Register(); // 826DADA0
template HRESULT CXuiClassBase<XuiGroupElement>::Unregister(); // 826DAE38

class XuiTransitionElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiTransition"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiElement"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04;
    DWORD m_08;
    DWORD m_0C;
    DWORD m_10;
    DWORD m_14;
    DWORD m_18;
    DWORD m_1C;
    DWORD m_20;
    DWORD m_24;
    XuiTransitionElement() { m_04 = 0; m_08 = 0; m_0C = 0; m_10 = 0; m_14 = 0; m_18 = 0; }
    ~XuiTransitionElement(); // members freed by the retail ??_G, not modeled yet
};
// Its ??_G is too large to inline, so retail calls it.
template<> HRESULT CXuiClassBase<XuiTransitionElement>::DestroyInstance(void* pvObj)
{
    delete (XuiTransitionElement*)pvObj;
    return S_OK;
}
template HRESULT CXuiClassBase<XuiTransitionElement>::Register(); // 826DAEF0
template HRESULT CXuiClassBase<XuiTransitionElement>::Unregister(); // 826DAF88
template HRESULT APIENTRY CXuiClassBase<XuiTransitionElement>::_ObjectProc(HXUIOBJ, XUIMessage*, void*); // 826DC908

class XuiCaretElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiCaret"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiControl"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);

};
template HRESULT CXuiClassBase<XuiCaretElement>::Register(); // 826DB560
template HRESULT CXuiClassBase<XuiCaretElement>::Unregister(); // 826DB5F8

class XuiMessageBoxElement : public CXuiElementAlloc
{
public:
    static LPCWSTR GetXuiClassName() { return L"XuiMessageBox"; }
    static LPCWSTR GetXuiBaseClassName() { return L"XuiScene"; }
    static const XUIElementPropDef* _GetPropDef(DWORD* pdwCount) { *pdwCount = 0; return 0; }
    HRESULT ObjectProc(XUIMessage* pMessage);
    DWORD m_04, m_08, m_0C; XuiMessageBoxElement() {}
};
template HRESULT CXuiClassBase<XuiMessageBoxElement>::Register(); // 826DB608
template HRESULT CXuiClassBase<XuiMessageBoxElement>::Unregister(); // 826DB6A0

} // namespace Xui
