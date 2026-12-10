# HANDOFF
Status (S161): build green. cCharacterEntityIF: SetCharacterState, SetMovementType MATCH; SetScaledMovementSpeed functional (5 insns short, f30/f31 allocation differs).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: IsPointLocked 82159440 (last cCharacterEntityIF candidate; callees 82A45058/82A44608 are unmodelled spatial queries, may go to BLOCKED). Then the subclass script methods registered by 82149248 (SetBossInfo 82150D48, +0xC68) and ShoutGrenadeWarningAudio 8214D448 (+0xB84): confirm the owner class from the registrar (cAiPlayer is only a guess). RetNearest*: see docs/BLOCKED.md.
Recipe: example cCharacterEntityIF::SetCharacterState; script names in ScriptMethodExposures.cpp, call unnamed callees only through PROVISIONAL declarations. PEDIFF_MAX/PEDIFF_CONTEXT give full diffs.
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets with a full-build log whose total line you checked (S161 full build: 6085 match, 2677 diff).
Not ours, left uncommitted: .claude/, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI; Chase/EquipItem near-misses.
