# HANDOFF
Status: build green (work/build_ad.txt: 14568 match / 4198 diff); later additions (hkOstream_WriteString, RwStreamLoadFile 8254A800) built per-function only.
Remaining todo is almost all blocked (docs/BLOCKED.md): VMX, inlined wstring/list/map, virtual-base ctors, Kynapse RawData readers, Havok Tt* timer scopes, HUD config readers, ownerless getters.
Next family: model cMethodFunctor_NArg templates + registrars in shared\script\exposure, then MIGRATE ScriptGlue_* thunks out of ScriptGlue.cpp (delete them there).
Recipe: tools/todo.py LO HI | awk filter, fn.py one function, raw-offset free function in its owner file, compile_one, reg.py, one runbuild --all --update (background, check memory >=2GB first).
Then: re-scan ranges for functions with path-string owners (e.g. XUIFE_*.cpp ctors) once their virtual-base/list helpers are modeled.
Uncommitted learning: .trail/learnings/2026-12-22-lua-glue-thunks-... (commit with this change).
