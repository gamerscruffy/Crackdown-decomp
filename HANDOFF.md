# Handoff (2026-12-06, session 97): build green, 5275 matched
- S97: new src/shared/ai/cAIMemory.h (cAIMemoryRecord/cAIDamageRecord + cAIMemory<T> bounded std::list); cAiPlayer +0xBC8/+0xBDC/+0xBF0 typed with it; cTeam's Find calls now typed (record->m_fDamage).
- Functional: cAiPlayer::RememberDamage 8214BEB0, RecallDamageCaused 8214BE50, cAIMemory<cAIDamageRecord>::Remember 8217A930 (objdiff_map line added), cTeam::SetLeader 8216E910.
- AI events: new cTeamLeaderChangedEvent.h (CD2 c<Name>Event naming, PROVISIONAL); cAIEvent::operator new -> g_AIEventPool (decl moved into cAIEventManager.h); RetNumQueuedEvents/kMaxQueuedEvents(1500) on cAIEventManager.
- Next: same pattern unblocks cTODDawnEvent/cTODDuskEvent (cTimeOfDay 82566E28/82566F20, vtables 820C98E0/820C98BC) and cTeamEnemyStatusChangedEvent (cEnemyInfo 8216B380, 0x50 bytes, safe ptr at +0x40).
- cAiPlayer: +0xBA0/+0xBB4 users 8214BD48/BDA8/BDF0 and +0xBDC/+0xBF0 users 8214BF30/C080 need names; Remember 8217A688/8217AAE0 need the second record class (docs/BLOCKED.md S97).
- Blocked: IsAnyoneWithinActivityVolume (cActivityManager +0x120 layout conflict), CanReplaceEnemy (821F39E8 prologue-less score fn), cTimeOfDay base chain.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/.
