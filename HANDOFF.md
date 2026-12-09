# HANDOFF
Status: 5647 MATCH (work/s145.log). Added this session: Horn, Portals, ExplosivesSkill, SixWheeler, EightWheeler, ParticleEffectResourceHolder MakeNews.
Recipe (.trail/learnings 2026-12-09, uncommitted): hold early-loaded float in a local, make tail stores `volatile` in retail order.
Near-misses: cSpinningProp 9 (use g_af82C62BB8[5], f0 local), cTransformingTruck 2w (stb before mr r3 unfixable so far), cAIAnimEventProfile 7, cAudioControlValueProfile 10, cAmbientVFX 16, cAudioPropProfile 15, cMovingPlatform 19, XUIFE_cGameDynamicEntity 20, cWaterProfile 22, cExplosionLevelInfo 23.
Skipped: ThreadEntry (needs TLS +4..+0x1f owners), cBillboard, cTrafficSpawnPoint.
Run builds via `python -I work/runbuild.py` (not tools/build.py). Nothing committed; README progress not updated.
Finding: AI::Spawn/SpawnNPC/SpawnNPCWithScript/VecToYaw/CharacterPosDist (Vec3 by value) all mismatch ABI-wise: retail passes Vec3 in GPRs (homes r5/r6 to 0xd0/0xd8, next arg lands in r8); ours passes a pointer. Fix Vec3's by-value ABI (POD-like) to unlock the family; const Vec3& alone gave SpawnNPC 57->49 but breaks nothing else.
