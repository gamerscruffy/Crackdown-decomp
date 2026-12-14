---
title: "The network middleware was compiled for size, unlike the game code"
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 1, tokens: 1898 }
id: l-da6e2968
scope: repo
status: active
src: agent
---

## Decided
- Turn on size optimisation for the network middleware file and keep its lock methods out of line; with both, all seven functions match retail.

## Tried and ruled out
- Default speed flags: compares land in cr6 instead of cr0, and the lock methods inline into their callers.

## Watch out
- Signs of a size-built module: compares into cr0, several exits branching to one shared epilogue, small callees left as calls. Try this before reshaping source.
In the code: #pragma optimize("s", on) in src/middleware/network/CNetworkManager.cpp (CNetworkManager, CNetworkLock).
