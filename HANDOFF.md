# Handoff (2026-12-07, session 109): build green, 5300 matched (tracker), 2780 functional (+3)
- cTeam functional: CalculateMembersPerEnemy 8216F708 (body word-identical; only the shared float-literal base differs), HigherAssignmentScore 8216F8A8 (3 words: retail calls pB's RetUniqueID first), RetAssignmentScore 8216F968 (literal base).
- Retail pins several float literals off one lis/addi base (820701F0 / 8207047C); ours does a lis per literal. Unsolved: likely blocks every multi-literal function.
- New fields: cEnemyInfo +0x80 m_nMembersPerEnemy, cMemberInfo +0x40 double m_dAssignmentScore.
- New helper: `python -I work/ourdis.py OURVA RETAILVA NWORDS` disassembles our linked copy (VA from build/cd.map).
- Next: AssignMembersToEnemies 8216FA90 (1220 B; sorts with HigherAssignmentScore -> then make it static), AddEnemyWithPosition 8216EA30.
- Use `python -I work/runbuild.py --all --update` / `--fn X --diff`; work/reg.py takes ADDR without 0x; never reg while a --update build runs.
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/, tools/dis.py.
