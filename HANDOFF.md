# Handoff (2026-12-06, session 94 done): build green, 5272 matched
- S93: cCharacterEntityIF.h / cMission.h (user-approved FILLER arrays), SetMission MATCH, SpawnNPC* family, cExposeObject.h.
- S94: ExposeSetTableNumber 82564F98 now 3 words off (subi r4/r5/r6 order only; signature (owner, L, key, len, float LAST); ExposeHelper.cpp defines USE_FLOAT like tuflags lua). 27 enum exposers (cExposedEnum_<enum>, PROVISIONAL) in owner class files by address range, all functional (retail pools float consts behind r29: layout-dependent, not source-fixable).
- Generators: work/genenum.py + work/emitenum.py (vtable triplets in work/trip.txt; peek.py reads rdata only, use tools/ppcdis for code).
- Unplaced enums (owner unknown): 8219AEF8 eDoorSelection, 821A1A50 eEndBehaviour, 821ABE58 eTrafficInternalStates, 821E75E8/7720/7778 eDamage*, 82264830 etAudioEvents; 821AA1F0/821FC228 getter has no name.
- S95 triage: cGlassWall::StaticCreateClass registered functional (20 words, generated style differs from retail's inline g_pClass store). Named todos left are MakeNews, cTeam (need helper 82155BB8), CRT bsearch/_onexit (library, loose). 82565B88 = cTimeOfDay ctor (big, map member): next candidate.
- Blockers: docs/BLOCKED.md (82141EA8, 821424D0, profile MakeNews, audio 8270xxxx container).
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/.
