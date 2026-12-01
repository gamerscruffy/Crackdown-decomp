# Handoff (2026-12-01, session 43: Lua inlining boundaries + static-function mapping)
- STATUS: 2149 matched (+121), 596 functional, no regressions (`python -I tools/build.py`).
- Lua: retail calls these out of line, now `__declspec(noinline)`: luaH_setnum, rehash, tofile, getiofile, aux_lines,
  emptybuffer, luaL_typerror, luaL_checklstring, lua_pushlstring, lua_pushstring, lua_getstack, lua_setmetatable,
  lua_next, lua_dump, luaV_tonumber, lparser next, LoadInt, ezgetc. luaD_growstack forceinline, luaD_reallocstack not
  inline. Anchors opt-out (LTCG-specialised): lua_get/setupvalue, luaU_dump, lua_dump, luaL_callmeta.
- Restructured: luaL_getmetafield = forceinline wrapper + getmetafield_aux (82AEE470); callalert test moved to aux_do.
- Mapping: `tools/callpairs.py` + size/byte matcher mapped ~110 Lua statics (objdiff_map.txt). Re-run callpairs after
  new mappings. Remaining per-call-site inline splits (pushstring, checklstring, pushvalue, negindex) block liolib.
- Next: Lua todo rows 82AE0F50.. (~75 left: lgc/ltm/lstate/ldblib/lua_archive), LoadLocals/LoadConstants (LoadString
  noinline?), lparser forbody/fornum/forlist/parlist inlining; then 231 script-expose objects (825640B0).
