# Handoff (2026-12-08, session 115): build green, 5378 matched (tracker), 2794 functional
- Script method exposures (src/shared/script/ScriptMethodExposures.cpp): 44 more MATCH this session — multi-method lists, multi-arg member overloads (lines 0x44/0x4A/0x56), static-function exposures (+0x18 list, lines 0xA2..0xC0; learning l-746022d6) and calls to the out-of-line MakeFunctor_* factories (new src/shared/fundamental/FunctorFactories.h, all declared noinline).
- Not matched: ExposeMethods_826A1170 (560 vs 564; a Term/IsInited entry is inlined where retail calls MakeFunctor_826A5348 or vice versa — compare with 8269F578 which matches).
- Still skipped: 824847E0 and 821F9300 (work/expose_gen4.py rejects them; inspect with fn.py --asm). Then rerun work/expose_scan.py/expose_todo.txt for any remaining cFunctorFactory.h callers.
- Generator: `python -I work/expose_gen4.py [--dry] ADDR...` applies straight into the .cpp and writes work/expose_reg4.txt for reg.py.
- Never run tools/build.py directly (tools/dis.py shadows stdlib dis): use work/runbuild.py. Don't run reg.py during a background --update build.
- Helpers: `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py ADDR=Name; work/ourdis.py; work/vt.py.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions (staged), deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py, tools/fn.py, tools/tsearch.py.
