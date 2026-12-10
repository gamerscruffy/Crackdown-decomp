# HANDOFF
Status (S157): 5916 matched. IsTarget*/IsTargetBlocked/CanAttackTarget (cCharacterEntityIF, cDynamicBody) matched. Baseline work/b0.log is current.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next family: cCharacterEntityIF movement script methods (PatrolTo 821571F0, MoveTo 821573A0, MoveAndFace, MoveAndReload, Flee, Panic, Wander...; asm in work/stub.txt).
Recipe: m_pBrain at this+0x9D8 holds preallocated brain states (offsets 0x108..0x180; vtbl +0x40 set position, +0x20 enter, +0x24 exit); 82158BB8 sets the current one. Needs minimal state classes first (names: search source_paths.txt for brain).
Overloads sharing a demangled name need tools/objdiff_map.txt lines. Build: `python -I work/runbuild.py --all`; compare: `python -I work/cmp.py work/b1.log`.
Not ours, left uncommitted: .claude/ changes, .trail/.gitignore, hook.cjs, 7 deleted 2026-12-08 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
