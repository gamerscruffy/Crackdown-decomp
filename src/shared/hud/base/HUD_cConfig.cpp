// z:\rtw\depts\prog\libraries\shared\hud\Base/HUD_cConfig.cpp (part)
#include <map>
#include <string>
#include "fundamental/Memory.h"

extern void* sub_823D7018(void* pMem, const std::wstring& file); // retail 823D7018: config file constructor

class HUD_cConfig
{
public:
    void* GetFile_823D8168(const std::wstring& file); // PROVISIONAL name

    std::map<std::wstring, void*> m_Files;
};

// retail 823D8168
void* HUD_cConfig::GetFile_823D8168(const std::wstring& file)
{
    std::map<std::wstring, void*>::iterator it = m_Files.find(file);
    if (it != m_Files.end())
        return it->second;
    void* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cConfig.cpp", 0x161) char[0x44];
    void* pFile = pMem ? sub_823D7018(pMem, file) : 0;
    m_Files.insert(std::map<std::wstring, void*>::value_type(file, pFile));
    return pFile;
}

extern void sub_82186880(std::wstring& s);                 // retail 82186880: normalises a config key in place

// PROVISIONAL names: typed values read from a config file (GetType slot 0 returns 1..4).
class cConfigValue
{
public:
    virtual int GetType() = 0;
};

#define CONFIG_VALUE(Name, Type, Ctor, Size, Init)                                                          \
    extern void* Ctor(void* pMem, const void* pSource);                                                     \
    class Name : public cConfigValue                                                                        \
    {                                                                                                       \
    public:                                                                                                 \
        Name() { Init }                                                                                     \
        virtual int GetType() { return Type; }                                                              \
        char m_Data[Size - 4];                                                                              \
    };

CONFIG_VALUE(cConfigInt, 1, HUDConfigInt_Construct_823D7AB8, 0x8, *(int*)&m_Data[0] = 0;)
CONFIG_VALUE(cConfigFloat, 2, HUDConfigFloat_Construct_823D7BE0, 0x8, *(float*)&m_Data[0] = 0.0f;)
CONFIG_VALUE(cConfigVector2, 3, HUDConfigVector2_Construct_823D7D00, 0xc, *(float*)&m_Data[0] = 0.0f; *(float*)&m_Data[4] = 0.0f;)
CONFIG_VALUE(cConfigVector3, 4, HUDConfigVector3_Construct_823D7EC8, 0x10, *(float*)&m_Data[0] = 0.0f; *(float*)&m_Data[4] = 0.0f; *(float*)&m_Data[8] = 0.0f;)

class cConfigString : public cConfigValue // PROVISIONAL name: type 0, holds the raw text (vtable 820A7B24)
{
public:
    cConfigString() {}
    cConfigString(const std::wstring& value) { m_Value = value; }
    virtual int GetType() { return 0; }
    std::wstring m_Value;
};

class HUD_cConfigFile // PROVISIONAL name: one loaded config file
{
public:
    cConfigValue* GetString_82404E18(const std::wstring& name);
    cConfigValue* GetInt_82405058(const std::wstring& name);
    cConfigValue* GetFloat_82405268(const std::wstring& name);
    cConfigValue* GetVector2_82405478(const std::wstring& name);
    cConfigValue* GetVector3_82405690(const std::wstring& name);

    std::map<std::wstring, std::wstring> m_Unparsed;        // entries not yet converted
    std::map<std::wstring, cConfigValue*> m_Values;
};

#define CONFIG_GETTER(Method, Cls, Type, Ctor, Size)                                                        \
cConfigValue* HUD_cConfigFile::Method(const std::wstring& name)                                             \
{                                                                                                           \
    std::wstring key(name);                                                                                 \
    sub_82186880(key);                                                                                      \
    static cConfigValue* s_pDefault = new((eMemType)0x33, HUD_CONFIG_FILE, 0xc3) Cls;                       \
    std::map<std::wstring, cConfigValue*>::iterator itValue = m_Values.find(key);                           \
    if (itValue != m_Values.end())                                                                          \
        return itValue->second->GetType() == Type ? itValue->second : s_pDefault;                           \
    std::map<std::wstring, std::wstring>::iterator itEntry = m_Unparsed.find(key);                                 \
    if (itEntry == m_Unparsed.end())                                                                        \
        return s_pDefault;                                                                                  \
    void* pMem = new((eMemType)0x33, HUD_CONFIG_FILE, 0xdf) char[Size];                                     \
    cConfigValue* pValue = pMem ? (cConfigValue*)Ctor(pMem, &itEntry->second) : 0;                          \
    m_Unparsed.erase(itEntry);                                                                              \
    m_Values.insert(std::map<std::wstring, cConfigValue*>::value_type(key, pValue));                        \
    return pValue;                                                                                          \
}

#define HUD_CONFIG_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cConfig.cpp"

// retail 82404E18
cConfigValue* HUD_cConfigFile::GetString_82404E18(const std::wstring& name)
{
    std::wstring key(name);
    sub_82186880(key);
    static cConfigValue* s_pDefault = new((eMemType)0x33, HUD_CONFIG_FILE, 0xc3) cConfigString;
    std::map<std::wstring, cConfigValue*>::iterator itValue = m_Values.find(key);
    if (itValue != m_Values.end())
        return itValue->second->GetType() == 0 ? itValue->second : s_pDefault;
    std::map<std::wstring, std::wstring>::iterator itEntry = m_Unparsed.find(key);
    if (itEntry == m_Unparsed.end())
        return s_pDefault;
    cConfigValue* pValue = new((eMemType)0x33, HUD_CONFIG_FILE, 0xdf) cConfigString(itEntry->second);
    m_Unparsed.erase(itEntry);
    m_Values.insert(std::map<std::wstring, cConfigValue*>::value_type(key, pValue));
    return pValue;
}

// retail 82405058, 82405268, 82405478, 82405690
CONFIG_GETTER(GetInt_82405058, cConfigInt, 1, HUDConfigInt_Construct_823D7AB8, 0x8)
CONFIG_GETTER(GetFloat_82405268, cConfigFloat, 2, HUDConfigFloat_Construct_823D7BE0, 0x8)
CONFIG_GETTER(GetVector2_82405478, cConfigVector2, 3, HUDConfigVector2_Construct_823D7D00, 0xc)
CONFIG_GETTER(GetVector3_82405690, cConfigVector3, 4, HUDConfigVector3_Construct_823D7EC8, 0x10)

extern signed char sub_8237A630(void* pFile); // cFile::ReadChar, retail 8237A630

// retail 823D7870 (PROVISIONAL name): next character of the config text; reads from the in-memory buffer (+0x38/+0x3C/+0x40) when loaded, else from the cFile at +0x18; a pushed-back flag at +0x24 re-returns the last character
short HUDConfigFile_NextChar_823D7870(char* pThis)
{
    if (pThis[0x24] == 0)
    {
        if (*(unsigned*)(pThis + 0x38) == 0)
        {
            *(short*)(pThis + 0x26) = (short)sub_8237A630(pThis + 0x18);
        }
        else
        {
            unsigned nPos = *(unsigned*)(pThis + 0x3C);
            if (nPos >= *(unsigned*)(pThis + 0x40))
                *(short*)(pThis + 0x26) = (short)0xFFFF;
            else
            {
                char c = *(char*)(nPos + *(int*)(pThis + 0x38));
                *(unsigned*)(pThis + 0x3C) = nPos + 1;
                *(short*)(pThis + 0x26) = (short)c;
            }
        }
    }
    else
        pThis[0x24] = 0;
    return *(short*)(pThis + 0x26);
}

#include <wchar.h>
extern void sub_821E2BB0(void* pString); // trims a std::wstring in place
extern const wchar_t* sub_82186EA0(std::wstring& s); // begin pointer of a wstring

extern int g_vtbl_820A7B2C[];

// retail 823D7AB8 (PROVISIONAL name): config integer constructor, parses the entry text (base 0) into +4.
void* HUDConfigInt_Construct_823D7AB8(void* pMem, const void* pSrc)
{
    char* pThis = (char*)pMem;
    const std::wstring* pSource = (const std::wstring*)pSrc;
    *(int**)pThis = g_vtbl_820A7B2C;
    std::wstring sText;
    sText.assign(*pSource, 0, std::wstring::npos);
    sub_821E2BB0(&sText);
    wchar_t* pEnd;
    *(int*)(pThis + 4) = wcstol(sText.c_str(), &pEnd, 0);
    const wchar_t* pBegin = sub_82186EA0(sText);
    while ((unsigned)(pEnd - pBegin) < sText.size() && *pEnd != 0 &&
           (*pEnd == L' ' || *pEnd == L'\t' || *pEnd == L'\n' || *pEnd == L'\r'))
        pEnd++;
    return pThis;
}

extern int g_vtbl_820A7B34[];

// retail 823D7BE0 (PROVISIONAL name): config float constructor, parses the entry text into +4.
void* HUDConfigFloat_Construct_823D7BE0(void* pMem, const void* pSrc)
{
    char* pThis = (char*)pMem;
    const std::wstring* pSource = (const std::wstring*)pSrc;
    *(int**)pThis = g_vtbl_820A7B34;
    std::wstring sText;
    sText.assign(*pSource, 0, std::wstring::npos);
    sub_821E2BB0(&sText);
    wchar_t* pEnd;
    *(float*)(pThis + 4) = (float)wcstod(sText.c_str(), &pEnd);
    const wchar_t* pBegin = sub_82186EA0(sText);
    while ((unsigned)(pEnd - pBegin) < sText.size() && *pEnd != 0 &&
           (*pEnd == L' ' || *pEnd == L'\t' || *pEnd == L'\n' || *pEnd == L'\r'))
        pEnd++;
    return pThis;
}

extern int g_vtbl_820A7B3C[];
extern float g_f820722DC;

// retail 823D7D00 (PROVISIONAL name): config vector2 constructor, "x,y" -> floats at +4/+8 (0 when there is no comma).
void* HUDConfigVector2_Construct_823D7D00(void* pMem, const void* pSrc)
{
    char* pThis = (char*)pMem;
    const std::wstring* pSource = (const std::wstring*)pSrc;
    *(int**)pThis = g_vtbl_820A7B3C;
    std::wstring::size_type nComma = pSource->find(L',');
    if (nComma == std::wstring::npos)
    {
        *(float*)(pThis + 4) = g_f820722DC;
        *(float*)(pThis + 8) = g_f820722DC;
        return pThis;
    }
    std::wstring sX(*pSource, 0, nComma);
    std::wstring sY(*pSource, nComma + 1, std::wstring::npos);
    char aTmp[8];
    *(float*)(pThis + 4) = *(float*)((char*)HUDConfigFloat_Construct_823D7BE0(aTmp, &sX) + 4);
    *(float*)(pThis + 8) = *(float*)((char*)HUDConfigFloat_Construct_823D7BE0(aTmp, &sY) + 4);
    return pThis;
}

extern int g_vtbl_820A7B44[];

// retail 823D7EC8 (PROVISIONAL name): config vector3 constructor, "x,y,z" -> floats at +4/+8/+0xC (0 when two commas are missing).
void* HUDConfigVector3_Construct_823D7EC8(void* pMem, const void* pSrc)
{
    char* pThis = (char*)pMem;
    const std::wstring* pSource = (const std::wstring*)pSrc;
    *(int**)pThis = g_vtbl_820A7B44;
    std::wstring::size_type nFirst = pSource->find(L',');
    std::wstring::size_type nSecond = nFirst == std::wstring::npos ? nFirst : pSource->find(L',', nFirst + 1);
    if (nFirst == std::wstring::npos || nSecond == std::wstring::npos)
    {
        *(float*)(pThis + 4) = g_f820722DC;
        *(float*)(pThis + 8) = g_f820722DC;
        *(float*)(pThis + 0xC) = g_f820722DC;
        return pThis;
    }
    std::wstring sX(*pSource, 0, nFirst);
    std::wstring sY(*pSource, nFirst + 1, nSecond - nFirst - 1);
    std::wstring sZ(*pSource, nSecond + 1, std::wstring::npos);
    char aTmp[8];
    *(float*)(pThis + 4) = *(float*)((char*)HUDConfigFloat_Construct_823D7BE0(aTmp, &sX) + 4);
    *(float*)(pThis + 8) = *(float*)((char*)HUDConfigFloat_Construct_823D7BE0(aTmp, &sY) + 4);
    *(float*)(pThis + 0xC) = *(float*)((char*)HUDConfigFloat_Construct_823D7BE0(aTmp, &sZ) + 4);
    return pThis;
}

// retail 823D2920: HUD_cConfig vtable 820A7B24 slot 191 (PROVISIONAL name): the table at +0x120 and its dimensions.
char* HUD_cConfig_Slot191_823D2920(char* pThis, int* pColumns, int* pRows)
{
    *pColumns = 6;
    *pRows = 2;
    return pThis + 0x120;
}

extern char* g_p82D07F9C;   // retail 82D07F9C

// retail 823D19A8: HUD_cConfig vtable 820A7B24 slot 98 (PROVISIONAL name): pushes the four words at +0x68 and flags them.
void HUD_cConfig_Slot98_823D19A8(const char* pThis)
{
    char* pDevice = g_p82D07F9C;
    *(int*)(pDevice + 0x1700) = *(const int*)(pThis + 0x68);
    *(int*)(pDevice + 0x1704) = *(const int*)(pThis + 0x6C);
    *(int*)(pDevice + 0x1708) = *(const int*)(pThis + 0x70);
    *(int*)(pDevice + 0x170C) = *(const int*)(pThis + 0x74);
    *(unsigned __int64*)(pDevice + 8) |= 0x8000000000000000ui64;
}
