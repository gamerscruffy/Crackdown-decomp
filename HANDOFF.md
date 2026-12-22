# Handoff (2026-12-22)
- Green build `work/build_bl.txt`: 14589 match / 4313 diff; functions.csv 13323 matched, 4413 functional, 10723 todo.
- Done this session: Havok calcContentStatistics family (src/havok/{phantom,entity,shape}, helper hkStatisticsCollector.h), zlib 1.2.3 (src/middleware/zlib: uncompress, inflate*, inflate_table, inflate_fast, adler32, crc32), HUD, scaler defaults.
- zlib DIFFs expected (raw-offset state, extern tables Glob_8206C538/Glob_8206D660); polish later via `work/runbuild.py --fn inflate --diff`.
- Blocked (see docs/BLOCKED.md): D3D internals (826AAxxx-826Bxxx), STL, VMX, ownerless helpers.
- Next family: `python work/scan_hints.py 82A00000 82A40000 work/hints_a0.txt` (scan todo funcs with strings/owner hints; may be unfinished), then pick a module; recipe: tools/todo.py -> fn.py -> compile_one.py -> work/reg.py -> one runbuild --all --update.
