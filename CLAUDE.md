# CLAUDE.md: JungleFlasher decompilation workbench

## Commits

- **Commit only at the end of a major phase, or when the user says to.** No commits per function,
  per batch or per session. A major phase is one in `docs/PLAN.md` or `docs/DECOMPILATION.md`
  (e.g. DECOMPILATION phase A: the whole program compiles). When a phase is done, say so and commit;
  otherwise leave the changes uncommitted.
- The repository is private and stays that way: `pilot/` (later `src/`) becomes a reconstruction of
  JungleFlasher's source. `work/` (the reference, IL, decompiled C#, generated includes) is git-ignored
  and never committed.
- Commit messages end with a `Co-Authored-By: <model name> <noreply@anthropic.com>` trailer naming the
  model in use.

## Where things are

- `README.md`: what the workbench is, how to build and run everything, the XP VM.
- `docs/DECOMPILATION.md`: the plan for matching the whole program, the per-function workflow and the
  playbook of rules for writing MC++ that VS .NET 2003 compiles to the reference's IL. Start there.
- `docs/ANALYSIS.md` §8: what the pilot found, in detail.

## Rules

- Never run the original or the rebuilt JungleFlasher on this PC: `Form1_Load` can install the
  embedded portio kernel driver. Use a VM or a spare PC, and ask first.
- Don't edit `vm/runner.cmd` while it runs in the VM; never use guest credentials.
- The user's dnlib checkout (`D:\Documents\GitHub\dnlib`) is never modified; `build.ps1` patches a copy.
