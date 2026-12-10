#!/usr/bin/env bash
set -euo pipefail
echo "=== Runner Environment ==="
uname -a
uname -r
cat /etc/os-release
ldd --version | head -n 1
lscpu | grep -E 'Model name|Vendor ID|CPU\(s\)|Flags' || true
free -h
df -h / /tmp || df -h
criu --version || true
cat /proc/sys/kernel/yama/ptrace_scope || true
