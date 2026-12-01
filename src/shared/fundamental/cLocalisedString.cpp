// z:\rtw\depts\prog\libraries\shared\fundamental\cLocalisedString.cpp
// Retail 823819A0..82382158. The 2007 Release build keeps the asserts quoted below (Fundamental/ASSERT);
// Final compiles them out.
#include "cLocalisedString.h"
#include "cFile.h"
#include <stdlib.h>

using namespace Fun_Runtime;


eLanguage g_Language = eLastLanguage;           // retail 82BA9C6C (.data)
cLocalisedString* cLocalisedString::ms_pGameStrings; // retail 835D3C80

// retail 823819A0. Falls back to English when the language has no game:\Local\<locale>\ folder.
void cLocalisedString::SetLanguage(eLanguage language)
{
    g_Language = language;
    if (!cFile::DoesFileExist(GetLocalisedPath().c_str()))
        g_Language = eLanguage_English;
}

// retail 82381A28 (leaf, no .pdata). Language of the recorded speech: the languages without their own
// voice-over use English, Slovak uses Czech.
eLanguage cLocalisedString::GetAudioLanguage()
{
    switch (g_Language)
    {
    case eLanguage_English:
    case eLanguage_French:
    case eLanguage_Italian:
    case eLanguage_German:
    case eLanguage_Spanish:
    case eLanguage_LatinAmericanSpanish:
    case eLanguage_Czech:
    case eLanguage_Polish:
    case eLanguage_Hungarian:
    case eLanguage_Japanese:
        return g_Language;
    case eLanguage_Korean:
    case eLanguage_TraditionalChinese:
    case eLanguage_Test:
    case eLanguage_Russian:
    case eLanguage_BrazilianPortuguese:
        return eLanguage_English;
    case eLanguage_Slovak:
        return eLanguage_Czech;
    default:
        ASSERT(false); // 2007 Release line 107
        return eLastLanguage;
    }
}

// retail 82381AA8 (leaf, no .pdata)
const wchar_t* cLocalisedString::GetLanguageCode()
{
    switch (g_Language)
    {
    case eLanguage_French:               return L"fr-FR";
    case eLanguage_Italian:              return L"it-IT";
    case eLanguage_German:               return L"de-DE";
    case eLanguage_Spanish:              return L"es-ES";
    case eLanguage_LatinAmericanSpanish: return L"es-LA";
    case eLanguage_Czech:                return L"cs-CZ";
    case eLanguage_Polish:               return L"pl-PL";
    case eLanguage_Hungarian:            return L"hu-HU";
    case eLanguage_Japanese:             return L"ja-JP";
    case eLanguage_Korean:               return L"ko-KR";
    case eLanguage_TraditionalChinese:   return L"zh-TW";
    case eLanguage_Test:                 return L"xx-XX";
    case eLanguage_Slovak:               return L"sk-SK";
    case eLanguage_Russian:              return L"ru-RU";
    case eLanguage_BrazilianPortuguese:  return L"pt-BR";
    case eLanguage_English:              return L"en-US";
    default:
        ASSERT(false); // 2007 Release line 134
        return L"en-US"; // retail's jump table sends English here too (tail-merged)
    }
}

// retail 82381BD0. The 2007 Release build takes a data-file index here (assert "nDir<GetDataFileCount()",
// line 146); retail has no such parameter. The left operand is a plain basic_string temporary (retail
// 8213BF98), so the operator+ chain is evaluated right to left (GetLanguageCode first).
cString cLocalisedString::GetLocalisedPath()
{
    return cString(cString::MyBase(L"game:\\Local\\") + GetLanguageCode() + L"\\", cString::InlineCtor);
}

// retail 82381C88. Frees the current table, then (unless pName is 0 or text is disabled) loads
// game:\Local\<locale>\<pName>.str. Note m_Name keeps the old name when only freeing.
void cLocalisedString::Load(const wchar_t* pName)
{
    sLocStringBlob* pBlob = m_pBlob;
    if (pBlob != 0)
    {
        // The deletes and FunFree are inlined here (cMemoryBlock + Deallocate each).
        delete pBlob->m_pHeader;
        delete[] pBlob->m_aStringIndex;
        delete[] pBlob->m_pStringData;
        FunFree(pBlob, eMemCtorType_None, __FILE__, __LINE__);
        m_pBlob = 0;
    }

    if (pName != 0 && g_Language != eLastLanguage)
    {
        cString path(GetLocalisedPath() + pName + L".str");
        m_pBlob = LoadLocStringBlob(path.c_strc().c_str());
        m_Name = cString(pName);
    }
}

// retail 82381E38. Deletes the ID strings back to front, then frees the table. The vector's storage and
// m_Name are left to the (inlined) member destructors.
void cLocalisedString::Term()
{
    while (m_IdStrings.size() != 0)
    {
        cString* pString = m_IdStrings.back();
        // Source: delete pString. Retail inlines the destructor (loop body; see cString::TidyInLoop) and
        // operator delete with their cMemoryBlocks in separate stack slots; calling operator delete here
        // lets our build share one slot, so its body is written out.
        if (pString != 0)
        {
            pString->TidyInLoop();
            cMemoryBlock block(pString, eMemCtorType_New);
            block.Deallocate();
        }
        m_IdStrings.pop_back();
    }
    Load(0);
}

// retail 82381F28 (518 callers). Creates the game string table on first use (guard bit 0 of 835D4854).
const wchar_t* cLocalisedString::GetString(unsigned int nID)
{
    static struct sCreate
    {
        __forceinline sCreate() { ms_pGameStrings = new (eMem_System, __FILE__, 218) cLocalisedString(L"GameStrings"); }
    } s_Create;

    return ms_pGameStrings->LookupString(nID);
}

// retail 82381FF8. Only called on ms_pGameStrings, and retail reads that global instead of `this`
// (this is spilled but never used); kept that way.
// The 2007 Release build asserts "Attempt to get localised string before language is set" (line 266).
const wchar_t* cLocalisedString::LookupString(unsigned int nID)
{
    cLocalisedString* pStrings = ms_pGameStrings;

    if (g_Language == eLastLanguage)
    {
        // Text disabled: hand out the ID itself, one cached string per ID.
        if (nID >= pStrings->m_IdStrings.size())
            pStrings->m_IdStrings.resize(nID + 1); // retail 82383E60 = vector::_Insert_n
        if (pStrings->m_IdStrings[nID] == 0)
            pStrings->m_IdStrings[nID] = new (eMem_Default, __FILE__, 232) cString(cString::Format(L"%d", nID));
        return pStrings->m_IdStrings[nID]->c_str();
    }

    sLocStringBlob* pBlob = pStrings->m_pBlob;
    if (pBlob != 0)
    {
        const sLocStringEntry* pEntry = (const sLocStringEntry*)bsearch( // retail 82ABA548
            (const void*)nID, pBlob->m_aStringIndex, pBlob->m_pHeader->m_uNumberOfEntries,
            sizeof(sLocStringEntry), CompareLocStringEntry);
        if (pEntry != 0)
            return pBlob->m_pStringData + pEntry->m_dwOffset;
    }
    return L""; // retail 82065E90
}
