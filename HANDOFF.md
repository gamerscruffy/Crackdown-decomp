# HANDOFF
Status: 13757 match / 2479 diff, 12672 marked matched, build green (last `--all --update`).
Done: singleton accessors (function-local static idiom, 31 MATCH), cAIEvent subclasses + post-event idiom (manual operator new + guarded placement new; headers cActionFinishedEvents/cFireEvents/cCamAnimEvent/cTargetedEvent/cZoneEvent), pooled deleting dtors (cBlockAllocator.h), HUD_cTimer init x3 (hud/base/HUD_cTimer.cpp, uses a __forceinline static + explicit null branch).
Unmatchable/blocked (see docs/BLOCKED.md): 82A0xxxx and 8294-829F record-form dtors (functional), cLog::OutputString sthx order, ConsoleCmd_EnableAllVehicles (292/300), 82143ED8/82144168 console cmds, cAiManager handle dtors (8215A430 helper).
Next family: other HUD_cTimer.h-linked todo funcs in 82404000-82408000 (HUD_cObserver.h too); recipe: `tools/dis.py` model the object by offsets, forceinline static, `work/reg.py`, one `runbuild.py --all --update`.
Also: console cmds via work/callscan.py (found none for InitString in 82000000-83000000 40-600 B).
ASK USER: objdiff_map `_XuiMessageExtra 826E5C68` line, BLOCKED.md "wcscmp" line, 13 XAudio rows via libplace.py, keep Std*/cVectorInstances files, comparator fix for ~15 CRT SEH-prefix diffs.
