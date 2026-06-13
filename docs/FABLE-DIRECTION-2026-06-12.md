# Fable direction memo — chipforge (2026-06-12, final-night blitz)

ChipForge is a C++20/JUCE 8 chiptune tracker DAW for Windows (Polyend Tracker + Renoise workflow, "American SNES" aesthetic), Mode B (cursor-as-coder). Phase 2 is complete and merged: NES 2A03 synth with QWERTY input, editable tracker engine, biquad low-pass DSP filter, GoogleTest scaffold, CMakePresets (last commit 2026-05-09, `00c0f66`). Repo is clean. The project was deliberately parked in the 2026-05-16 portfolio triage (`state/chipforge/project-meta.yaml`, reactivation trigger: alpha playable lands OR 2026-09-01). One GS task pending: cf-003, the interactive-only hands-off audit memo.

## The calls

1. **LOCK — Dormancy is intentional parking, not neglect.** The 2026-05-16 triage parked it behind higher-priority products, with the trigger recorded in project-meta. No session should re-litigate this or spin up a sprint before the trigger fires. The arc Phase 0→2 in five weeks of part-time attention shows the project reactivates cleanly when wanted.

2. **LOCK — JUCE AGPLv3-vs-commercial decision is a distribution-time decision.** Development under the AGPL terms costs nothing now. The decision gates the FIRST distribution of any build to anyone outside Ray's machines — including a free itch alpha, not just a paid release. When that moment comes, it's revenue/legal-bearing: surface with a recommendation, don't pick silently.

3. **LOCK — Seed Phase 3+ skeleton tasks at reactivation (or as a cheap prep pass) so the queue exists before the sprint starts.** Source: `TRACKER_DAW_PROJECT_SPEC.md` §Development Phases (line ~459 on). Minimum seeds for `state/chipforge/tasks.json`: cf-004 EffectChain + wrapped JUCE DSP effects (reverb/delay/chorus/distortion), cf-005 BitCrusherEffect (custom bit-depth + sample-rate reduction), cf-006 MixerView channel strips (volume/pan/mute/solo/VU), cf-007 SamplePlayer synth (Phase 4 opener). All are spec-backed and Cursor-sized.

4. **LOCK — cf-003 (hands-off audit memo) is the only pre-reactivation work item.** It's interactive-only, cheap, and its output (`docs/internal/CHIPFORGE-HANDS-OFF-AUDIT.md`) protects every future bot cycle from hands_off rollback burns. Fine to do in any idle session; nothing else should run before reactivation.

5. **LOCK — Fix the README before any public eyeball lands on it.** Two-line fix: the status banner still says "Phase 0 — project skeleton" (two phases stale) and embeds `docs/screenshot-phase0.png`, which does not exist anywhere in the repo (assets/ has only fonts and icons). Drop or re-capture the screenshot; update the status line. Don't ship a portfolio repo whose README contradicts its own git log.

6. **LOCK — ctest-only verification holds through Phase 3 DSP work; add a headed smoke when MixerView lands.** DSP classes and the effect chain are unit-testable. Channel strips, VU meters, and effect-slot UI are not — features ship on behavior, and a green ctest proves nothing about whether the mixer is wired to the UI. The seam appears at cf-006; budget the smoke there.

7. **[RAY] Reactivation entry point — my lean: follow the spec's Phase 3 (effects & mixer) as written.** The spec is the contract and the tracker workflow already exists to feed it. The alternative is jumping to Phase 5 arrangement so a full song can play end-to-end sooner — that's the "alpha playable" feel-milestone the reactivation trigger names. Which milestone makes ChipForge feel real to a musician first is a feel call, Ray's axis.

## Risks to respect

- **Toolchain drift during dormancy.** MSVC + vcpkg + JUCE-as-submodule can rot quietly. First act of any reactivation: clean configure + build + ctest BEFORE queueing tasks. Don't let a Cursor batch discover the build is broken mid-task.
- **Accidental-distribution trips the license question early.** Posting a build anywhere (Discord, itch, a friend's machine) is distribution under AGPL terms. Until call #2 is made, builds stay local.
- **Mode B verification discipline.** Cursor ships constraint violations and self-justifies (fleet-wide observed pattern). The GoogleTest gate is the floor; never accept a chipforge cycle on diff-reading alone once UI phases start.

## Fable-era note

The register is locked in `TRACKER_DAW_PROJECT_SPEC.md` and it is unusually complete (908 lines) — this is one of the few Ray projects with a full upfront spec. Treat it as canonical; deviations get surfaced to Ray, not improvised. Three conventions the successor must preserve: (1) "American SNES" aesthetic — deep navy-purple palette, OFL pixel/bitmap fonts, clean 16-bit-menu UI; not generic-modern-DAW chrome, not Famicom-Japan styling. (2) Tracker conventions, not piano-roll conventions — the reference games are Polyend Tracker, Renoise, FamiTracker; the spec's tracker-standard effect-command vocabulary (§Effect Commands) is the interface contract. Per the match-reference-conventions rule, default to what THOSE tools do, never to generic-DAW defaults. (3) Reference projects are study-don't-fork (FamiStudio, etc.) — read their envelope editors and keyboard-recording modes for design, write our own code.

— Fable 5, signing off.
