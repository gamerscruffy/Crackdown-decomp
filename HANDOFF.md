# HANDOFF
Status (S155): 5895 matched. cAiPlayer memory script methods done (11 new matches; RememberThreatObject, RememberInoperableVehicle, RecallInoperableVehicle functional).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: remaining `todo` script methods in ExposedStandIns.h, smallest first: CanLeanOverWall 8213F848 (overload of cCharacterEntityIF::CanLeanOverWall, r4 = rooftop info, sFloat3 by value), IsPositionInViewCone 8213F480 (callee 821607A0 unnamed).
cAiPlayer registrations (table 82149248) still use the stand-ins. Later: SpawnGlobalLight* (needs 825B9ED0/825B9F60/825BA370). Skip: cRoute::IsObjectUsingRoute, mission family.
After a batch compare with a baseline (work/cmp.py, work/b0.log). Build: `python -I work/runbuild.py --all`. Search: `python -I tools/tsearch.py`.
Not ours, left uncommitted: .claude/ changes, 6 deleted 2026-12-08 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
