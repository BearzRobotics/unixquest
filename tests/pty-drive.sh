#!/bin/sh
# Test helper: run COMMAND on a pseudo-terminal (util-linux `script`) and type at it.
# Usage: pty-drive.sh WARMUP_SECONDS COMMAND [SECONDS_TO_WAIT_AFTER PRINTF_PAYLOAD]...
# Prints everything the program wrote, carriage returns removed. A 60 second
# limit stops a stuck session. Payloads are printf formats, e.g. 'exit\n' or '\003'.
warm=$1; cmd=$2; shift 2
# `script -c` starts the command through $SHELL. If that is dksh (a user's login
# shell), the dksh wrapper stays in the same process group as the command and ends
# on the test's Ctrl-C, and `script` then closes the terminal under the command.
# Pin a shell that runs the command directly (found on FenrirOS, 2026-12-21).
wrapper=$(command -v bash || command -v sh)
( sleep "$warm"
  while [ $# -ge 2 ]; do printf "$2"; sleep "$1"; shift 2; done
) | SHELL="$wrapper" timeout -s KILL 60 script -qefc "$cmd" /dev/null | tr -d '\r'
