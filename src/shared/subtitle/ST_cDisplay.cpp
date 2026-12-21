// z:\rtw\depts\prog\libraries\shared\subtitle\ST_cDisplay.cpp
#include <xtl.h>
#include <string>
#include "fundamental/Memory.h"

struct XUIFE_ObjectA;
extern XUIFE_ObjectA* XUIFE_SingletonInstance_82405DA8();
extern void sub_8245A110(void* pVector, void* ppValue); // vector<T*>::push_back
extern void sub_8240A788(); // cFontRendering init, declared only

static const char s_ST_cDisplay_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\subtitle\\ST_cDisplay.cpp";

// 0x70 bytes, vtable 820CA470
class ST_cDisplay
{
public:
    ST_cDisplay();
    virtual void Virtual_00() {}

    static ST_cDisplay* GetInstance();

    bool m_bUnknown04;
    bool m_bUnknown05;
    std::wstring m_Text;                // +0x08
    int m_Unknown24;
    int m_Unknown28;
    int m_Unknown2C;
    float m_Unknown30;
    float m_Unknown34;
    float m_Unknown38;
    int m_Unknown3C[(0x50 - 0x3C) / 4];
    float m_Unknown50;
    float m_Unknown54;
    int m_Unknown58[(0x70 - 0x58) / 4];
};

inline ST_cDisplay::ST_cDisplay()
    : m_Unknown30(0.0f), m_Unknown34(0.0f), m_Unknown38(0.0f), m_Unknown50(0.0f), m_Unknown54(0.0f)
{
    sub_8240A788();
    ST_cDisplay* pThis = this;
    sub_8245A110((char*)XUIFE_SingletonInstance_82405DA8() + 0xC, &pThis);
    m_Unknown24 = 0;
    m_bUnknown04 = true;
    m_bUnknown05 = false;
}

// 8256B588
ST_cDisplay* ST_cDisplay::GetInstance()
{
    static ST_cDisplay* s_pInstance = new((eMemType)0x23, s_ST_cDisplay_File, 0x24) ST_cDisplay;
    return s_pInstance;
}
