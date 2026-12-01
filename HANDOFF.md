# Handoff (2026-11-30, session 24: XDK byte matching, cFile module)
- STATUS: **105 matched** (was 95). `python -I tools/build.py`. cFile: all matched except CreateDir and DelTree.
- New matches: ReadChar (Burn returns `char`; Burn's Read/ReadUInt8 members inlined), ReadLine, Print (ex-WriteString,
  Burn's name), Printf, CreateDirTree, FindFirstFile, both deleting dtors, cStringc(const char*) 8213BDF8,
  cLexer::ReadSourceFile, cString(const char*).
- Pins: insert(it,ch), vector<cString>::_Destroy, GetParentDir, CreateDir, ReadChar, Print, ~cFileASync noinline.
  cAllocator::deallocate now null-checks (retail does). objdiff_map gained ctor/dtor/FindFirstFileA overrides.
- Loop-body temporaries retail inlines: raw storage + placement new + cString::TidyInLoop/InitInLoop (CreateDirTree).
- Left: CreateDir (4 words, li scheduling before beq); DelTree (code shape right; temp stack slots differ,
  declaration order does not change them).
- NEXT: pick another module (cSpew / cMemoryBlock / cRandManager functional rows).
- `tools/xdk_fake_vs2005.ps1` still untracked: ask the user before committing it.
