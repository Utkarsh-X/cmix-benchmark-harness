# Scope and Non-Goals

## Scope
- Bounded synthetic CRIU checkpoint/restore verification on Linux runners.
- Reproducible CMIX/NEIF orchestration referencing immutable `Utkarsh-X/cmix` commit SHAs.
- Process/system resource monitoring (`VmRSS`, `VmSwap`, `pswpin`/`pswpout`, disk usage, wall time).
- Lightweight provenance manifests and independent verification records.

## Non-Goals
- Not a second canonical CMIX source repository.
- Not for running prolonged `enwik9` jobs on 6-hour GitHub-hosted runners.
- Not for storing multi-gigabyte checkpoints, archives, binaries, or corpus files in Git history.
- Competitor compressors (`competitors/`) must process the same original corpus through their own production pipelines, never NEIF-internal streams unless explicitly compatible.
