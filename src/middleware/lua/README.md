# Lua 5.0.2 (middleware)

This directory is not decompiled game code. It holds the original source of Lua 5.0.2, the scripting language
retail Crackdown links statically (the strings "Lua 5.0.2" and the Lua authors line are in `Default.xex`).

- Source: the Lua 5.0.2 release (MIT, see `COPYRIGHT`). These files were copied from the Crackdown 2 decomp's
  `src/middleware/lua`, including that build's changes, and are being verified against CD1 retail. About 60
  comments still describe CD2; treat them as CD2 notes until re-checked.
- Not part of the release: `lua_archive.h`, the game's script archive (`getArchive`, `luaL_findarchive`,
  `luaL_archivelower` in `lauxlib.c` match retail exactly).
- CD1 build (from retail code): compiled as C with `LUA_NUMBER = float` (retail has "%.5g", no "%.14g"), and
  **with LTCG** (unlike CD2): library functions inline lapi/lauxlib code across files. Flags live in
  `tools/tuflags.txt` (`-Ob1` for `ldo.c` and `lstring.c`).
- CD2 changes not yet verified for CD1: `lmem.c` replaceable realloc/free, `ldo.c` luaD_throw without exit,
  `loadlib.c` stub (CD2's "dynamic libraries not enabled" string is not in CD1 retail).
- Tracker: 284 functions named in `functions.csv` (82AD0000-82AF9000), mapped through `tools/objdiff_map.txt`
  (LTCG lists them as "CIL module", so pediff needs those lines).
