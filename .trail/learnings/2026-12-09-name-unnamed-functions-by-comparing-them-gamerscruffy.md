---
title: "Name unnamed functions by comparing them with the XDK static libraries, then follow their relocations"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 13, tokens: 105195 }
id: l-e56b8948
scope: repo
status: active
src: agent
touches:
  - work/libmatch.py
  - tools/build.py
---

## Decided
Thousands of retail functions are unmodified XDK library code, so their real names can be read from the shipped static libraries instead of being worked out by hand. One pass named about 4,500 rows. Names only: status stays `todo`, because no source of ours builds them.

In the code: run `tools/libmatch.py` (byte match with relocated fields masked), `tools/libprop.py` (names callees, data tables and vtable slots through the matched functions' relocations), then `tools/libapply.py --write`.

## Tried and ruled out
- Registering these through the normal registration helper: it marks rows `functional`, which is wrong for functions with no source.
- Accepting any byte match: short bodies and template instantiations are ambiguous, so they need a confirming callee or are held back.

## Watch out
- Link-time-codegen libraries (the ltcg ones) hold intermediate code, so they cannot be compared; debug and instrumented variants are skipped.
- Names containing template arguments can be a game instantiation that happens to produce the same bytes.
- Registration of a declared-but-undefined method (a tail-call target) also needs reverting to `todo`.
