// z:\rtw\depts\prog\libraries\shared\xuifrontend\screen\root\xuife_s_r_cpause.cpp (part)
// Owner evidence: source_paths.txt lists xuife_s_r_cpause.cpp; the button names below (Resume/Quit) are the pause menu's.
#include <string>

// retail 8262EC10 - PROVISIONAL name: maps a pause-menu button index (0-5) to its XUI element name; empty for other indices.
std::wstring XUIFE_S_R_cPause_GetButtonName_8262EC10(void* pThis, int nButton)
{
    std::wstring sName;
    switch (nButton)
    {
    case 0: sName = L"ButtonResume"; break;
    case 1: sName = L"ButtonDossiers"; break;
    case 2: sName = L"ButtonOptions"; break;
    case 3: sName = L"ButtonCityMap"; break;
    case 4: sName = L"ButtonCoop"; break;
    case 5: sName = L"ButtonQuit"; break;
    default: break;
    }
    return sName;
}
