---
title: build.py can fail on Python 3.14 because tools/dis.py shadows stdlib dis
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 23, tokens: 63060 }
id: l-de612f62
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - tools/dis.py
  - src/shared/core/SpinReturnTrue.cpp
---

## Watch out
`python -I tools/build.py` inserts tools/ at sys.path[0]; tools/dis.py then shadows stdlib `dis`, so importing concurrent.futures -> logging -> inspect dies with "module 'dis' has no attribute COMPILER_FLAG_NAMES". Tools are not to be edited, so use `work/runbuild.py` instead.
## Tried and ruled out
SpinReturnTrue_* (li r3,1 must precede the emitted `or r8,r8,r8`): plain `__emit; return 1`, a local `int r=1`, and a destructor-based emit all put li after the emit.
In the code: tools/build.py:21, src/shared/core/SpinReturnTrue.cpp
