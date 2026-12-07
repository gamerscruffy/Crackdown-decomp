# Handoff (2026-12-07, session 106): build green, 5291 matched (+7)
- S106 named the 0x3C record: cAIEventSubscription (new header in ai/aieventmanager; ctor 821E69E0 noinline, ms_nNextID 82DF62B0). Subscribe/Unsubscribe live on cScriptHost (8255D0B0 / 8255D120), not on a handler class; manager AddSubscription 821E65F8 / Unsubscribe 821E5F20 and pool g_AIEventSubscriptionPool 82BACF74 are declared only.
- MATCH: cTeam Set/Acquire/ReleaseOwnedVehicle (82170660/821706E0/82170838), cAiPlayer Set/Acquire/ReleaseOwnedVehicle (8214D800/D880/D9E0), cAiPlayer::UnsubscribeFromEvents 8214DEB0.
- Functional: cScriptHost::Subscribe (our LTCG inlines Allocate 82140960), cAiPlayer::SubscribeToEvents 8214DD68 (g_nLuaIntDefault load is scheduled before the store).
- cAiPlayer now models +0xC0C..+0xC50 (event subscription slots, m_pOwnedVehicle); its cScriptHost base at +0x20 is reached via RetScriptHost() (chain not modelled).
- Learning added: CD1 event subscriptions belong to cScriptHost (committed).
- Use `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py takes ADDR without 0x.
- Next: other Unsubscribe (821E5F20) callers 821E5DA0/821E5FB8 etc.; decompile cAIEventManager::Unsubscribe/AddSubscription (needs manager layout); crowd caller 82343730.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py.
