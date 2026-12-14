Status 2026-12-14: build green (12078 match / 2621 diff, 11909 marked), committed, not pushed. Rules: real names only; never edit HandSmall files or tools/; advisor max 2/session.
ASK USER: docs/BLOCKED.md "wcscmp" line (parser is case-insensitive in retail; map is wrong).
Next family: declared-but-unwritten functions (`python work/declared_todo.py`); most left need unmodelled types (see docs/BLOCKED.md). Recipe: tools/dis.py -> write -> compile_one.py -> work/reg.py ADDR=Name -> full build -> runbuild --fn Name --diff.
After that: `Xui::*Element::ObjectProc` (smallest 826D1B68, 826EFF48; needs XuiTextElement modelled) or the 6 `vector deleting destructor` rows.
Ruled out: RetTypeFlag variants, OutputString index order, cParser::InitString, near3 diffs, basic_filebuf<char>, noinline operator delete, libreloc 826B31D8/826B3290.
classfactory.cpp is `#if 0` on purpose (its ctor breaks ~190 static-init matches). work/pn/{ccw.cpp.new,*.hold} unfinished.
Delete (user): src/shared/core/PartName.{h,cpp}, src/xdk/libcpMT/filebuf.cpp. 15 .trail/learnings show deleted in the tree (not mine; don't stage).
Build: `python -I work/runbuild.py --all --update` (background); match >= 12078; compare total too.
