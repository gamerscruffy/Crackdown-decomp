# Handoff (2026-12-07, session 110): build green, 5300 matched (tracker), 2782 functional (+2)
- Functional: cTeam::AssignMembersToEnemies 8216FA90 (scratch statics s_AssignedMembers/s_FreeMembers = retail 82BAB0D0/82BAB100, statically initialised in retail), cEnemyInfo::AddDamageFromMemberMemory 8216B208 (new field +0x64 m_fLastHitTime). cVectorip gained range erase + clear().
- HigherAssignmentScore 8216F8A8 is static now; S109 literal-base issue still blocks RetAssignmentScore/CalculateMembersPerEnemy.
- Blocked (docs/BLOCKED.md S110): cEnemyInfo ctor 8216AD88 / SetStatus 8216B380 / AddEnemyWithPosition 8216EA30 (g_pHud message 0x6C post + 0x50-byte team enemy events), cMemberInfo ctor 8216BB80 / dtor 8216BD30 and cTeam 8216D820 (cAiPlayer vslots +0x1C4/+0x1C8 unmodelled).
- Next: cTeam ctor 8216D0D0 (cStringc name, m_nTeamSide, bDestroyWhenEmpty, m_pSideInfo = &ms_pInstance->m_Sets[n]) and dtor 8216D218 (TerminateInstanceTable check, ClearEnemyList, ClearMemberList, ReleaseOwnedVehicle). Moving the dtor means removing the matched legacy DeletingDtor_8216D1B0 in core/DeletingDestructors.cpp, so check the match is kept.
- Note: cTeam +0x1C is dereferenced as a pointer (->+0x64) by 8216AD88/8216B380; header's int m_nTeamSide is likely wrong.
- Helpers: `python -I work/ourdis.py OURVA RETAILVA NWORDS`; `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py ADDR without 0x.
- tsearch's CD2 index is missing ("no trail graph"); use the Grep tool scoped to cd2_decomp.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py.
