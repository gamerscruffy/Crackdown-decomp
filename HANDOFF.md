Status 2026-12-13: build green (12052 match, 11883 marked), committed. Rules: real names only; never edit HandSmall files; advisor max 2/session.
Next family: `X::HandleAttributes` (find: work/pn/handlers.py -> work/handlers.txt). Example cCWFirearm (generator work/pn/fire.py). Decode: `python -I work/cases.py <dis.txt>`, work/pn/{classify,resolve}.py; floats: work/peek.py.
In progress: cGenCharProfile 822C3560 (work/gc*.txt; registers event 82089C8C first, stores to globals, case triples index/name fill 8-byte table 82D7AFF8, field4 via 822C5E30). Then cCharacterAnimSetManager 82220578 (work/anim.txt).
Watch out: cBulletData.cpp/cCWFirearm.cpp exist (append); unfinished ctors in work/pn/{ccw.cpp.new,*.hold}; naming sub_X can break callers using that extern.
Delete (user): src/shared/core/PartName.{h,cpp}, src/xdk/libcpMT/filebuf.cpp. 13 .trail/learnings show deleted in the working tree (left uncommitted).
Ruled out: basic_filebuf<char>; noinline operator delete; libreloc 826B31D8/826B3290; cParser::InitString, near3 diffs; audio profile virtuals, cLandVehicleProfile handler (docs/BLOCKED.md).
Build: `python -I work/runbuild.py --all --update` (background); match >= 12052; compare total (match+diff) too.
