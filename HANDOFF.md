# HANDOFF
Status (S158): 5928 matched. cCharacterEntityIF movement script methods + SetActiveAgent matched. Baseline: work/b2.log.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next family: rest of the registrar (work/regnames.py lists todo names): FollowPatrol, MoveToAndEnterVehicle/PickUpItem (callee 821936D0), SetIntelliFlee*/SetWanderFlee*Anim (12-byte anim args), RetPos*/RetNearest*, SetCharacterState, SetScaledMovementSpeed.
Recipe: RetAgentSlot<T>(offset) + SetDestination(Vec3(v.x,v.y,v.z), true, false) + SetActiveAgent; agent classes in src/shared/ai/agents/ (CD2 names). Overloads need tools/objdiff_map.txt lines.
Build: `python -I work/runbuild.py --all`; compare: `python -I work/cmp.py work/b1.log`.
Not ours, left uncommitted: .claude/ changes, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
