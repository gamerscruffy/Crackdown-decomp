# Handoff (2026-12-08, session 114): build green, 5335 matched (tracker), 2793 functional
- Script method exposures (cScriptTypeRegistrar<T>::RegisterMethods stand-ins, src/shared/script/ScriptMethodExposures.cpp) now MATCH: name in a base class (sScriptMethodBase), typed mfp member, pack(4), stand-in targets multiply derived (learning l-34cc287c). 30 MATCH incl. 821655E8, 82173550, 82172AF0.
- Same base-class trick matched the 4 named-self functor factories (MakeFunctor_82178BA8/82178C28/8217AC98/8217AD18).
- Next: 13 multi-method exposures already generated in work/expose_gen.txt (+ work/expose_reg.txt for reg.py): paste the stand-ins and functions into ScriptMethodExposures.cpp, register, build. Then overloads 0x44/0x4A/0x56 (one+ args) and the static-function lists (+0x18 list; lines 0xa2/0xa8/0xae/0xb4/0xba; e.g. 82172FF0, 82170E10, 82172018) — see work/expose_skip.txt.
- Not matched: cDangerousObjectManager::AddDangerousObject is only a lis register choice (r9 vs r11) off.
- Never run tools/build.py directly (tools/dis.py shadows stdlib dis): use work/runbuild.py. Don't run reg.py during a background --update build.
- Helpers: `python -I work/ourdis.py OURVA RETAILVA NWORDS`; `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py ADDR=Name; work/vt.py VA:N; work/expose_gen2.py MAXSIZE.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py, tools/fn.py, tools/tsearch.py.
