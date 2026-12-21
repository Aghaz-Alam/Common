# AV Planner Triage: Lifecycle and Ownership

_Branch: `av-dev-l2pp-2` · Prepared: 2026-12-01 · Scope: own commits from the last 6 months_

## Summary

In triage, the job is to find out why a requirement gap or failing test exists, decide whose problem it is, and fix it personally only when the fault is in the **test, scenario manifest, traceability link, or disable/stage entry**.

None of the 22 commits from the last six months changed product (planner) source code. Every change was to tests, scenario manifests, BUILD files, or one test-tool config. When the cause was in product code, the work was investigation and a hand-off to the owning team. That is the line between support work and code we own.

---

## 1. The triage lifecycle and what we own at each stage

### Stage 1: Detect the gap (we own this)

- Each day, compare the Quality Console views for AV Planner (system-level, element-level and safety requirements, plus the test plans) against the day before.
- Track the comparison in the "SLR NEW / SLR OLD / Comment" sheet. Mark new gaps red and add a comment. Mark closed gaps green and remove them.
- **We own:** an accurate gap list.
- **We don't own:** why the gap appeared.

### Stage 2: Look up the requirement (we own the lookup, not the content)

- Open the requirement in Codebeamer to see what it expects, which test verifies it, and its status (unverified, failed, stale, or verified only through a linked requirement).
- **We own:** reading and interpreting it correctly.
- **We don't own:** the requirement text. If it is wrong or unclear, the requirement author fixes it.

### Stage 3: Reproduce and diagnose (shared; we lead)

- Run the linked test (`dazel test`, PacSim, gtest) and read the logs.
- Check history: who disabled the test, which commit broke it, and whether it passes on the latest code (ToT).
- **We own:** the diagnosis.
- **We don't own:** the product code we read along the way.

### Stage 4: Decide who owns the fix (we own this decision)

This stage answers the recurring question: _did the product change for a valid reason so the test should change, or did the test catch a real product bug?_

| Root cause | Who fixes it |
|---|---|
| Test setup, scenario manifest, thresholds or timing don't match the requirement | **Us** |
| Missing or wrong requirement link in a test (traceability) | **Us** |
| Test is disabled or staged but now passes on ToT | **Us** (re-enable it) |
| Product behaviour breaks the requirement (a regression) | **Owning feature team.** We file or attach a bug naming the commit that caused it |
| The requirement itself is wrong or ambiguous | **Requirement or system owner** |
| CI, platform or infrastructure problem | **Infrastructure or CI owner** |

**Rule of thumb:** if the test's inputs no longer represent the requirement, fix the test. If the inputs are valid and the product output is wrong, it is a product bug. Hand it off rather than patch it.

### Stage 5: Fix (ours only for the "Us" rows above)

- Make the test, manifest, traceability link, or BUILD change and send it for review.

### Stage 6: Verify and close (we own this)

- Confirm the test passes.
- Wait for the nightly run to refresh Quality Console, then mark the gap closed in the sheet.
- For handed-off bugs, track the bug and re-check after the owner's fix lands.

---

## 2. Investigation and support only (no code of ours involved)

| Item | What we did | Who owned the fix |
|---|---|---|
| Two U-turn stage exception | Traced it to product commit `f76b33c6d816b2` and recommended filing a bug | Behavior planner owners. Our only change, `c98db6dda2df6`, was to the test's completion check |
| Bug 5604691 (laguna PDK 6.5 disable) | Found the real cause was the test manifest's pass criterion, not a platform or planner problem | Diagnosis and recommendation only |
| Requirement lookups (e.g. `GID-TSTCAS-6500509`, `GID-AV_REQ-7685614`) | Explained what each requirement expects and how it is verified | No code change |
| Removing the enums (Sept 30 investigation) | A product header/source change made during an investigation | **Not in our commit history.** Either it never landed or someone else submitted it. Check before calling it our change |

---

## 3. Code we personally changed (all test-side)

### Re-enabled or unstaged tests that pass on ToT (BUILD only)

| Commit | Date | Title |
|---|---|---|
| `5781e601a4173` | 2026-11-19 | [Parking Planner] Enabling parkoutAngled_Batch Test |
| `bb9ff5cf86449` | 2026-10-30 | [BP] Enable stopAtEntry test |
| `b052e9a3f95d4` | 2026-07-28 | [AEB] Enable AEBAbortActiveEventsDIAfterActuation test |
| `8e42f039234fd` | 2026-07-06 | [AEB\|TSA] Unstage SLR and AEB tests passing on ToT |
| `ab8880a0eb7cb` | 2026-06-28 | [AEB] Unstage AEB & ABSM Test |
| `d89fe746d932b` | 2026-06-11 | [AEB] Unstage disabled PacSim tests passing on TOT |
| `d8f60af0f4704` | 2026-06-03 | [AS Common] Unstage SimulatorTest on QNX monaco drive |

### Fixed test scenario logic or manifests

| Commit | Date | Title |
|---|---|---|
| `eeec36d0b097d` | 2026-10-30 | [BP] Fix laneChangeAbortLossGapL1 lane change trigger timing |
| `486fe9afe5501` | 2026-10-30 | [BP] Fix EVAC nav-map input in evac_end and eesf_evac |
| `63b1d5d061bd1` | 2026-10-07 | [BP] Restore wmLaneSplitRequirementTest split checks |
| `c98db6dda2df6` | 2026-10-05 | [AV_PLANNER] Fix two-U-turn retrace completion status |
| `ff2fb86f8f12e` | 2026-07-09 | [LSS] Fix maxLaneDepartureOnSolidLine end-of-actuation alignment |
| `fc0e36f77c0d5` | 2026-06-29 | [SSM] Fix SSM_Degradation_AES timeout with req-aligned SEH manifest |
| `d489ffafe41ca` | 2026-06-18 | [SSM] Fix EESF AEB PacSim tests for CL 825626 crossing feasibility |
| `fb13cd53bc7ed` | 2026-06-08 | [LSS] Fix ELK DashedCenterline NCAP 2026 lane-keep thresholds |
| `5e5fcf44ba57b` | 2026-05-29 | [TSA] Fix Test slrCWASimplePedestrianMoving |

### Added or fixed requirement links in tests (traceability)

| Commit | Date | Title |
|---|---|---|
| `4dea9fc15027e` | 2026-11-03 | [BP] Link mergeHandlerNeedOverTake test to GID-AV_REQ-7608917 |
| `1ea5b5a588434` | 2026-11-03 | [BP] Fix L2pp SpeedAdaptationDriverThrottleInput traceability |
| `56f7503076271` | 2026-10-26 | [AV Planner] Link safety prediction tests to planner SSRs |

### Fixed unit test setup or compilation

| Commit | Date | Title |
|---|---|---|
| `e069d01cdb6fc` | 2026-09-29 | [BP] Fix behavior planner test setup |
| `f145c6723f860` | 2026-10-08 | [BP] Compile the non-speed-bump lane property test unconditionally |

### Test-tool config

| Commit | Date | Title |
|---|---|---|
| `fe9e911730c27` | 2026-07-02 | [AEB] Enable tiered braking for CPM PacSim tests (`tools/active_safety/CPM/amends/enable_cpm_actuations_v2.app-config.json` plus BUILD) |

### Uncommitted work in progress (test-only)

- `src/dwdriveav/dw/planning/speeddecider/tests/GapSelectorTests.cpp` (+43 lines)
- `src/dwdriveav/dw/planning/speeddecider/common/test/SpeedDeciderObstacleManagerTests.cpp` (+50 lines)
- `src/dwdriveav/dw/planning/speeddecider/common/test/TrafficFlowManagerTests.cpp` (+55 lines)

---

## 4. What this means for accountability

- If one of our commits breaks something, **we own the test's behaviour**: a wrong threshold, timing, manifest value, or requirement link.
- **We don't own planner behaviour.** Product regressions belong to the feature team that made the product change.
- **Caution:** a re-enabled test that later fails on another platform comes back to us first, because our commit is the one that exposed it on that platform.
