# HANDOFF
Status (S159): 5935 matched. 7 more Live::cSingleton<T>::Instance matched (new minimal Live classes, size only).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next family: cCharacterEntityIF registrar (work/regnames.py): FollowPatrol, MoveToAndEnterVehicle/PickUpItem (callee 821936D0), SetIntelliFlee*/SetWanderFlee*Anim (12-byte anim struct args by value), RetPos*/RetNearest*, SetCharacterState, SetScaledMovementSpeed.
Recipe: RetAgentSlot<T>(offset) + SetDestination(Vec3(v.x,v.y,v.z), true, false) + SetActiveAgent; agents in src/shared/ai/agents/. Overloads need tools/objdiff_map.txt lines.
Left in singleton family: 82459180/82459218/82459340 (XL_cStatistics classes, names unknown), 821FA3D8 (script). Shape groups: work/clus.py (vector push_back, _Tree erase).
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets of work/*.log (b11 = baseline).
Not ours, left uncommitted: .claude/ changes, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
