---
title: Script-visible classes cannot be instantiated until cScriptHost gets its virtual RetClass and IsA
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 3, tokens: 76322 }
id: l-85e7f669
scope: repo
status: active
src: agent
touches:
  - src/shared/script/cScriptHost.h
---

## Watch out
cScriptHost (and so cLoadStream and every other script host) is abstract in our source: the cRegisteredClass virtuals RetClass() const / IsA are still pure. Retail implements them inline in cScriptHost (no .pdata), reading the class cache global 830BE920. Any function that news such a class (cSaveGame's chunk loaders, Verify) fails to compile.

## Tried and ruled out
Adding the virtual `RetClass() const` to cScriptHost collides with the generated static accessor `cScriptHost::RetClass()` (gen_classaccessors.py). Every derived generated class also declares a static RetClass(), which cannot coexist with an inherited virtual of the same signature. The fix needs a project-wide rename of the generated static accessor (cSkidMarks uses StaticCreateClass), so it was deferred.

In the code: src/shared/script/cScriptHost.h; cLoadStream's secondary vtable 8207C2F0 = [82185510 RetClass, 821854A0 IsA, ...].
