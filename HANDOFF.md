# HANDOFF
Status (S154): 5884 matched. cAiManager RetAiPlayerByName/RetNumLivingNPCs matched; cExplosionManager InitiateExplosion(FromInfo) functional.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: 141 `todo` script methods in ExposedStandIns.h, smallest first: cAiPlayer RecallCorpse 8214BDA8 / RememberCorpse / RememberCharacter (cAIMemory), CanLeanOverWall 8213F848, IsPositionInViewCone 8213F480.
Later: SpawnGlobalLight* (needs 825B9ED0/825B9F60/825BA370 modelled). Skip: cRoute::IsObjectUsingRoute, mission family.
After a batch compare with a baseline (work/cmp.py, work/b0.log). Build: `python -I work/runbuild.py --all`.
Not ours, left uncommitted: .claude/ changes, 5 deleted 2026-12-08 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
