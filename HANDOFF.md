# Handoff (2026-12-09, session 122): build green, 5451 MATCH in build (+3), README 5460 matched
- MATCH now: cSoundEvent ctor 82140718 (noinline: out of line in retail), cPainVocalEvent ctor 821407C8 + deleting dtor 821408A0 (new cSoundEvent.h / cPainVocalEvent.h, CD2 slot order).
- Team entity events now own m_pEntity/HasSource (no cTeamEntityEvent base; that header is unused). New cSmallBlockAllocator::AllocateInline (PROVISIONAL) = retail's inlined pool pop + AllocateNormalForced fallback (learning l-8fb35daa).
- cTeam::RemoveEntity 8216D500 now 660/676 (was 536): left = retail hoists m_Members end into a register for the search loop and has a 0x110 frame (ours 0xF0). RemoveEnemy 8216EEE0 uses the same changes; diff it next.
- AddEnemyWithPosition 8216EA30 (todo) uses AllocateInline too.
- Blocked: cGrenadeSoundEvent ctor 823581C8 (type 22, vtable 8209B7B4) has no real owner file in the weapon module; AIE_TARGETED (vtable 8207C188, poster 82154A00) and cVocalEvent (8207C330, poster 82155110) are inlined in the unmodeled AI character class.
- Use work/runbuild.py, never tools/build.py directly. Don't edit functions.csv while an --update build runs.
