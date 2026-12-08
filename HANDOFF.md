# Handoff (2026-12-07, session 111): build green, 5300 matched (tracker), 2791 functional (+9)
- Functional: cTeam ctor 8216D0D0 / dtor 8216D218 (legacy DeletingDtor_8216D1B0 stub removed; the compiler's cTeam deleting dtor stays matched via the objdiff_map line), cTeam::RemoveEnemy 8216EEE0, cTeam::RetScriptPosition 8216DE30 (vslot +0x0C: member average, w = 1).
- New cTeamManager.{h,cpp} (ai/Team): cScriptHost + cNetRoleObject at +0x20, std::list<cTeam*> at +0x78, ms_pInstance 82DE238C. Ctor 82171058, deleting dtor 82171130, DeleteTeams 821711F0, CreateTeam 82171288, DestroyTeam 82171310, net slot +0x0C override 82171698 (no .pdata, no csv row).
- New team AI events (aieventmanager): base cTeamEntityEvent (shared dtor 82484658, HasSource 82140458, entity safe pointer at +0x40) + MemberAdded / EnemyAdded / EnemyRemoved / EnemyStatusChanged headers. They unblock the event half of the S110 cEnemyInfo / AddEnemyWithPosition blockers.
- cVectorip has const begin()/end() now.
- Blocked (docs/BLOCKED.md S111): cTeam::AddEntity 8216D2E8 (entity vslot +0xC4, 822B74A8), cTeam OnEvent 82170928 and the OnNPC* helpers 82170190/821702E8/82170410/82170538 (time-budget singleton 82A13D68, 0x60-byte NPC events).
- Next: the cTeamManager script statics not written yet (RetTeamWithName, IsEntityMemberOfAnyTeam, RetNumTeams; exposure 82170E10). Then 82170CD0 / 82170D70 (functors), or a new module.
- Note: cTeam +0x1C is a pointer (822B74A8 stores it at entity +0x114); the header's int m_nTeamSide is still wrong.
- Helpers: `python -I work/ourdis.py OURVA RETAILVA NWORDS`; `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py ADDR without 0x; work/vt.py VA:N dumps vtables.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py, tools/fn.py, tools/tsearch.py.
