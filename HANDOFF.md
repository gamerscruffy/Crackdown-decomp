# Handoff (2026-12-04, session 80 end): build green, 5214 matched / 2583 functional (committed)
- Particle module this session: manager WaitBufferRange 825E4688, LockParticles 4768, ReserveParticles 48D0, SpawnParticleEffect 3AD8, TerminateLowestPriorityInstance 3D08, LoadParticles 4298; instance ctor 5040, AllocNodes 5278, FreeNodes 5448, CreateNode 5550, Synchronise 5B38, SetMatrix 8229AE88, deleting dtor 822052C8; resource ctor 6100, dtor 6180, Release 825DCF68, handler Load 5F78, PFXResource ctor 825A7118; holder dtor 825E6D28 (MATCH).
- New files: cParticleEffectInstance.cpp, ParticleEffectParent.h, particleeffectdata.h, cparticleeffectdatastream.h, nodes/cParticleEffectNode.h/.cpp. cParticleEffectResourceHolder (now : cNonGameBase, vector of names +0x100, m_fDefaultPriority +0x110) lives in cParticleEffectResource.cpp.
- Next: resource FixupNode 825E69E0 (Burn: FixupNode(stream, sync_list, NodeConstructInfo{Index,Size,Block}*, node_index*), returns sync_list end; null node_index -> local counter), then Fixup 825E6350 (1676 B).
- Holder HandleAttributes 825E6E00: needs retail 82712760 (attribute GUID -> resource lookup that also outputs the resource name); identify it first.
- Instance: Update 825E5668 (880 B, Burn Attributes struct), Render 59D8 (device global 82D07F9C owner, node slot +0xC, 825F0BC0, 825E6B58), parent FindBone 825E70F0 (character/bone types).
- Blocked: 825E5C40 / 5D30 / legacy NotifyAll825E5CB8 = "parent deleted" listener on unwritten event system (827101E0, event 831A4688). GetTexture 4510, AttachParticles 4468.
- Resource ctor 825E6100 matched only while it had one caller; retail folds owndata=true into it with both callers, ours does not (functional).
- AllocNodes skips Mesh/SubMesh entries by raw size (8, 0x1C): TODO typed member.
- Uncommitted, not ours: tools/xdk_fake_vs2005.ps1 and 10 .trail/learnings deletions: do not stage them.
