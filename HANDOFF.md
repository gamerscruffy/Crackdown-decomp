# Handoff (2026-12-01, session 37: functional pass, Interpolators/Matrix + call pairing)
- STATUS: 270 matched, 79 functional, no regressions (`python -I tools/build.py`).
- NEW tools/callpairs.py: pairs `bl` targets of our matched functions with retail's, names the retail
  callees (objdiff_map.txt + functions.csv). `--apply`, then `build.py --update`; repeat until nothing is
  applied. `--loose` pairs calls by order in non-matched callers: keep only pairs that then MATCH (revert rest).
- NEW Interpolators.{h,cpp} (TimeInterp 82378368, PulseInterp 823870E0), Matrix.cpp (TranslatePre,
  RotatePre/Post/Set, GetAxisAngle, MtxRotationAxis 82386EB8), Quat.h (Quat(const Mtx&) = gap 82317530).
- 823760F8..82376740 are cExplosionManager STL instantiations: come for free when that module is ported.
- NEXT: port cExplosionManager (callers 82373DD8 etc.), then rerun callpairs; or the 82383xxx-82387xxx block.
- Leftover untracked (ask user): src/shared/explosionmanager/ExplosionConsts*, tools/xdk_fake_vs2005.ps1, `105`.
