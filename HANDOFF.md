# HANDOFF (S212)
- Status: ~160 more functions made `functional` (thunks, accessors, DeletingDtor thunks, console cmds, cBossInfo flags, bound-shader helpers). Full build run: 17525 match / 7223 diff; functions.csv 16303 matched, 7747 functional, 16450 todo.
- Yields are near zero from neighbour scans; near6/near7 lists are stale or unevidenced. Remaining todo is mostly XDK lib code, STL, cPlainVirtual_* classes, ~2900 static-init atexit rows with no TU owner, VMX/float bodies.
- Next: find owners for BLOCKED.md classes (mission table vtbl 82084188, ExposeMethods_822080A8/cRaceMission, 82A24A00); then a byte-match pass on S212 functionals (e.g. 822A6030 cntlzw).
- Rule reminders: owner file only, never add to docs/MIGRATE_ONLY.txt files; stray root files `-h` and `0x82084EC0` await user OK to delete.
