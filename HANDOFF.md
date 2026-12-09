# HANDOFF (S130)
- Build green: 5505 MATCH (`work/build_s130b.log`). S130 matched 11 near-misses (HandSmall12/15/20/22/23/26/28/31/32); tricks saved in a trail learning (arg order int-first, &member vs load, bool-from-bitfield, unsigned return, struct out buf).
- Next: `StaticInit_PartNames_*` (8 fns, PartNameStatics.cpp:2851+, 1 word off): retail loop base `addi r11,r31,0xac` with stores at 0x14/0x10/0x0; ours uses 0xbc base (PartNameSlot layout/pointer anchoring at line 8). Fixing one likely fixes all 8.
- Other 1-word misses: SetBitMask 8261BA08 (retail `clrldi 32`), UpdateFlagged 82311E90. work/near24.txt is stale; ReleaseOwnedPair cr0-vs-cr6 unsolved.
- Blocked: cActionManager/cBaseActionIF (82300AD8, CD2 has only a stub); HUD_cConfig std::map getters 82404E18+ (not yet modelled).
- WATCH OUT: use `python work/runbuild.py` (not build.py); `--fn X --diff` ~100s, left = ours. No git checkout (denied).
- RULE (user): Do NOT polish/near-miss-fix HandSmall*.cpp functions. HandSmall is only a source for migrating functions OUT into their real owner class files. Work on actual named functions/modules (todo.py on a real module), not HandSmall.
