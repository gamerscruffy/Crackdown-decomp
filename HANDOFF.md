# Handoff (2026-12-07, session 107): build green, 5296 matched (+5)
- cAIEventManager (raw offsets; RuffKing field names in header comment): MATCH Unsubscribe 821E5F20, SetCurrentSubscription 821E5FB8, SetCurrentEvent 821E6020, RemoveEvent 821E6800.
- Functional: AddSubscription 821E65F8 (retail inlines Allocate + !empty() guard), manager Subscribe 821E5EB0 (ours inlines Allocate), cTeam::CanAddEnemy 82170068 (296/296; retail reads +0x114 as signed int, single shared return-false exit).
- cSmallBlockAllocator::Free now __declspec(noinline) (no regressions). cAIEventSubscription +0x38 = m_pNextLinked; g_IntVectors = per-event-type child types (decl in cAIEvent.h). cTeam::m_pSideInfo typed sAITargetingScalarSet*.
- Blocked (docs/BLOCKED.md): ~cAIEventManager, ProcessSubscription/Update, cAIEvent::RetDebugString family, AI time-budget singleton 82A13D68 (gates OnNPC* callbacks).
- Use `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py takes ADDR without 0x; never reg while a --update build runs.
- Next: finish CanAddEnemy match; CanReplaceEnemy 8216FF58; Allocate inlining for AddSubscription/Subscribe.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py.
