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

CONFIG_VALUE(cConfigInt, 1, sub_823D7AB8, 0x8, *(int*)&m_Data[0] = 0;)
CONFIG_VALUE(cConfigFloat, 2, sub_823D7BE0, 0x8, *(float*)&m_Data[0] = 0.0f;)
CONFIG_VALUE(cConfigVector2, 3, sub_823D7D00, 0xc, *(float*)&m_Data[0] = 0.0f; *(float*)&m_Data[4] = 0.0f;)
CONFIG_VALUE(cConfigVector3, 4, sub_823D7EC8, 0x10, *(float*)&m_Data[0] = 0.0f; *(float*)&m_Data[4] = 0.0f; *(float*)&m_Data[8] = 0.0f;)

class HUD_cConfigFile // PROVISIONAL name: one loaded config file
{
public:
    cConfigValue* GetInt_82405058(const std::wstring& name);
    cConfigValue* GetFloat_82405268(const std::wstring& name);
    cConfigValue* GetVector2_82405478(const std::wstring& name);
    cConfigValue* GetVector3_82405690(const std::wstring& name);

    std::map<std::wstring, void*> m_Unparsed;               // entries not yet converted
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
    std::map<std::wstring, void*>::iterator itEntry = m_Unparsed.find(key);                                 \
    if (itEntry == m_Unparsed.end())                                                                        \
        return s_pDefault;                                                                                  \
    void* pMem = new((eMemType)0x33, HUD_CONFIG_FILE, 0xdf) char[Size];                                     \
    cConfigValue* pValue = pMem ? (cConfigValue*)Ctor(pMem, &itEntry->second) : 0;                          \
    m_Unparsed.erase(itEntry);                                                                              \
    m_Values.insert(std::map<std::wstring, cConfigValue*>::value_type(key, pValue));                        \
    return pValue;                                                                                          \
}

#define HUD_CONFIG_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cConfig.cpp"

// retail 82405058, 82405268, 82405478, 82405690
CONFIG_GETTER(GetInt_82405058, cConfigInt, 1, sub_823D7AB8, 0x8)
CONFIG_GETTER(GetFloat_82405268, cConfigFloat, 2, sub_823D7BE0, 0x8)
CONFIG_GETTER(GetVector2_82405478, cConfigVector2, 3, sub_823D7D00, 0xc)
CONFIG_GETTER(GetVector3_82405690, cConfigVector3, 4, sub_823D7EC8, 0x10)

extern signed char sub_8237A630(void* pFile); // cFile::ReadChar, retail 8237A630

// retail 823D7870 (PROVISIONAL name): next character of the config text; reads from the in-memory buffer (+0x38/+0x3C/+0x40) when loaded, else from the cFile at +0x18; a pushed-back flag at +0x24 re-returns the last character
short HUDConfigFile_NextChar_823D7870(char* pThis)
{
    if (pThis[0x24] == 0)
    {
        if (*(int*)(pThis + 0x38) == 0)
        {
            *(short*)(pThis + 0x26) = (short)sub_8237A630(pThis + 0x18);
        }
        else
        {
            unsigned nPos = *(unsigned*)(pThis + 0x3C);
            if (nPos < *(unsigned*)(pThis + 0x40))
            {
                char c = *(char*)(nPos + *(int*)(pThis + 0x38));
                *(unsigned*)(pThis + 0x3C) = nPos + 1;
                *(short*)(pThis + 0x26) = (short)c;
            }
            else
                *(short*)(pThis + 0x26) = (short)0xFFFF;
        }
    }
    else
        pThis[0x24] = 0;
    return *(short*)(pThis + 0x26);
}
