# Handoff (2026-12-01, session 38: gamemanager prototypes + cClass accessors)
- STATUS: 501 matched, 83 functional, no regressions (`python -I tools/build.py`).
- NEW tools/classaccessors.py lists retail's 228 cClass accessors (new + cClass ctor 8237D588);
  tools/gen_classaccessors.py writes one stub .cpp per retail __FILE__ (provisional name `<cls>::RetClass`).
  8 are static initialisers (accessor __forceinline'd, result in g_pClass_<cls>; objdiff_map entries).
- NEW gamemanager: cGamePrototype (8238B4F0/B5A8/B610), MakePrototype factories (all MATCH), cPlayerStart::MakeNew.
  Stand-ins: rws/attributes.h, gameobjectmanager/cObjectPrototype.h (cNonGameBasePrototype provisional).
- TODO accessors not generated (file existed): game types 8238BC28..8238FC20 (add RetClass to their headers;
  class size 0x2C0+ = derive from cGameManager), cPlayerStart 8238C3F0. One generated accessor still DIFFs (`build.py`).
- STL map entries named functional (thread map operator[]/insert/_Insert/lower_bound): inlining-budget diffs only.
- NEXT: finish above, then GOM bases (82393830 cObjectPrototype ctor, 823988F0 44-caller entity base).
