# Handoff (2026-12-09, session 123): build green, 5453 MATCH in build (+2), README 5462 matched
- MATCH now: cTeam::RemoveEntity 8216D500, cTeam::RemoveEnemy 8216EEE0 (learning l-3647d92e: cached end, reused iterator, `members` reference, guarded delete).
- AllocateInline pop now re-reads m_pFreeList (`m_pFreeList = *(void**)m_pFreeList`); that's what gives retail's extra `mr`.
- Fixed a real bug: CallMethod "p" args take a cScriptHost** (pass &local), not the pointer. Check other "p" callers when you meet them.
- Scratch tool: work/ourdis.py <mangled-substr> 0xRETAIL [N] [--all] prints ours vs retail side by side (capstone) and marks differing lines.
- New docs/BLOCKED.md lines (S123): AddEnemyWithPosition (cGameBase vslot +0x1C8 unmodeled), cEnemyInfo::SetStatus (g_pHud post 8258D0F0),
  AddEntity (SetTeamSide is on the AI character class), the 4 OnNPC* posters (AI time-budget singleton 82A13D68).
- Team module todos still untriaged: 8216D820, 821714E0 (calls RemoveEnemy), 82171570..82171AA0, 8216A3B0..8216A7F0.
- Use work/runbuild.py, never tools/build.py directly. Don't edit functions.csv while an --update build runs.
