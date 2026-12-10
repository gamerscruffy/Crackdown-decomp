# HANDOFF
Status (S161): build green. cCharacterEntityIF: SetCharacterState, SetMovementType MATCH; SetScaledMovementSpeed functional (5 insns short, f30/f31 allocation differs).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: IsPointLocked 82159440, ShoutGrenadeWarningAudio 8214D448 (cCharacterEntityIF), SetBossInfo 82150D48 (owner unknown); their callees are unnamed (declare PROVISIONAL or block). Then other small script methods (python -I work/standins.py 0 70). RetNearest*: see docs/BLOCKED.md.
Disasm of OUR code: work/oursdis.py ADDR Name (untested: ppcdis path needs fixing). Full diffs: PEDIFF_MAX/PEDIFF_CONTEXT env vars.
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets of work/*.log (b15 = baseline).
Not ours, left uncommitted: .claude/, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI; Chase/EquipItem near-misses.
