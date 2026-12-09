---
title: Kynapse class registrars are one template compiled /Os
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 6, tokens: 1104 }
id: l-cf878a6f
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
---

## Decided
src/middleware/kynapse/ClassRegistrar.{h,cpp}: 18 instantiations (GetList/Register/Find/ctor), mapped in tools/objdiff_map.txt; /Os in tuflags.txt.
## Watch out
Retail record forms (clrlwi. / cmplwi cr0) meant /Os; -Ox gave 0 matches, /Os about 46 of 64. Register (82A1E570 shape, 204 vs 200 bytes) still differs in loop register allocation.
HandSmall copies GetStaticInitOnce / FindEntryByName (functional) now duplicate the template.
