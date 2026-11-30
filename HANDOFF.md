# HANDOFF — Crackdown (X360) decomp
- Rules and reference material: `.claude/CLAUDE.md` (read first).
- Retail `orig/default.pe`: PPC BE, base 0x82000000, XDK 2.0.4802. 27,476 funcs in `functions.csv` (from .pdata).
- Apr 2007 build 01.24.04.3000 dumped to `orig/proto_2007-04-30/` (Final/Test/Release + `meta/` logs). Its Final shares 79% of retail funcs byte-for-byte (masked immediates) -> primary matching reference.
- Mar 2006 prototype in `orig/proto_2006-03-21/` (older; Release.pe == CW_RW4_Release.pe duplicate, left in place).
- `source_paths.txt`: 1,967 original source paths; tree root `z:\rtw\depts\prog\libraries\shared\<subsystem>`.
- Ghidra 12.2 in `tools/`; retail imported -> `ghidra/Crackdown.gpr`: 27,316/27,476 pdata funcs created, 160 failed; ~9.4k "body repair overlap" errors in `ghidra/import.log` (likely VMX128 bad decodes + tail calls) — investigate before relying on bodies.
- Git: `main` tracks github.com/gamerscruffy/Crackdown-decomp; commit+push source-only at end of every full response (see CLAUDE.md).
- BLOCKERS: XDK 2.0.4802 compiler + libs must be supplied by user; Ghidra lacks VMX128.
- NEXT: Python PDB dumper (Burn types); import 2007 Release.pe into Ghidra and carry names/bodies over to retail via masked-byte + string + call-graph matching; scaffold `src/` mirroring the original tree.
