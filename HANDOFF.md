# HANDOFF
Status (S156): 5907 matched. 16 script methods named on cCharacterEntityIF/cDynamicBody (12 new matches; new physics/cDynamicBody.h with filler virtual slots).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: IsTarget{InRange,TooClose,AreaClear,PathClear} 82159830/821598C0/82159970/82159A20 functional (24-35 words), then IsTargetBlocked 824876E0/82159AD0, CanAttackTarget 82159B88, rest of `todo` script methods (python work/ls_standins.py).
Registrations still use ExposedStandIns.h stand-ins. Skip: cRoute::IsObjectUsingRoute, mission family.
After a batch compare lost matches: `python work/cmp.py work/b1.log` (baseline work/b0.log). Build: `python -I work/runbuild.py --all`. Search: `python -I tools/tsearch.py`.
Not ours, left uncommitted: .claude/ changes, 6+ deleted 2026-12-08 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI (try sFloat3).
