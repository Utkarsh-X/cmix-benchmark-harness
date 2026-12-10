# TASK014J — Synthetic CRIU Smoke Test Report

**Final Status:** **`TASK014J BLOCKED — RUNNER OR ENVIRONMENT CAPABILITY UNAVAILABLE`**

---

## 1. Execution Metadata
- **Repository:** `https://github.com/Utkarsh-X/cmix-benchmark-harness` (`PUBLIC`)
- **Feature Branch:** `feat/criu-smoke-test-harness`
- **Canonical Repo (`Utkarsh-X/cmix`):** Untouched (`research/neif2-task012-history` at `e25bedfe908edaaa5086eeaa20982364fece4f0f`)

| Run | Commit SHA | Run URL | Outcome | Failed Step |
|---|---|---|---|---|
| Initial Run (`48621451257`) | `ea31f1ce1be20981b6cb9cb9b4f936eaa597b0b2` | `https://github.com/Utkarsh-X/cmix-benchmark-harness/actions/runs/48621451257` | `failure` (`23s`) | `Install CRIU and dependencies` (`apt-get`: `E: Package 'criu' has no installation candidate` on Ubuntu 24.04 `noble`) |
| Corrective Rerun (`48621686085`) | `c82efc50b29c5a2c3abbc0005be78e7b2ad81f11` | `https://github.com/Utkarsh-X/cmix-benchmark-harness/actions/runs/48621686085` | `failure` (`57s`) | `Fail-closed CRIU capability check` (`sudo criu check` exited with code `1`) |

---

## 2. Observed Runner Specifications (Run `48621686085`)
- **Runner Image:** `ubuntu-24.04` (`ubuntu24/20261129.29`, Runner `2.338.2`)
- **OS & Kernel:** `Linux runnervmdxvd2 7.0.0-1020-azure #21~24.04.2-Ubuntu SMP PREEMPT Tue Nov 10 01:36:36 UTC 2026 x86_64`
- **CPU:** `AMD EPYC 9V74 80-Core Processor`, `4` vCPUs
- **Memory & Swap:** `15Gi` RAM (`14Gi` available), `3.0Gi` Swap
- **Disk:** `/dev/root` `145G` total, `60G` used, `85G` free (`42%`)
- **CRIU Version Built:** `4.0` (`GitID: v4.0` from `https://github.com/checkpoint-restore/criu.git`)
- **`ptrace_scope`:** `1`

---

## 3. Exact Failure Evidence (`sudo criu check`)
```text
Warn  (criu/kerndat.c:1637): CRIU was built without libnftables support
Error (criu/vdso.c:381): vdso: Unexpected rt vDSO area bounds
Error (criu/vdso.c:613): vdso: Failed to fill self vdso symtable
Error (criu/kerndat.c:1906): kerndat_vdso_fill_symtable failed when initializing kerndat.
Error (criu/crtools.c:263): Could not initialize kernel features detection.
```

---

## 4. Root Cause Analysis & Gate Outcome
1. **Ubuntu 24.04 (`noble`) Dropped `criu`:** Initial run `48621451257` failed in `apt-get` (`E: Package 'criu' has no installation candidate`).
2. **Kernel `7.0.0-1020-azure` vs CRIU `v4.0` vDSO Incompatibility:** After building CRIU `v4.0` from source in corrective run `48621686085`, `sudo criu check` failed immediately because CRIU `v4.0` (`criu/vdso.c:381`) cannot parse the `rt vDSO` memory layout of the `7.0.0-1020-azure` kernel on GitHub Actions `ubuntu-24.04` runners.
3. **Fail-Closed Verification:** Because `sudo criu check` failed, the `checkpoint` job aborted before `synth_worker` or `criu dump`, and the `restore` job was skipped. No checkpoint bundle or output hashes were produced (`N/A`).
4. **Gate Decision:** Do **not** proceed to CMIX CRIU integration on `ubuntu-24.04` with CRIU `v4.0`. Any future CRIU retry requires either testing a newer CRIU release (e.g., `v4.1+` / `criu-dev` with Linux 7.0 vDSO support) or a runner kernel/OS image explicitly compatible with CRIU.
