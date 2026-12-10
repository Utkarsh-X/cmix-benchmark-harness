# Provenance, Naming, and Credential Security Policy

## 1. Immutable Source & Data Provenance
Every experiment manifest (`results/<experiment_id>/manifest.json`) must record:
- Canonical repository URL (`https://github.com/Utkarsh-X/cmix`) and exact commit SHA
- Research branch name and applied patch SHA-256s
- Compiler, OS, kernel, and CPU feature info
- Input file size and SHA-256, binary SHA-256, and experiment config

## 2. Experiment Naming Convention
`<YYYYMMDD>-<target>-<variant>-<input>-<run_id>`  
Example: `20261210-criu-smoke-synthetic-001`

## 3. Credential Security
- Never commit `.env`, private keys, tokens, or account identifiers.
- GitHub Actions workflows use scoped `GITHUB_TOKEN` only.
- Never use multiple accounts to circumvent GitHub Actions usage limits.
