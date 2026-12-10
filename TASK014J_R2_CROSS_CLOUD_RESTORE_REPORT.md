# TASK014J-R2 — Cross-Cloud CRIU Synthetic Restore Verification Report

**Final Status:** **`TASK014J-R2 BLOCKED — CPU OR USERSPACE COMPATIBILITY FAILED`**

---

## 1. Execution & Provenance Metadata
- **Benchmark Repository:** `https://github.com/Utkarsh-X/cmix-benchmark-harness` (`PUBLIC`)
- **Feature Branch:** `feat/criu-smoke-test-harness` (not merged into `main`)
- **Workflow Commit SHA:** `691bacc90074809bb342fd247a3024f068a730c4`
- **Workflow Run ID / URL:** `48640808665` — `https://github.com/Utkarsh-X/cmix-benchmark-harness/actions/runs/48640808665`
- **CRIU Pinned Source:** Tag `v4.3.1`, commit `3ce556b7e8291c1bfdca974962f6282d7802b69f`
- **Canonical Repository (`Utkarsh-X/cmix`, Untouched):** `research/neif2-task012-history` at `e25bedfe908edaaa5086eeaa20982364fece4f0f`, local `master` at `d093f0cae2017a62aaa4c9ba4ca493e16dda8591`

---

## 2. Source vs Destination Environment Comparison

| Field | `checkpoint` Job (`149489528921`) | `restore` Job (`149490404962`) | Result |
|---|---|---|---|
| **Runner Provider / Host** | Azure (`runnervmdxvd2`) | AWS EC2 (`ip-10-0-133-118`) | Cross-cloud (`ubuntu-24.04`) |
| **Kernel Release (`uname -r`)** | `7.0.0-1020-azure` (`#21~24.04.2-Ubuntu`) | `7.0.0-1018-aws` (`#19~24.04.1-Ubuntu`) | Recorded difference (not auto-blocked) |
| **OS Version** | `Ubuntu 24.04.5 LTS` | `Ubuntu 24.04.5 LTS` | Match |
| **Architecture** | `x86_64` | `x86_64` | Match |
| **CPU Model** | `INTEL(R) XEON(R) PLATINUM 8573C` (`GenuineIntel`) | `Intel(R) Xeon(R) 6975P-C` (`GenuineIntel`) | Different CPU generation |
| **CRIU Version & Commit** | `Version: 4.3.1 GitID: v4.3.1` (`3ce556b7...`) | `Version: 4.3.1 GitID: v4.3.1` (`3ce556b7...`) | Match |
| **CRIU Binary SHA-256** | `852e5cfc7d3dc90550f5db1b244225b8635d6ba8317c5d83e60fe9e56f679774` | `fffb876da3d87117f60b1ab47654e8a429fb4f42ceeeea340e51c07b7aa21832` | Locally built per runner |
| **`sudo criu check`** | **PASS** (`Looks good.`) | **PASS** (`Looks good.`) | Match |

---

## 3. Executable, Userspace Library, and CPU Compatibility Checks

1. **Worker Executable (`/tmp/criu_work/bin/synth_worker`):**
   - Source SHA-256: `b46224bdb894fdcee31536c7d3373d9c946e645cac5b413ceb5fac4d400fa6fc`
   - Destination SHA-256: `b46224bdb894fdcee31536c7d3373d9c946e645cac5b413ceb5fac4d400fa6fc` (**PASS**)
2. **Runtime Shared Library Verification (`ldd (Ubuntu GLIBC 2.39-0ubuntu8.12) 2.39`):**
   - `/lib/x86_64-linux-gnu/libc.so.6`: `755a371e86cc9f564ab54f66140747700fb0a103f698f659f2060f707897e09a` (**PASS** — identical on both runners)
   - `/lib64/ld-linux-x86-64.so.2`: `5fc0940888e9d2e1a00e66d6b1a559c36364ee867683652e1074fa576952cc3f` (**PASS** — identical on both runners)
3. **CRIU CPU Compatibility Check (`sudo criu cpuinfo check -D /tmp/criu_work/cpuinfo`):**
   - **FAILED** — halted before `criu restore`:
     ```text
     Error (criu/arch/x86/cpu.c:274): cpu: CPU xsave size mismatch (2688/11008)
     BLOCKED — CPU COMPATIBILITY
     ```
   - **Cause:** The Azure runner (`Xeon Platinum 8573C`) has a `2,688`-byte CPU `XSAVE` state area, whereas the AWS runner (`Xeon 6975P-C`) has an `11,008`-byte `XSAVE` state area. CRIU `v4.3.1` correctly rejects cross-CPU restoration when `XSAVE` sizes differ.

---

## 4. Checkpoint & Output Measurements
- **Control Output SHA-256:** `10c5fc956176a76f4a3839c854200c2e2f6149321060c108b95323c43a6e03eb`
- **Checkpoint Dump:** `VmRSS: 67360 kB`, `Threads: 3`, **Dump duration:** `51 ms`
- **Checkpoint Bundle (`criu_bundle.tar.zst`):** `65 MiB` (`65M`), SHA-256 `04e9a899c277d0017f93f57cc5daf858723fb5c695c632c7bfb4c7c0b0b5a77e`
- **Restore Duration / Restored Output SHA-256:** `N/A` (stopped before `criu restore` on `BLOCKED — CPU COMPATIBILITY`)

---

## 5. Conclusion
Removing the strict `uname -r` gate and transferring the exact worker executable + shared-library manifest proved that Ubuntu 24.04 userspace (`glibc 2.39`) and CRIU `v4.3.1` (`criu check`) are identical/compatible across the two `ubuntu-24.04` runners, **but cross-job CRIU migration on GitHub-hosted `ubuntu-24.04` runners is blocked at the hardware CPU level** (`CPU xsave size mismatch (2688/11008)` between Azure `Xeon Platinum 8573C` and AWS `Xeon 6975P-C`, and previously `AMD EPYC` fleets).

**Do not proceed to CMIX CRIU integration on heterogeneous GitHub-hosted runners.** Full `enwik9` qualification (`P0` vs `P2`) requires a continuous, non-timeout `>= 32–64 GiB` Linux host/VM per `TASK014H`.
