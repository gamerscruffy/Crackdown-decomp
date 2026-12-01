# Handoff (2026-12-01, session 30: XDK byte matching, cString path helpers / cSpew)
- STATUS: **128 matched** (was 122). `python -I tools/build.py`. New: cString::AppendDirSlash, RemoveDirSlash,
  GetPath, cLocalisedString::Load, cSpew::ShowSpewDialog, GameSpewHandler (82320CE8, new src/game/GameSpew.cpp).
- Keys: wstring rfind pinned noinline and its wmemcmp lives in cStringNoLTCG.cpp built /GL- (tools/tuflags.txt), so
  LTCG can't prove rfind pure (callers re-read size after it). cString(const MyBase&) is noinline (82620FC0);
  GetLocalisedPath uses the forced-inline cString(s, InlineCtor). Spew handlers opted out of tools/anchors.txt.
- Still DIFF: Default_SpewHandler (regalloc + frame 0x1920 vs 0x1930), cString(float/uint) (frame 0x80 vs 0x70),
  CreateDir (cross-jumped dtor setup), LockAccessToThreads (load/store order), cParser::Have (needs caller 8239F178).
- -Ob1 on cThread.cpp or cLog.cpp each lose one match (ruled out). NEXT: other functional rows (grep `,functional,`).
