#!/usr/bin/env bash
set -euo pipefail
echo "=== Runner Environment ==="
uname -a
lscpu | grep -E 'Model name|CPU\(s\)|Flags' || true
free -h
df -h / /tmp || df -h
criu --version || true
cat /proc/sys/kernel/yama/ptrace_scope || true
