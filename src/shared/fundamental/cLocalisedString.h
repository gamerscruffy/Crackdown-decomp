// z:\rtw\depts\prog\libraries\shared\fundamental\cLocalisedString.h
// Game language selection and the localised string table (game:\Local\<locale>\GameStrings.str).
// Class and file name come from the source path; method names are provisional (no CD1 symbols survive;
// Burn replaced this class with Fun_Runtime::cLocStringManager). Line numbers below are the 2007 Release
// build's assert/new sites.
#ifndef CLOCALISEDSTRING_H
#define CLOCALISEDSTRING_H

#include <vector>
#include "cString.h"
#include "LocString.h"

// Order fixed by GetLanguageCode()'s table. Names are from the locale codes; "eLastLanguage" is the
// prototype's assert text ("(Int)Language<(Int)eLastLanguage"). eLastLanguage doubles as "localised text
// disabled": GetString() then returns the string ID as text.
enum eLanguage
{
    eLanguage_English = 0,           // en-US
    eLanguage_French = 1,            // fr-FR
    eLanguage_Italian = 2,           // it-IT
    eLanguage_German = 3,            // de-DE
    eLanguage_Spanish = 4,           // es-ES
    eLanguage_LatinAmericanSpanish = 5, // es-LA
    eLanguage_Czech = 6,             // cs-CZ
    eLanguage_Polish = 7,            // pl-PL
    eLanguage_Hungarian = 8,         // hu-HU
    eLanguage_Japanese = 9,          // ja-JP
    eLanguage_Korean = 10,           // ko-KR
    eLanguage_TraditionalChinese = 11, // zh-TW
    eLanguage_Test = 12,             // xx-XX
    eLanguage_Slovak = 13,           // sk-SK
    eLanguage_Russian = 14,          // ru-RU
    eLanguage_BrazilianPortuguese = 15, // pt-BR
    eLastLanguage = 16
};

// Memory category of the string table and its vector (0x23; not named yet, see Memory.h).
#define eMem_LocalisedString ((eMemType)0x23)

class cLocalisedString
{
public:
    // Inlined into GetString(unsigned int). Retail builds m_Name and m_IdStrings before storing
    // m_pBlob, so the pointer is assigned in the body.
    explicit cLocalisedString(const wchar_t* pName)
    {
        m_pBlob = 0;
        Load(pName);
    }
    // Inlined into the owners' destructors (e.g. retail 8261AD78, a class holding three of these), which
    // then destroy m_IdStrings and m_Name.
    ~cLocalisedString() { Term(); }

    void Load(const wchar_t* pName);                  // retail 82381C88
    void Term();                                      // retail 82381E38
    const wchar_t* LookupString(unsigned int nID);    // retail 82381FF8

    static void SetLanguage(eLanguage language);      // retail 823819A0 (called by Core.cpp)
    static eLanguage GetAudioLanguage();              // retail 82381A28 (cAudioVocalManager)
    static const wchar_t* GetLanguageCode();          // retail 82381AA8
    static Fun_Runtime::cString GetLocalisedPath();   // retail 82381BD0 (HUD, fonts)
    static const wchar_t* GetString(unsigned int nID); // retail 82381F28 (518 callers)

    static cLocalisedString* ms_pGameStrings;         // retail 835D3C80

private:
    typedef std::vector<Fun_Runtime::cString*, Fun_Runtime::cAllocator<Fun_Runtime::cString*, eMem_LocalisedString> > IdStringVec;

    sLocStringBlob* m_pBlob;      // +0x00
    Fun_Runtime::cString m_Name;  // +0x04 table name, e.g. L"GameStrings"
    IdStringVec m_IdStrings;      // +0x20 L"%d" strings handed out while text is disabled
};                                // size 0x30

extern eLanguage g_Language;     // retail 82BA9C6C, initially eLastLanguage

#endif // CLOCALISEDSTRING_H
