# Handoff (2026-12-01, session 44: Lua finished — free-path inlining + per-function inline_depth)
- STATUS: 2181 matched (+32), 618 functional, no regressions. No Lua todo rows left (82AD8000-82AF9000).
- luaM_free/freelem/freearray -> forceinline luaM_freeaux (lstate.h; l_freefn now extern): retail inlines the size==0 path.
- `#pragma inline_depth(0)`..`inline_depth()` around one function survives LTCG: keeps that caller's callees out of line
  without touching other call sites. Kept on 20 Lua functions (auto-trialled; kept only if matches grew, none lost).
  Do NOT use it on functions retail inlines into callers (luaL_checkany: blocked inlining into 9 luaB_* -> reverted).
- Session-43 noinline pins are unchanged. noinline trials on out-of-line statics (callTM, DumpLocals, settabsi, tag_error)
  gained nothing. Near-misses (pragma fixed one, broke another): luaX_syntaxerror, new_localvarstr, newfile, luaL_optlstring.
- Next module: script expose. cExposeManager::Instance 825608A8 (0xC60, 2nd vptr at +0x430, three inline 256-ptr arrays
  at +0x30/+0x450/+0x860). 232 static inits 82AFC0E8..: two std::list<.., cAllocator<eMem_Script=0x37>> heads
  (825640B0 = 12-byte node allocate), register `this` in manager, derived vptr, atexit dtor. Not in Burn PDB or CD2.
