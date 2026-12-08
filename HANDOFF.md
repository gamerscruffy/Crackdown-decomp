# Handoff (2026-12-08, session 121): build green, 5441 MATCH (+7), 4 new functional
- MATCH now: cAiTargetInfo::UpdateTargetFacingMeInfo/FacingTarget/Combat/Object/Vehicle, cProximityCheck::Update. Fix: retail posts "state changed" events as two independent ifs (trail learning l-6c580840).
- cAiTargetInfo::UpdateLastKnownTargetInfo is byte-identical but pediff reports 6 false DIFF words (`cmplwi cr6` read as writing r24, dropping the hoisted lis r24). Tool limitation; not editing tools.
- New cNPCEvent.h: base cNPCEvent (cTeamEntityEvent + Vec3 at +0x50, RetScriptPosition 82149170) and cFriendlyFire/cHeardSuspiciousSound/cAttacked/cEnemyDetectedEvent, out-of-line ctors 82140388/498/568/638 in cAIEvent.cpp (functional, 228/192). Position copy moved into derived ctor bodies (fixed vptr stores); remaining diff: register choice (ours r29=pEntity/r30=pos, retail r30/r29) + leftover words. Next: diff these 4.
- cTeam::RemoveEntity/RemoveEnemy: retail inlines the pool allocator (+AllocateNormal fallback) there but not elsewhere; unresolved.
- Still to look at: 82140298 (208-byte ctor), 821C2300 Cache/Ret route binds, Blocked: 8255D010, 82A13D68 (docs/BLOCKED.md); callers of the NPC events need 82A13D68.
- Use work/runbuild.py, never tools/build.py directly. Don't edit functions.csv while an --update build runs.
