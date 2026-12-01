# Handoff (2026-12-01, session 19: XDK byte matching, cThread module)
- STATUS: **60/165 MATCH** (was 48/161; 4 rows newly compared). `python -I tools/build.py` (`--update` marks csv). Syntax pass clean.
- TOOLCHAIN CHANGE: no `-EHsc` (retail game code has no EH tables). build.py now rebuilds when xdkenv.py changes. See trail learning "built without exception handling".
- Matched this session: RetTM, DeleteThread, ShutDownThread, SuspendAllThreads, UnlockAccessToThreads, cReadWriteLock::LockWrite/ReleaseWrite, ~cThread/~cThreadSyncEvent/~cMultiThreadingObject (scalar deleting, via objdiff_map), cLog::RetLogList.
- Techniques: `__declspec(noinline)` on function-local-static accessors and LockWrite; `__forceinline` cReadWriteLock helpers; Burn's inline cThread::IsRunning(); operator new/new[] noinline and new[] defined.
- Blocked (callers not decompiled, LTCG specialised): CreateThread, RetThread, AddSystemThread. RetCurrentThread needs TLS +0x20 (other modules' TLS vars at 4/8/20/24). cThreadManager ctor needs _Tree::_Init inlined.
- Left in cThread: ~cThreadManager (IsRunning not inlined, std iterator ++ out of line in retail), LockAccessToThreads (3 words, register scheduling only).
- NEXT: cLog (RetCommitEvent/RetCommittedEvent inline the cThreadSyncEvent ctor that retail calls; OutputString 3 words), then cClass and cString::AppendDirSlash. Re-check the old near misses under no-EH.
- Loop: `build.py --fn Name --diff`, `tools/ourasm.py <mangled>`, retail `tools/ppcdis/target/release/ppcdis.exe orig/default.pe 0xADDR`.
- `tools/xdk_fake_vs2005.ps1` is still untracked: ask the user before committing it.
