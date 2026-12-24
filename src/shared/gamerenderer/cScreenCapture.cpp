// z:\rtw\depts\prog\libraries\shared\gamerenderer\cScreenCapture.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/cParser.h"
#include "cScreenCapture.h"
#include "commandprocessor/cConsoleCommand.h"
#include "fundamental/inplace.h"
#include <string>
#include "fundamental/Memory.h"
#include <new>

// retail 823B05B0 (no .pdata)
const char* cScreenCapture::RetName() const
{
    return "cScreenCapture";
}

// retail 82B22B28: static initialiser registering the class with the RWS class factory (object 8307635B).
RWS_REGISTERCLASS(cScreenCapture, 0x7C);

extern void* sub_8292F738(int nSize, int nAlign); // retail 8292F738
extern int Wrapper_829328B8(int p0);              // retail 829328B8
extern void sub_827102D0(void* pHandler, void* pId, unsigned short priority); // retail 827102D0 (CEventHandler::LinkMsgToEventHandler)
extern Cmd::cConsoleCommand g_83077F70; // retail 83077F70
extern void sub_823B1F08(void* pObject, wchar_t* pArgs); // retail 823B1F08
extern Cmd::cConsoleCommand g_83077F90; // retail 83077F90
extern void ConsoleCmd_setcapturetiling_823B1F28(void* pObject, wchar_t* pArgs); // retail 823B1F28
extern Cmd::cConsoleCommand g_83077FB0; // retail 83077FB0
extern void sub_823B2018(void* pObject, wchar_t* pArgs); // retail 823B2018
extern Cmd::cConsoleCommand g_83077FD0; // retail 83077FD0
extern void sub_823B2040(void* pObject, wchar_t* pArgs); // retail 823B2040
extern Cmd::cConsoleCommand g_83077FF0; // retail 83077FF0
extern void ConsoleCmd_capname_823B2090(void* pObject, wchar_t* pArgs); // retail 823B2090
extern Cmd::cConsoleCommand g_83078010; // retail 83078010
extern void sub_823B2150(void* pObject, wchar_t* pArgs); // retail 823B2150
extern Cmd::cConsoleCommand g_83078030; // retail 83078030
extern void sub_823B2140(void* pObject, wchar_t* pArgs); // retail 823B2140
extern Cmd::cConsoleCommand g_83078050; // retail 83078050
extern void sub_823B2070(void* pObject, wchar_t* pArgs); // retail 823B2070
extern char Vtbl_82080E3C[]; // retail 82080E3C
extern char Vtbl_820A4228[]; // retail 820A4228
extern char Vtbl_820A425C[]; // retail 820A425C
extern cScreenCapture* g_p82DE26F0; // retail 82DE26F0
extern int g_82DE26F4;              // retail 82DE26F4
extern std::string g_8306F3E0;      // retail 8306F3E0
extern float g_f82C43080;           // retail 82C43080
extern float g_f83077F18;           // retail 83077F18
extern int g_831A4680;              // retail 831A4680
extern int g_831A46A8;              // retail 831A46A8
extern void* sub_827101E0(void* pHandler, int* pId); // retail 827101E0 (CEventHandler message unlink)
extern void sub_8270E458(void* pBase); // retail 8270E458
extern char Vtbl_82075144[]; // retail 82075144
extern int g_831A4BD8;              // retail 831A4BD8 (ERROR_NOT_A_VALID_MESSAGE_ID)

// retail 823B0EE8
cScreenCapture::cScreenCapture()
{
    char* p = (char*)this;
    *(int*)(p + 0x4) = 0;
    *(int*)(p + 0x8) = 0;
    *(int*)(p + 0xc) = 0;
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0;
    *(char**)(p + 0x18) = Vtbl_82080E3C;
    *(int*)(p + 0x1c) = 1;
    *(char**)p = Vtbl_820A4228;
    *(char**)(p + 0x18) = Vtbl_820A425C;
    std::string* pName = (std::string*)(p + 0x44);
    std::string* pFile = (std::string*)(p + 0x60);
    new (pName) std::string;
    new (pFile) std::string;
    g_83077F70.Add(L"screencapture", sub_823B1F08, 0, L"Takes a screenshot", L"capture", true, 0);
    g_83077F90.Add(L"setcapturetiling", ConsoleCmd_setcapturetiling_823B1F28, 0, L"Sets horizontal & vertical screen tiling for captures", L"capture", true, 0);
    g_83077FB0.Add(L"stopmc", sub_823B2018, 0, L"Stops current movie capture", L"capture", true, 0);
    g_83077FD0.Add(L"startmc", sub_823B2040, 0, L"Starts movie capture", L"capture", true, 0);
    g_83077FF0.Add(L"capname", ConsoleCmd_capname_823B2090, 0, L"Sets capture base filename", L"capture", true, 0);
    g_83078010.Add(L"capforcefx", sub_823B2150, 0, L"Force special effects on for captures", L"capture", true, 0);
    g_83078030.Add(L"capdefaultfx", sub_823B2140, 0, L"Use ingame effect settings for captures", L"capture", true, 0);
    g_83078050.Add(L"resetfc", sub_823B2070, 0, L"Resets the frame counter for output filenames back to zero", L"capture", true, 0);
    *(bool*)(p + 0x3c) = false;
    *(bool*)(p + 0x3d) = false;
    g_p82DE26F0 = this;
    *(int*)(p + 0x40) = g_82DE26F4;
    *pFile = g_8306F3E0;
    *pName = std::string("capture");
    *(int*)(p + 0x34) = -1;
    *(float*)(p + 0x30) = g_f82C43080;
    *(int*)(p + 0x28) = 1;
    *(int*)(p + 0x2c) = 1;
    if (g_831A4680 != g_831A4BD8)
        sub_827102D0(p + 0x18, &g_831A4680, 0x8000);
    if (g_831A46A8 != g_831A4BD8)
        sub_827102D0(p + 0x18, &g_831A46A8, 0x8000);
    *(int*)(p + 0x38) = Wrapper_829328B8((int)sub_8292F738(0x90, 0x10));
    if (g_f83077F18 > 0.0001)
    {
        *(float*)(p + 0x30) = g_f83077F18;
        *(bool*)(p + 0x3c) = true;
        *(bool*)(p + 0x3d) = true;
    }
}

// retail 823B1F28
void ConsoleCmd_setcapturetiling_823B1F28(void* pObject, wchar_t* pArgs) // PROVISIONAL name
{
    if (g_p82DE26F0)
    {
        int nX = 0;
        int nY = 0;
        Fun_Runtime::cParser parser;
        parser.InitString(pArgs);
        if (!parser.HaveInt32(&nX))
        {
            nX = 1;
            nY = 1;
        }
        else
        {
            int nSecond = parser.HaveInt32(&nY) ? nY : nX;
            int nFirst = nX;
            if (nFirst < 1)
                nFirst = 1;
            else if (nFirst > 30)
                nFirst = 30;
            if (nSecond < 1)
                nSecond = 1;
            else if (nSecond > 30)
                nSecond = 30;
            nX = nFirst;
            nY = nSecond;
        }
        *(int*)((char*)g_p82DE26F0 + 0x28) = nX;
        *(int*)((char*)g_p82DE26F0 + 0x2c) = nY;
    }
}

// retail 823B2090
void ConsoleCmd_capname_823B2090(void* pObject, wchar_t* pArgs) // PROVISIONAL name
{
    if (g_p82DE26F0)
    {
        Fun_Runtime::cParser parser;
        parser.InitString(pArgs);
        wchar_t aName[100];
        if (parser.HaveString(aName, 100))
            *(std::wstring*)((char*)g_p82DE26F0 + 0x44) = std::wstring(aName);
    }
}

// retail 823B1230: deleting destructor (vtable 820A4228; the CEventHandler base sits at +0x18)
char* cScreenCapture_DeletingDtor_823B1230(char* pThis, unsigned flags)
{
    char* pHandler = pThis + 0x18;
    *(char**)pThis = Vtbl_820A4228;
    *(char**)pHandler = Vtbl_820A425C;
    g_p82DE26F0 = 0;
    void* pRet = sub_827101E0(pHandler, &g_831A46A8);
    sub_827101E0(pRet, &g_831A4680);
    ((std::wstring*)(pThis + 0x60))->~basic_string();
    ((std::wstring*)(pThis + 0x44))->~basic_string();
    *(char**)pHandler = Vtbl_82080E3C;
    *(char**)pThis = Vtbl_82075144;
    sub_8270E458(pThis + 8);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
