# Handoff
Status 2026-12-14: build green (12268 match / 2620 diff), committed, not pushed. Rules: real names only; never edit HandSmall files or tools/*.py; advisor max 2/session.
ASK USER: docs/BLOCKED.md "wcscmp" line; may work/libplace.py add the 13 XAudio `Process<T;2|4|6>` rows (work/named_todo.txt) to tools/objdiff_map.txt? Deleted .trail/learnings in tree are not mine; don't stage.
Library pass (rerun after naming work): work/libscan.py -> libplace.py <libs> -> libfix.py -> libiter.py. Left off: xapilib/xuser (link collision).
Next family: near misses on real class methods; recipe `python -I work/scan_near.py work/build_all.txt 1 4 > work/near_scan.txt`, then `work/runbuild.py --fn X --diff` -> reorder source.
First candidates: AI::SpawnNPCWithScript (frame 0xa0, ours 0xb0; src/shared/ai/AIUtil.cpp), cAiPlayer::CanSwitchToEnemy / IsSoundSuspicious (argument order).
Naming scripts: work/prop.py, work/clone.py, work/callers.py, mostly exhausted. Left: 824681E0, 823CD678, 823C3620, 82396D50; CreateLight DIFF by 1 insn.
Ruled out: RetTypeFlag variants, OutputString index order, cParser::InitString, near3 diffs, basic_filebuf<char>, noinline operator delete, libreloc 826B31D8/826B3290. classfactory.cpp is `#if 0` on purpose.
