# HANDOFF
Status: build green 14429 match / 3432 diff, 0 link errors, 13109 marked matched in last run. Committed at wrap-up. Agy NOT used (user said stop).
Last: XUIFE_U_cObserverSet add/remove variants, VFX trail/mesh-trail nodes + particle node Update/Fixup, ~200 others.
Next family: todo funcs carrying source-path strings, listed by file in work/srcrefs.txt (python -I work/srcrefs.py): HUD_cObserver.h, HUD_cTimer.h, XUIFE_U_cSingleton.h.
Recipe: `dis.py 0xADDR N` -> write in owner file (see XUIFE_U_cObserverSet.cpp macros) -> `compile_one.py` -> `work/reg.py ADDR=Name` (no 0x) -> `work/runbuild.py --all --update > work/build_out.txt`.
Skipped: trail Render 825F1590/825F0658 need sDeviceGlobals g_Device (only in core/Device.cpp) moved to a header. Others: docs/BLOCKED.md.
Maybe: rerun libplace/libfix (not done this session).
