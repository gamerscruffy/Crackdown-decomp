# Handoff (2026-12-01, session 32: functional -> matched sweep)
- STATUS: **158 matched** (was 151), 48 functional. `python -I tools/build.py`.
- Wins: cString(float)/(unsigned) moved to cStringNumCtors.cpp built /GL- (frame 0x70); cHashTable::Insert indexes
  m_aLists[nReduced] twice; TryWaitOn `? true : false`; list<cLog*>::_Insert pinned noinline (AddNewLog);
  objdiff_map: cStringc(const cString&), list-node allocate (823C6508), cMutex::TryToLock() overload.
- Near misses: cParser::InitString (1 word: ctor return reg), OutputString (sthx order, ruled out), CreateDir
  (branch scheduling), LockAccessToThreads (load/store order), cMemoryBlock::Allocate (r28/r29 swap), ThreadEntry (TLS 0x20).
- list<T*>::_Insert (82384160, 823844B8): see trail learning "Retail's list insert inlines the size check..." before retrying.
- Blocked on callers: cRandGen ctors, cVector::push_back (no out-of-line copy in our partial program).
- NEXT: OutputClassList / RetIDToClassMap (map const_iterator _Inc out of line), or start a new module.
