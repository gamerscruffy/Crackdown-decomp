# Crackdown-decomp

> **Status: WORK IN PROGRESS. This is an early-stage research project.** It does not build a playable game
> and won't for a long time.

A 1:1 decompilation of the Xbox 360 game **Crackdown** (Realtime Worlds / Microsoft Game Studios, 2007),
covering the retail `default.xex` and the Xbox libraries linked statically into it.

The goal is C++ source that compiles with the original toolchain (Xbox 360 XDK 2.0.4802, link-time code
generation) into machine code that matches the retail executable **byte for byte**. The source should behave
the same as the original and, wherever it can be known, keep the original names, class layouts and file
structure. Bugs in the original are kept on purpose and marked `// ORIGINAL BUG:`.

## Progress

The retail executable has **40,500 functions** (from its `.pdata` table plus leaf functions without unwind
data), about **10.69 MB** of code. That count includes statically linked XDK, D3D and C runtime code.

| Status | Functions | Share of functions | Code bytes | Share of code |
|---|---:|---:|---:|---:|
| `matched`: byte-identical when built with the XDK | 16303 | 40.26 % | 3,600,760 | 33.67 % |
| `functional`: same behaviour and layout, not yet byte-identical | 7747 | 19.13 % | 1,994,660 | 18.65 % |
| `todo` | 16450 | 40.62 % | 5,098,148 | 47.67 % |

**Rough estimate: about 59.4 % of functions and 52.3 % of code bytes decompiled or verified** (40.3 % of functions and 33.7 % of bytes byte-matched). Much of the gain so far is generated static initialisers, mechanically recovered deleting destructors / allocator instances / functor factories, debug-console commands, the statically linked Lua 5.0.2 library and the statically linked zlib 1.2.3 inflate path.

**Current phase:** functional pass. Decompile everything to `functional` first; the byte-for-byte pass follows once the full program exists (most remaining diffs depend on callers and modules not written yet).
About 4,000 of the matched functions are unmodified XDK library code: there is no source for them, the
files under `src/xdk/` only make the build link the shipped library object, which is then compared with retail.

These numbers come from `functions.csv` (as of 2026-12-25). That day 12,041 leaf functions found with [Jeff](https://github.com/rjkiv/jeff) were added as `todo`, which lowered the percentages; no work was lost. About 50 rows marked `matched` no longer match in the current build.

The infrastructure includes an LTCG matching build, function diffing, a Xenon (VMX128) language for Ghidra,
and a map of names and prototypes taken from development builds. The most complete code is the `fundamental`
library (memory manager, files, logging, parser and lexer, threading, strings, localisation), the Lua 5.0.2
library and the `script`, `savegame` and debug-console code; most other subsystems under `src/shared/` are
partial.

## Repository layout

| Path | Contents |
|---|---|
| `src/shared/<subsystem>/` | Decompiled source. It mirrors the original tree (`z:\rtw\depts\prog\libraries\shared\...`) |
| `functions.csv` | Tracker: address, size, status (`todo` → `functional` → `matched`) and name of each retail function |
| `tools/` | Build, diff and analysis scripts (Python), plus the `ppcdis` Xenon disassembler (Rust) |
| `tools/ghidra_xenon/`, `tools/ghidra_scripts/` | Ghidra language for Xenon/VMX128, and import scripts |
| `docs/REFERENCE.md` | Reference material and the tools that go with it |
| `HANDOFF.md` | Current status and next steps |
| `docs/BLOCKED.md` | Blocked functions and open regressions |

## Building and matching

You need:

- Windows with Python 3.
- **Your own** copy of the Xbox 360 XDK 2.0.4802, placed in `xdk/`. It is not included and is never downloaded.
- **Your own** retail copy of Crackdown. Its decrypted base executable goes in `orig/default.pe`
  (`xextool -b`). It is not included.
- Optional: Rust (to build `tools/ppcdis`), Ghidra 12.2, and Visual Studio Build Tools (for the host syntax check).

```powershell
python -I tools/build.py                    # compile everything, link with /LTCG, compare with retail
python -I tools/build.py --fn IsInt32 --diff  # show only the words that differ for one function
python -I tools/build.py --all --update     # list every function and mark matches in functions.csv
```

Retail was built with `/Ox /GL` and `link /LTCG`, so functions are compared in the linked image, not in
object files. See `docs/REFERENCE.md` and `tools/build.py` for details.

## Contributing

1. Work module by module: pick one source file/class (see `HANDOFF.md`, `.claude/CLAUDE.md` "Code organisation") and list its functions. Don't sample `todo` rows at random.
2. Run `python -I tools/fn.py 0xADDR` for each function's context (`tools/dis.py 0xADDR` for compact retail disassembly), and write it under `src/shared/...` in the module's own file until it behaves the same (`functional`).
3. Iterate with `build.py --fn <Name> --diff` until it reports `MATCH`.

Keep it faithful: don't fix original bugs, and don't add port-specific changes.

## Legal and copyright

**Not affiliated with or endorsed by Microsoft, Xbox Game Studios or Realtime Worlds.** *Crackdown*, *Xbox*
and *Xbox 360* are trademarks of their owners. The original game, its code, assets and executables are
copyrighted by their owners.

- **What this repository contains:** only source code written by this project's contributors (reconstructed
  C++, tools and documentation). That code is copyright Â© 2026 the Crackdown decompilation contributors and
  is released under the **GNU Affero General Public License v3.0** (`AGPL-3.0-only`, see [`LICENSE`](LICENSE)).
  The license covers that code only.
- **What it does not contain:** no game executables, assets, disc images, development builds, PDBs or XDK
  files. They are excluded by `.gitignore` and must never be committed. You have to supply your own legally
  obtained copies to build or compare anything.
- **Not covered by the AGPL:** the original game and its assets, the original source the
  decompilation reconstructs, and Microsoft's XDK, libraries and headers. Those stay under their owners'
  copyright and license terms.
- This project exists for preservation, education and interoperability research. No pirated material is
  accepted in contributions. Please don't open issues asking for game files or the XDK.

This section describes the project's intent and is not legal advice. Laws on reverse engineering differ by
country, so check what applies where you live.
