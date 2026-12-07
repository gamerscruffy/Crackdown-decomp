# Handoff (2026-12-07, session 105): build green, 5284 matched (+3 interesting objects)
- S105 cDynamicInterestingObject (0x60) header: ctor 821FD4D0 MATCH (ID via inline cAIInterestingObjectManager::NewDynamicID), IsInRange 821FD9C8 MATCH (+0x18, <=), RetScriptTypeRegistration/dtor/script getters declared+defined (no .pdata).
- S105 cStaticInterestingObject now derives cInterestingObject (RWS bases +0x40/+0x58 not declared); IsInRange 821FD1C0 MATCH (strict <, via RetScriptPosition). cInterestingObject has pure virtual IsInRange at +0x18.
- New cAIInterestingObjectManager.h/.cpp: only ms_pInstance (82DE23BC) + counters +0x23C/+0x23E; rest blocked (docs/BLOCKED.md S105).
- Learnings added: range-test bool shape; inline accessor keeps load order. Both uncommitted in .trail/learnings/.
- build.py breaks: tools/dis.py shadows stdlib `dis`. Use `python -I work/runbuild.py --all --update` / `--fn X --diff`.
- Scanned and blocked: 821FDB00-82220000 is missions (need cBaseMission base name), cFunctorFactory thunks, and cAnimationProfile (needs cMap at +0x28 via 82248B30; CD2 layout differs, 0x108 vs 0x5C).
- Next: name the 0x3C event-subscription record (8255D0B0 / ctor 821E69E0) to unblock cTeam 821706E0 and 3 other callers; else model cBaseMission base. Most remaining todo clusters need a larger modelling step (cMap, cFunctorFactory, mission base).
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py.
