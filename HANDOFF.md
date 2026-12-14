# Handoff
Status 2026-12-14: build green (12105 match / 2634 diff), committed, not pushed. Rules: real names only; never edit HandSmall files or tools/; advisor max 2/session.
ASK USER: docs/BLOCKED.md "wcscmp" line; may work/libplace.py add the 13 XAudio `Process<T;2|4|6>` rows (work/named_todo.txt) to tools/objdiff_map.txt? User deletes: src/shared/core/PartName.{h,cpp}, src/xdk/libcpMT/filebuf.cpp. Deleted .trail/learnings in tree are not mine; don't stage.
Next family: "gap" functions (todo rows surrounded by one class's done rows; `work/gap.py`, output work/leads.txt). They are usually that class's members; example src/shared/ai/cAiManager.cpp AddToKynapse.
Recipe: `tools/fn.py --no-code` -> `tools/dis.py` -> write in owner class -> `work/reg.py ADDR=Name` -> `work/runbuild.py --all --update`. Skip deleting destructors and offsets that exceed the class size.
Left: 824681E0, 823CD678, 823C3620, 82396D50 (single-candidate list). DIFF by 1 insn: cGlobalLightManager::CreateLight (retail homes r3).
Also open: log/lock-string network functions (work/protomap.csv); cNetBaseManager callers.
Ruled out: RetTypeFlag variants, OutputString index order, cParser::InitString, near3 diffs, basic_filebuf<char>, noinline operator delete, libreloc 826B31D8/826B3290. classfactory.cpp is `#if 0` on purpose.
