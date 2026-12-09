# HANDOFF (S124)
- Build green: 5470 MATCH in build_s124d (tracker 5479 matched, 2764 functional).
- Done: cTeamManager::RemoveEnemyFromAllTeams/Update, cTeam::IsEntityMemberOfTeam MATCH; cTeam::AddEnemyWithPosition functional (1296/1196 B: frame 0x140 vs 0x130, extra local); cGameBase vslots +0x10C..+0x1C4 placeholders + RetTeam at +0x1C8.
- Near-miss sweep: 13 one-word DIFFs fixed (mostly signed cmpwi vs retail cmplwi -> cast to unsigned/pointer). Tool: `python work/onediff.py > work/onediff.txt` lists every 1-word diff in one pass (ours/retail words).
- Remaining 1-word diffs: 93 are addi (opcode 14) mostly in 82AF.. static initialisers; 4 opcode-31 cases; FlagBit30Then (extrwi vs mask) resisted bitfield/shift tricks.
- Next: AddEnemyWithPosition diff (try reading count via RetNumberOfEnemies(), drop Vec3 temp); 82170928 cTeam OnEvent still blocked (BLOCKED.md S111); review remaining onediff.txt classes.
