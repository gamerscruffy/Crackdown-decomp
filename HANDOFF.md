# Handoff (2026-11-30, session 23: XDK byte matching, cLexer module)
- STATUS: **95 matched in functions.csv** (build reports 94; cMutex::TryToLock still flaky). `python -I tools/build.py`.
- cLexer: 11 of 12 matched (all but ReadSourceFile). cString::Printf matched as a side effect of the clear() pin.
- Key technique: retail LTCG inlines append(1,ch)/push_back only at call sites inside loops. They are pinned noinline
  in cString.h; loop sites call modelling-only forceinline copies (cString::AppendCharInLoop / PushBackInLoop,
  cLexer::eatlex_loop). cFile::IsEOF is the same (noinline + IsEOF_Inlined for ReadLine/LocString).
- STL pins added: string clear/_Grow/append/push_back/operator+=, vector<cString> ~vector/clear (cString.h),
  vector<LexState> _Destroy/pop_back/~vector (noinline) and clear/erase/unchecked_copy/_Copy_opt (forceinline) in cLexer.h.
- Compare shape: constant on the LEFT (`L'\n' == c`, `0 != iswdigit(c)`) gives retail's compare-with-register.
- Left: ReadSourceFile (1 extra `mr` before extsb on `(char)ReadChar()`; tried char local, casts).
- NEXT: cFile module (ReadLine, IsEOF, ReadChar, CreateDirTree now have their pins) or LocString readers.
- `tools/xdk_fake_vs2005.ps1` still untracked: ask the user before committing it.
