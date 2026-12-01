# Handoff (2026-11-30, session 22: XDK byte matching, cLocalisedString + cString)
- STATUS: **82 matched in functions.csv** (build reports 81: cMutex::TryToLock, marked earlier, matches only on some rebuilds). `python -I tools/build.py`.
- pediff: switch jump-table words now compare by offset from function start (GetAudioLanguage/GetLanguageCode/GetMemTypeName).
- cString.h pins the stock <xstring> _Tidy and basic_string(const T*) noinline for wchar_t+char (retail: 3263 out-of-line _Tidy calls).
  Matched SetLanguage, GetString (__forceinline sCreate ctor), GetLocalisedPath (`cString::MyBase(L"game:\Local\\") + ...`),
  c_strc, both Format (buffer[last]=0), GetParentDir, plus BuildLogfileName, cFile::Open/GetExeDir, cParser ctor.
- Left: Term (retail inlines _Tidy inside `delete pString`, conflicts with the pin), LookupString (retail inlines vector::resize -> _Insert_n),
  cString(float/unsigned) (frame 0x80 vs 0x70: dead allocator temp slot), AppendDirSlash (size load hoisted over rfind), Printf (clear() out of line in retail).
- NEXT: cLocalisedString::Load + LocString readers, or try pinning more STL members (clear, vector::resize forceinline).
- `tools/xdk_fake_vs2005.ps1` still untracked: ask the user before committing it.
