# Crackdown (Xbox 360) 1:1 decompilation

Faithful 1:1 C++ decompilation of retail Crackdown (`Default.xex`) incl. statically linked Xbox libraries.
Be faithful; a later Windows port must not influence this code. Tracker: `functions.csv`
(`todo` -> `functional` (same behaviour/layout) -> `matched` (byte-identical with the XDK)).
Reference builds, PDB, Ghidra and every tool: `docs/REFERENCE.md` (read only the part you need).

## Hard rules
- **Never fix original bugs.** Keep them and mark: `// ORIGINAL BUG: <what goes wrong>`.
- Toolchain: XDK 2.0.4802 in `xdk/` (user-supplied, gitignored). Never download any XDK part. Retail =
  `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
  `matched` only when `tools/build.py` reports MATCH.
- **Commit and push to `origin main` at the end of every full response.** Commit only our code (src,
  `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv); never tools, binaries, `orig/`, `ghidra/`,
  `work/`, `build/`, `source_paths.txt`. Check `git status` first. Author must be
  `gamerscruffy <gamerscruffy@users.noreply.github.com>` (git hooks enforce it); keep the user's email private.
- `C:\Users\Colton\Downloads\Crackdown2-Decomp-main\Crackdown2-Decomp-main\src` is a friend's Crackdown 2
  decomp: read-only, never edit it. Many functions there are matched and shared engine code (Fun_Runtime etc.)
  may carry over: use them as a starting point to speed things up, but our version must still reach `MATCH`
  in `tools/build.py` before it is marked `matched` (different game, build and compiler settings).
- **CD1 names only.** Burn's PDB and the CD2 decomp are CD2-era: never copy their enum values, members,
  constants or gameplay names into CD1 code unless a CD1 source confirms them (retail/prototype strings,
  asserts, `Class::Method` strings, logs, source paths, CD1 data). CD2-only content (UV, acid, freaks'
  deaths, etc.) is a red flag. Shared engine code (Fun_Runtime, std) may use their names when CD1's layout
  and behaviour match. When no CD1 source exists, use value/behaviour-based names marked `PROVISIONAL` and
  say in a comment which CD1 evidence (address, string) the name rests on.
- `trail` for src lookups (ask/grep/note/check); one subagent at a time.
-  Update readme progress at the end of every session.

## Workflow (tokens are the budget)
1. New function: `python -I tools/fn.py 0xADDR` (tracker row, proto matches, strings, callers/callees,
   Ghidra C). `--asm` only if the C is unclear; `--no-code` for context only. Don't re-run ppcdis/xref for
   what fn.py shows.
2. Matching loop: `python -I tools/build.py --fn <Name> --diff` (prints only differing words + context).
   Plain `build.py` prints totals + 10 closest misses; `--all` lists everything; `--update` sets `matched`.
   Always pass `--fn` while iterating on one function.
3. Never read whole large files: `trail skeleton <file>` then `Read` with offset/limit (<=120 lines).
   Never cat logs (`python -I tools/logsum.py`), `functions.csv`, map files or `build/` output; grep them.
4. Never run a bare `trail build` (parses ~39k files). If needed, from the parent:
   `trail build --only-dir Decomp/src --only-dir Decomp/orig`.
5. Long commands (full builds, Ghidra) run in the background; don't poll them.
6. One module per session: finish, overwrite HANDOFF.md (<=10 lines), commit, user starts a fresh session.
