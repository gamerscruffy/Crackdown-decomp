# Handoff (2026-12-01, session 35: functional -> matched sweep)
- STATUS: **169 matched**, 37 functional (no change). `python -I tools/build.py`.
- MemoryLimitTerm 261 -> 195 words: loop strings in raw storage (MEM_LOOP_STRING + InitInLoop/TidyInLoop),
  noinline std::operator+(wstring, const wchar_t*) (82211E38), cString::CopyConstructInPlace for fileName,
  MemoryLimitExceeded forceinline. Remaining = stack slots/frame size (0x250 vs 0x290) + regs (DelTree blocker).
- ThreadEntry (1 word): TLS slot offset 0x20 vs ours 4 = link-order of other __declspec(thread) vars; skip.
- Dead ends unchanged: InitString, LockAccessToThreads, OutputString, Allocate, Have, list _Insert, Register.
- NEXT: OutputClassList / LoadLocStringBlob (~cFile inlining), RetCurrentThread, cSpew::RemoveCrashHandler.
- Leftover untracked: src/shared/explosionmanager/ExplosionConsts*.{h,cpp}, tools/xdk_fake_vs2005.ps1, `105` (ask user).
