# CLAUDE.md: JungleFlasher decompilation workbench

Decompiling JungleFlasher 0.1.96 (mixed-mode MC++, VS .NET 2003, .NET 1.1) into MC++ source whose
compiled IL is identical to the release's, function by function.

## Status

Where the work stands, what is done and proven, and what is next: `docs/STATUS.md`. Read it at the start
of a session, and keep it current when a phase ends or a modification is made.

## Starting a session

1. Make sure the XP VM's runner is up: `.\vm\vm.ps1 'cl'` should print `cl`'s banner. If it times out
   with "not picked up", ask the user to open `Z:\GitHub\JungleFlasherDecomp\vm\runner.cmd` in the VM.
2. `work/` (the reference, IL, ILSpy's C#, the venv) persists on this PC; regenerate it with `build.ps1`
   and `decompile.ps1` (docs/WORKBENCH.md) only if it's missing. The build itself needs only `src/`.
3. Rebuild and match to see where things stand (docs/WORKBENCH.md, "The XP VM"): the summary and the progress
   table at the top of the match report.

On the branch `vs2010`, the build is VS 2010 on this PC (docs/WORKBENCH.md, "The VS 2010 build"), so step 1
isn't needed, and `match_il.py` can't read its builds yet (docs/STATUS.md).

## Commits

- **Never commit without the user's approval** (the user's rule, 2026-12-08). When a piece of work is
  done (a phase in `docs/PLAN.md` or `docs/DECOMPILATION.md`, or a task the user gave), say so, show
  what would be committed, and ask; commit only after the user says yes to that commit. Approval of a
  plan or a task is not approval to commit it, and one approval covers one commit. Until then, leave the
  changes uncommitted. No commits per function, per batch or per session.
- **No new branches unless the user explicitly asks for one** (the user's rule, 2026-12-09). The user is
  the only one working here: make changes on `master`, not on a feature branch, whatever the task,
  phase or modification (phase E step 5's "modify on a branch" included).
- The repository is private and stays that way: `src/` is a reconstruction of JungleFlasher's source
  (designer code and field declarations included) and, since the user chose a self-contained project
  (2026-12-08), the data it builds from: the forms' `.resx`, the byte arrays and data tables and the
  Win32 resources. `work/` (the reference, IL, decompiled
  C#, the venv, the builds) is git-ignored and never committed.
- Commit messages end with a `Co-Authored-By: <model name> <noreply@anthropic.com>` trailer naming the
  model in use.

## Where things are

- `README.md`: the project's front page (what it is, its status, how to build it). Keep it short and
  plain; the workbench's details go in `docs/WORKBENCH.md`.
- `docs/STATUS.md`: what is done, how it was proven, the modifications to `src/`, and what is next.
- `docs/WORKBENCH.md`: what the workbench is, how to build and run everything, the XP VM.
- `docs/DECOMPILATION.md`: the plan for matching the whole program, the per-function workflow and the
  playbook of rules for writing MC++ that VS .NET 2003 compiles to the reference's IL. Start there.
- `docs/ANALYSIS.md` §8: what the pilot found, in detail. `docs/PLAN.md`: the overall plan.

## Environment

- **XP VM** (VMware Workstation): VS .NET 2003 with `cl` 13.10.3077 (RTM, the exact compiler
  JungleFlasher was built with), the .NET 1.1 SDK and Python 3.4. The user's `D:\Documents\GitHub` is
  `Z:\GitHub` in the guest. `.\vm\vm.ps1 '<command>' -TimeoutSec N` runs a command there with the
  workbench as its current directory and returns its output and exit code.
- **Host:** Python is `work\venv\Scripts\python.exe` (dnfile etc.); ildasm and ilasm paths are in
  `build.ps1`; IDA Pro 9.4 is installed (headless only). VS 2010 (`cl` 16.00.30319.01, RTM) is
  installed here too: on the branch `vs2010`, `src\JungleFlasher.sln` is a VS 2010 solution, built on
  this PC, not in the VM (docs/WORKBENCH.md, "The VS 2010 build").
- **Editing `src/`:** the sources are Windows-1252 with mixed CRLF and LF line endings (`Form1.h` has
  both). Change them byte for byte (the venv's Python, binary mode): Git Bash's `sed -i` strips every CR,
  and the Edit tool refuses files that aren't UTF-8.
- **Inputs:** the release and the de4dot build on `Y:` (paths and SHA-1s in docs/WORKBENCH.md).
- Write files that contain backslashes (`.cmd` scripts, Windows paths) with the file tools, not with
  shell `printf`/heredocs: those have turned `\b` and `\e` into control characters before.

## Rules

- **Files the program writes keep their format** (the user's rule, 2026-12-09): a modification doesn't
  change the format of what JungleFlasher writes to disk, e.g. the key database's CSV export, header
  included. Ask before changing anything that ends up in such a file. The log's (`jf.log`) session
  banner saying JungleFlasherEx 0.1.97 is the user's OK (2026-12-09).
- **"Matching" means** (user's words): identical to the deobfuscated code/IL, "so we know we're not
  breaking things". Readability and C#/C++ cleanup come later.
- Never run the original or the rebuilt JungleFlasher on this PC: `Form1_Load` can install the
  embedded portio kernel driver. Use a VM or a spare PC, and ask first.
- Never use guest credentials or vmrun guest operations for the VM, and don't edit `vm/runner.cmd`
  while it runs there.
- **Locked source files** (the user's rule, 2026-12-09): if a file in the repository can't be written
  ("Permission denied" while it isn't read-only), check that no editor on this PC has it open, and ask
  the user whether one in the VM does. If neither does, tell the user to pause the VM: VMware's shared
  folder holds the lock until the VM is paused. Don't retry in a loop or work around the lock. Write
  the file once the user says the VM is paused.
- Don't open, read or cite `D:\Documents\GitHub\OpenJungleFlasher` (a C# port): work from the binaries.
- Never print DVD key bytes. The user's drive dumps on `Y:` contain them.
- The user's dnlib checkout (`D:\Documents\GitHub\dnlib`) is never modified; `build.ps1` patches a copy.
