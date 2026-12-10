# cmix-benchmark-harness

Clean, reproducible benchmarking, resource monitoring, and CRIU checkpoint/restore harness for CMIX / NEIF 2.0 research.

## Architecture & Canonical Source Separation
- **Canonical Compressor Repository:** [`Utkarsh-X/cmix`](https://github.com/Utkarsh-X/cmix) (checked out at an immutable commit SHA for every experiment; never forked or modified here).
- **This Repository:** Holds orchestration scripts, resource monitors, CRIU smoke tests, competitor harnesses, and lightweight JSON/CSV result manifests.

## Directory Layout
- `.github/workflows/` — Bounded CI workflows (starting with synthetic CRIU checkpoint/restore verification)
- `criu_smoke_test/` — Deterministic multi-threaded C process + cross-job CRIU dump/restore test
- `scripts/` — Runner environment telemetry, SHA-256 verification, and monitor utilities
- `configs/` — Pinned canonical commit references and P0/P2 policy configurations
- `benchmark/` — Production benchmark wrappers (enabled only after smoke tests pass)
- `competitors/` — Isolated competitor harnesses (kept strictly separate from NEIF internal streams)
- `results/` — Experiment manifests (`manifest.json`) and lightweight summaries
- `docs/` — Scope, provenance, resource/cost, and credential security policies

## Quickstart
See `docs/PROVENANCE_AND_SECURITY_POLICY.md` and `criu_smoke_test/` for bounded verification instructions.
