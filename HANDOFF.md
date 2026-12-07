# Handoff (2026-12-06, session 99): build green, 5275 matched (build), csv 5276 matched / 2748 functional
- S99 cAiTargetInfo: real Update 821EDFD0 (matched), UpdateLastKnownTargetInfo 821EE1A0 (was "Update"; Reveal calls it), UpdateTargetFacingMeInfo/FacingTarget/Combat/Object/Vehicle 821EE618..821EEAB0, UpdateLeanOverWallInfo 821EFC28 (functional). Slot +0x54 renamed UpdateTargetVisibilityInfo (RuffKing).
- 17 new cAIEvent subclass headers in src/shared/ai/aieventmanager/ (cTarget*/c*Target*/c*LeanOverWall*Event, PROVISIONAL names from AIE_* enum; same pattern as cTeamLeaderChangedEvent).
- cAiTargetStack: vector<cAiTargetInfo*> at +0x24 modelled; new cAiTargetStack.cpp with FindTargetInfo 821F2BB8 (PROVISIONAL name).
- Updaters diff only by operator new inlining (same as cTeam::SetLeader).
- Next: name helpers 82186568/821F4E18 -> CalcFacingTargetInfo 821EFDC0; profiler/time-slice trio 82A13D68/82178CA8/82A13468 (unblocks UpdateTargetVisibilityInfo + fire/weapon updaters); cMemberInfo stack helpers (see BLOCKED S99).
- Blocked: docs/BLOCKED.md S99 entries (and S98).
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/.
