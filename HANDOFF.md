# Handoff (2026-11-30, session 25: XDK byte matching, cSpew module)
- STATUS: **109 matched** (was 105). `python -I tools/build.py`. cSpew: SpewString, AddInclusion, RemoveInclusion, LoadInclusions.
- Blocked (need game-side callers so LTCG folds `this`=G_Spew / constants): RemoveCrashHandler (caller 823238A8),
  ShowSpewDialog + Default_SpewHandler (caller 82320CE8; Default_SpewHandler now 640/648 bytes after pins).
- Pins added: transform(wstring,towlower) + vector<wstring>::_Destroy noinline (cSpew.cpp), ~cLexer, SpewString,
  ShowSpewDialog, ~basic_cStringStream1024 noinline; LexState::Copy and ~cThread __forceinline.
- cParser::HaveString_Inlined/IsString_Inlined: forceinline copies for LoadInclusions only; HaveEOF uses IsEOF().
- LoadInclusions opted out of anchors (specialised on G_Spew). G_Spew init/atexit rows not compared by pediff.
- NEXT: cMemoryBlock or cRandManager functional rows. `tools/xdk_fake_vs2005.ps1` and stray file `105` untracked: ask user.
