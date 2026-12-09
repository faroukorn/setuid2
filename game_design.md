# Game design: Environment Variables and Set-UID Programs

## Source material

Adapted from SEED Labs' "Environment Variable and Set-UID Program Lab"
(Wenliang Du). See `ATTRIBUTION.txt`.

## Level summary (20 points total)

| # | Level | Type | Points | Core skill |
|---|-------|------|--------|------------|
| 0 | Introduction | INFO | - | Orientation |
| 1 | Get Access | ACCESS | - | Sandbox access |
| 2 | Task 1 | TRAINING | 1 | `printenv` / `env` |
| 3 | Task 2 | TRAINING | 2 | `fork()` env inheritance |
| 4 | Task 3 | TRAINING | 2 | `execve()` envp semantics |
| 5 | Task 4 | TRAINING | 1 | `system()` env inheritance |
| 6 | Task 5 | TRAINING | 2 | Set-UID inherits caller's env |
| 7 | Task 6 | TRAINING | 5 | PATH hijack of `system("ls")` |
| 8 | Task 7 | TRAINING | 5 | Shell-metacharacter injection via `system()` |
| 9 | Task 8 | TRAINING | 2 | Capability leaking after `setuid()` |

**Total: 20 points**, matching the requested 20-point grading scale.
Hint penalties on each level range from -0.5 to -2 points, scaled to
that level's own point value (cheap hints on low-value levels, steep
hints on the two 5-point exploitation levels).

> **Change note:** an earlier version had a ninth task on `LD_PRELOAD`
> and secure-execution mode (4 pts). It was removed; its points were
> redistributed to the PATH-hijack (4 → 5), shell-injection (3 → 5) and
> capability-leaking (1 → 2) tasks, and the later tasks were renumbered.

## Anti-cheating design: per-sandbox flags

Every flag is backed by an APG variable (`variables.yml`), generated
fresh for each sandbox:

- Task 1 only: a random token (`TRAINING_ID`) is exported as an
  environment variable system-wide by
  `/etc/profile.d/99-training-env.sh`. That's the task itself (read an
  env var), so presetting it is correct here.
- Tasks 2-4: each task's own program (`task2_fork_env.c`,
  `task3_execve_env.c`, `task4_system_env.c`) calls `setenv()` on its
  own token **internally**, immediately before doing the
  fork/execve/system call it's demonstrating. The token is never
  exported in the student's shell, so a plain `env`/`printenv` shows
  nothing — the student has to actually compile and run (or read) that
  specific program to see its flag.
- Task 5: the token is embedded in `task5_setuid_printenv.c` and only
  printed when `geteuid() == 0` — i.e. only once the student has
  correctly completed the Set-UID step. Running the plain, non-Set-UID
  binary prints nothing.
- Tasks 6, 7: a random token is written into a root-owned file
  (`/root/protected_task6.txt`, `/root/protected_task7.txt`, mode 0600)
  that the student's own account cannot read. The only way to read it
  is to actually carry out the PATH hijack / shell-injection attack
  against that sandbox's own vulnerable Set-UID binary.
- Task 8: a random token lives in `/root/.task8_secret` (root-owned,
  mode 0600 — **not** compiled into the given source, so `cat`-ing
  `task8_capleak.c` reveals nothing). The vulnerable program can only
  read it during the brief window it is genuinely running as root,
  before it calls `setuid()` to drop privilege; the token only appears
  appended to `/var/lib/task8/protected.txt` after the student actually
  triggers the capability-leak write.

> **Fixed bug:** an earlier version of this package exported all of
> `LAB_TOKEN_T2`...`LAB_TOKEN_T5` at login (same mechanism as Task 1),
> and separately compiled Task 8's secret directly into its given `.c`
> source. Both let a student get 5 of the then-9 flags with a single `env`
> or `cat`, no exploitation required. Fixed as described above — if you
> add further environment-variable or source-reading tasks, keep the
> secret inside the task's own compiled program logic, never in a shell
> init file or as a plaintext literal in source handed to the student.

Because training.json's `answer_variable_name` points at these same
variable names with `variant_answers: true`, the CyberRangeCZ Platform
compares each submission against that specific sandbox's generated
value, not a shared static string.

## Why students don't get ordinary sudo

Several of these tasks are graded by exploiting a Set-UID binary to
read a file the student's own account cannot read. If the student
account had blanket sudo (as the stock SEED VM normally does for
self-study), they could simply `sudo cat` the flag and skip the
exploit entirely. This training instead grants the student exactly one
scoped privileged operation -- `sudo /usr/local/sbin/make_setuid_root
<owner> <path>` -- which only lets them turn a file they compiled
themselves, under their own lab directory, into a Set-UID binary owned
by `root`. See
`provisioning/files/make_setuid_root` for the exact restrictions.

**Before releasing this to students**, provision one sandbox and run
`sudo -l -U seed` on it to confirm no broader sudo grant survived from
the base SEED image (the playbook attempts to strip the common
`NOPASSWD: ALL` grant automatically, but double-check).

## Topology

A single host (`seed`), since every task in this lab is a local
privilege-escalation exercise with no second "victim" machine or
network attack path -- unlike a network-recon scenario such as
`library-junior-hacker`. See `topology.yml` for the placeholder image
name to replace with your platform's actual SEED image.
