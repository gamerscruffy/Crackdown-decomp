---
title: "The build script breaks because the compact disassembler tool shadows Python's own dis module"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 1, tokens: 1135 }
id: l-08e11a74
scope: repo
status: active
src: agent
touches:
  - tools/build.py
---

## Watch out
build.py inserts tools/ at the front of sys.path, so tools/dis.py is imported in place of the stdlib `dis`. The build fails with "module 'dis' has no attribute 'COMPILER_FLAG_NAMES'" because Python 3.14's inspect needs the real dis when build.py imports concurrent.futures.

## Decided
Wrap the build instead of renaming dis.py, because tools must not be edited here and other instructions name tools/dis.py.

In the code: work/runbuild.py imports stdlib dis first, then runs tools/build.py via runpy. Usage `python -I work/runbuild.py --all --update` or `--fn <Name> --diff`.
