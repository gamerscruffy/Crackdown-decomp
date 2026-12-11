---
title: "A virtual call through object plus 0x34 in retail asm is the ordinary type check, not an unmodelled interface"
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 1, tokens: 1042 }
id: l-907f6b93
scope: repo
status: active
src: agent
---

## Decided
Calling slot 1 of the vtable at object+0x34 with a class descriptor global is IsA() on the registered-class base. Write pObject->IsA(*g_pClass_X); no new interface is needed.

## Tried and ruled out
Treating that call as an interface that has to be modelled first: the loaded global is a class accessor, so the existing virtual covers it.

## Watch out
Look up the loaded global in src to learn which class is being tested.
In the code: cNonGameBase::IsA, g_pClass_* globals; cCarryChecker::CanCarry.
