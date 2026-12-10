# HANDOFF
Status (S160): 5942 matched in functions.csv, build green. cCharacterEntityIF: 7 new MATCH (Protect*, Panic, SetDriveParrams, DriveTrafficVehicle, SetGlobalGraphTracking); 6 functional (RetHeadingDirection, RetPos*, EquipItem, Chase).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next family: same class, remaining script methods (work/standins.py, work/regnames.py): SetCharacterState, SetScaledMovementSpeed, RetNearest*, SetBossInfo, ShoutGrenadeWarningAudio, IsPointLocked.
Recipe: RetAgentSlot<T>(brain offset) + set members + SetActiveAgent; agents in src/shared/ai/agents/ (cProtectAgents.h).
Near-miss: Chase (retail inlines safe-pointer assign, ours calls), EquipItem (needs 8218D668 defined for LTCG register use).
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets of work/*.log (b13 = baseline).
Not ours, left uncommitted: .claude/, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
