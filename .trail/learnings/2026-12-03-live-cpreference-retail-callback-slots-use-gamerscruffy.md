---
title: "Live cPreference: retail callback slots use the 12-byte member pointer at +0xC and the vbptr sits behind a 0xC-byte base"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 1, tokens: 2557 }
id: l-0cdadd48
scope: repo
status: active
src: agent
---

## Decided
- Wrote only the preference manager (cPreferenceManager, 0x2C: cSingleton + virtual cUpdate, lists +8/+0x14, bool +0x20, vtordisp +0x24, cUpdate +0x28). Its Update is vtordisp thunk 8245D838 -> 8241B608, and its Instance 82459AD0 is left todo (only emitted once a cPreference caller exists).
- One subclass per XPROFILE id (ctors 82419250..82419EB0 pass 0x10040005 REGION, 0x15 DIFFICULTY, 2 YAXIS_INVERSION, 3 VIBRATION, 0x18 SENSITIVITY, 0x22 AUTO_AIM, 0xC/0xD/0xE VOICE_*, 0x24 MOVEMENT_CONTROL; 8241A110 TITLE_SPECIFIC1). The XDK constants are naming evidence.

## Tried and ruled out
- Modelling the two 0x18-byte callback members (+0x18, +0x30, shared vtable 820ACE88, Call = 82459AA0) as a template member slot of cPreference: when instantiated inside the incomplete class the compiler uses the 16-byte 8-aligned PMF at +8. Retail uses the 12-byte virtual-inheritance PMF {fn, mdisp, vindex} at +0xC with an untouched word at +8, and Call hard-codes the vbptr at +0xC.
- Filler for +4..+0xB: MSVC puts the vbptr straight after the vfptr, so a vbptr at +0xC means a 0xC-byte non-virtual base. Padding is forbidden there; identify the base first.

## Watch out
- cPreference's own vtable 820ACF28 is {82418E10 = tail call to Write 82419108, 82299000 = empty OnLoaded}. Its vbtable is {-0xC, 0x78, 0x84}. vbase1 vtable 820ACE78 = {dtor 82418BA8, Get(XUSER_PROFILE_SETTING&) empty}; vbase2 820E6234 = {Set(const XUSER_DATA&) empty}, and it virtually inherits vbase1.
- Members: +0x48 setting id, +0x4C state (0 idle, 1 reading, 2 writing), +0x50 sign-in, +0x54 gamertag cString, +0x70 loaded flag.
- Slot Call passes r4 through, and 82419098 uses it, so the slot interface takes an argument. Settle it from cSignal::Emit 82417550, Disconnect 82417440 and push_back 8245A110 (XL_cInvite.cpp range).
- The module runs at least through 8241B608. 8241B1A8 calls the cPreference dtor, and the class with vtable 820ACF30 {8241B3E0, 8241B4B0} lives here too.

In the code: src/shared/live/XL_cPreference.h/.cpp; 82459AA0 and 82418E10 have no .pdata (decode the raw words).
