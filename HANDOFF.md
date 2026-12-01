# Handoff (2026-11-30, session 21: XDK byte matching, cClass module)
- STATUS: **68/165 MATCH** (was 64). `python -I tools/build.py` (`--update` marks csv). README progress updated.
- Matched: cClass ctor (registry accessors noinline), RecursivelyAddParent (`extern int g_nZero[]`: an array lets
  the byte store alias it, keeping the load after the store), RetClass(unsigned) (const_iterator copy),
  RetClass(const char*) (`nID = pID ? *pID : -1`; cHashTable::find __forceinline, unsigned-char FNV, no node ref).
- cHashTable: iterator ++ __forceinline, begin() caches the bucket head (both needed by OutputClassList).
- Left in cClass: OutputClassList (572 vs 464): retail calls map const_iterator::_Inc (824578F8) out of line
  (2nd caller: erase(first,last) 823853C8 from ~map); our LTCG inlines it. #pragma inline_depth has no effect.
- NEXT: cString::AppendDirSlash, cExplosionEffect (try `g_nZero[]` array trick there too: 82C3E364), near misses.
- `tools/xdk_fake_vs2005.ps1` is still untracked: ask the user before committing it.
