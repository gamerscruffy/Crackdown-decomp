Status 2026-12-13: build green (12047 match, 11878 marked), committed. Rules: real names only; never edit HandSmall files; advisor max 2/session.
Next family: named `X::MakeNew` -> todo ctor `X::X` (`python -I work/pn/factories.py`). Example: cLandVehicle ctor (MATCH), raw stores + extern Vtbl_/g_f; strings are Fun_Runtime::cString placed with fundamental/inplace.h.
Watch out: cBulletData.cpp/cCWFirearm.cpp already exist (append, don't overwrite); unfinished ctors in work/pn/{ccw.cpp.new,*.hold}; naming sub_X can break callers using that extern.
Delete (user): src/shared/core/PartName.{h,cpp}, src/xdk/libcpMT/filebuf.cpp.
Ruled out: basic_filebuf<char>; noinline operator delete; libreloc 826B31D8/826B3290; cParser::InitString, near3 scheduler diffs; audio profile virtuals (docs/BLOCKED.md).
Library matching tools: work/libreloc.py --write, libunlisted.py --add, libscan.py, libiter.py, selfiter.py, unliter.py (converged). Dtors: work/adddtor2.py, addmap.py.
Build: `python -I work/runbuild.py --all --update` (background); match >= 12047; compare total (match+diff) too.
