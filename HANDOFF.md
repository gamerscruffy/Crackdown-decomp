# HANDOFF (S129c)
- Build green: see `work/build_s129c.log` (5494 MATCH, +1: cGameBase::RefreshClumpGraphics 823962F0, name PROVISIONAL, loop must be unrolled); SetOwner 82399B58 now full body (396/400 bytes, stays functional); AddChild is __forceinline in cNonGameBase.cpp.
- Near miss shared by SetOwner and Virtual_38 (8239AA98, 180/184): retail has an extra `clrlwi r11,r11,24` after `cntlzw/extrwi/xori` (a bool from `ptr != 0`). Tried: ?: true:false, !!, (bool) cast, !(==0), ==true, inline member HasNetInfo(): none emit it. Likely a bool-returning out-of-line helper inlined via LTCG; find it before retrying.
- XUIFE_cGameDynamicEntity now derives cGameBase (size 0x1E0, m_pClump2 +0x1C4); TermClump 826141A0 functional only (160/136: ours caches m_pClump in r30, retail reloads). Rest of XUIFE_G_cGameWorld.cpp blocked, see BLOCKED.md. Build green 5494 (`work/build_s129d.log`).
- Blocked: Spawn 8239A748 (BLOCKED.md); 8239A070 no name evidence.
- WATCH OUT: `python -I tools/build.py` broken; use `python work/runbuild.py` (full build ~2+ min, run in background; `--fn X --diff` also ~100s). Never grep -r orig/pdb_refs (hangs).
- Next todo: pick a different module (todo.py on another range); the XUIFE range 82612000-82614800 is mostly unmodelled singleton/string members.
