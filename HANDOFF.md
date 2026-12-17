# HANDOFF
Status: build 14298 match / 2393 diff, 12978 unique matched; csv 13025 matched (47 stale), 2123 functional. Committed.
Family: animation request handlers (src/shared/animation/cAnimActions.cpp), todo -> functional.
Done example: cAnimRequest5Actions::PlayRequest5/9/A/B (8223CB38..8223D1E0). Recipe: owner via work/own.py (vtables) or work/callers.py; tools/dis.py; add in address order; compile_one.py; work/reg.py; one runbuild --all --update per batch.
Next: 82239508 / 82239BC0 (1720-byte twins; 82239508 is called by cAnimRequest12Actions::HandleRequest), then other todo vtable slots (work/vtowner_big.txt).
Still todo: 822253A8 and 82245DA8 (request 0x1B/0x1A classes, dispatchers 82225350/82245D50 in HandSmall20/32). The edit was blocked by the auto-mode classifier; ask the user before redoing it.
Levers for matching later: closest-miss named functions (work/alldiff.txt); tools/pediff.py lis false positive fix not approved.
Deleted and untracked .trail/learnings files in the tree are not from this session; don't stage them.
