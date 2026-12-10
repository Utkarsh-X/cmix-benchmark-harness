# Resource and Artifact Policy

## 1. Runner Constraints
- GitHub-hosted Linux runners (`ubuntu-24.04`) are used only for bounded experiments (`<= 6h` job limit; smoke tests `< 15 min`).
- Every job must record actual `lscpu`, `free -h`, `df -h`, OS/kernel, and timeout settings.

## 2. Artifact & Checkpoint Hygiene
- Verify free disk (`df -h`), artifact size limits (`10 GB` max per Actions artifact), and retention (`7 days` for transient checkpoints) before uploading.
- Never commit checkpoints or large outputs to Git.
- Never delete unique experiment outputs before their SHA-256 hashes and provenance manifests are recorded.
