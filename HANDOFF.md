# HANDOFF
Status 2026-12-11: S168 committed; green, 6130 match / 2759 diff (work/b75.log). User rules: real retail names only; never edit HandSmall files.
Done: cGameBasePrototype::HandleAttributes (82397EA0; prototype now derives cNonGameBasePrototype, size 0xC8, array of 10 floats at +0xA0) and cAmbientVFXPrototype::HandleAttributes (825D56D0).
Next family: prototype handlers chaining to cGameBasePrototype, now that its size is 0xC8: 82533540 (332 B, RetEffectId), 8247D2C0 cCharacterPickup (+0xD0 FindAttributeBlock "rwID_COLLISION", bools +0xE0/+0xE1), 82488CD8 cDynamicBody, 8247DE28. Recipe: src/shared/vfx/cAmbientVFX.cpp (tail).
Then 8251B480 (cProp, 3280 B). Also open: 82397BB0 (cGameBasePrototype ctor, needs 82397C80), 824428A0 (10088 B).
Build: compile_one, `python work/reg.py ADDR=Name` (no 0x), `python -I work/runbuild.py --all --update`; match >= 6130.
Git: .trail/learnings deletions, .claude/hooks/, SpawnClassAtMatrix.h predate this work (not mine); left uncommitted.
