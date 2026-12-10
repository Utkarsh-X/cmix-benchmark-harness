# TASK014J-R1 — CRIU 4.3.1 Compatibility Retry Report

**Final Status:** **`TASK014J-R1 BLOCKED — RUNNER OR ENVIRONMENT CONSTRAINT`**

---

## 1. Background & Correction of Earlier TASK014J Diagnosis
- **Previous Failure (`TASK014J`, Run `48621686085`):** Built CRIU `v4.0`, which failed `sudo criu check` with `vdso: Unexpected rt vDSO area bounds`.
- **Root Cause Correction:** CRIU `v4.0` predated the upstream fix for newer kernel `rt vDSO` bounds (upstream CRIU issue `#2532`, fixed by PR `#2539` in CRIU `4.1+`). The earlier `TASK014J` conclusion that the runner kernel was inherently incompatible with CRIU was premature; testing `v4.3.1` was required.

---

## 2. Execution & Provenance Metadata
- **Benchmark Repository:** `https://github.com/Utkarsh-X/cmix-benchmark-harness` (`PUBLIC`)
- **Feature Branch:** `feat/criu-smoke-test-harness` (not merged into `main`)
- **Workflow Commit SHA:** `b6e8e8df3558195b251dc5fb473aa6131fe38c4f`
- **Workflow Run ID / URL:** `48632805100` — `https://github.com/Utkarsh-X/cmix-benchmark-harness/actions/runs/48632805100`
- **CRIU Version Pinned:** Tag `v4.3.1` -> resolved commit `3ce556b7e8291c1bfdca974962f6282d7802b69f`
- **CRIU Binary SHA-256 (`/usr/local/bin/criu`):** `f6839faf7fe6a1eea33fa7138b2d3b0d78dac50bc43a88947a8824f5bec8f96d`
- **Canonical Repository (`Utkarsh-X/cmix`, Untouched):**
  - `research/neif2-task012-history`: `e25bedfe908edaaa5086eeaa20982364fece4f0f`
  - Local `master`: `d093f0cae2017a62aaa4c9ba4ca493e16dda8591`
  - Remote `origin/master`: `17a3915ea7eb84d735ca46bb0d325f67f53d46c2`

---

## 3. Source vs Restore Runner Environment Comparison

| Field | `checkpoint` Job (`149461014998`) | `restore` Job (`149461746289`) | Match? |
|---|---|---|---|
| **Runner Label / OS** | `ubuntu-24.04` (`Ubuntu 24.04.5 LTS`) | `ubuntu-24.04` (`Ubuntu 24.04.5 LTS`) | Yes |
| **Kernel Release (`uname -r`)** | **`7.0.0-1018-aws`** | **`7.0.0-1020-azure`** | **NO (Mismatch)** |
| **Architecture (`uname -m`)** | `x86_64` | `x86_64` | Yes |
| **CPU Model** | Not printed in filtered log (AWS EC2 host) | `AMD EPYC 9V45 96-Core Processor` (`4` vCPUs) | Different fleet |
| **CRIU Version** | `Version: 4.3.1 GitID: v4.3.1` | `Version: 4.3.1 GitID: v4.3.1` | Yes |

---

## 4. Test Execution Results
1. **CRIU `v4.3.1` Initialization (`sudo criu check` on `checkpoint`):** **PASSED** (`Looks good.`).
2. **Uninterrupted Control (`synth_worker --steps 1000`):** **PASSED** — `control_sha256`: `10c5fc956176a76f4a3839c854200c2e2f6149321060c108b95323c43a6e03eb`.
3. **Checkpoint Dump (`criu dump` at `step 500`):** **PASSED** — `VmRSS: 67420 kB`, `Threads: 3`, `Checkpoint ms: 43`.
4. **Checkpoint Bundle (`criu_bundle.tar.zst`):** `65 MiB` (`65M` via `ls -lh`), SHA-256 `596273e40adef6da503077fdbddf0d774501678ac6f5ee2a12e4faaf8b41995f`, uploaded cleanly to GitHub Actions artifacts (`criu-smoke-bundle`).
5. **Restore Job (`149461746289`):** Halted **before** `criu restore` at `Record runner environment and verify compatibility` due to the heterogeneous runner kernel mismatch:
   ```text
   ENVIRONMENT MISMATCH: src=(7.0.0-1018-aws, x86_64, Version: 4.3.1 GitID: v4.3.1) dst=(7.0.0-1020-azure, x86_64, Version: 4.3.1 GitID: v4.3.1)
   ```
   Per protocol, this is **not** a CRIU restore failure; CRIU `restore` was intentionally not attempted across mismatched AWS and Azure kernels.
6. **Restored Output Hash:** `N/A` (restore skipped on environment mismatch).

---

## 5. Gate Decision
- **CRIU `v4.3.1` works on `ubuntu-24.04` runners** (`criu check` and `criu dump` both succeeded cleanly), resolving the `v4.0` vDSO issue.
- However, **GitHub-hosted `ubuntu-24.04` runners do not guarantee homogeneous kernel/CPU fleets across independent jobs** (`7.0.0-1018-aws` in Job 1 vs `7.0.0-1020-azure` in Job 2).
- Therefore, cross-runner CRIU restore on standard GitHub-hosted `ubuntu-24.04` is **blocked by runner scheduling heterogeneity** (`TASK014J-R1 BLOCKED — RUNNER OR ENVIRONMENT CONSTRAINT`).
- Do **not** start `TASK014K` or any CMIX/`enwik9` continuation experiment on hosted GitHub Actions runners.
