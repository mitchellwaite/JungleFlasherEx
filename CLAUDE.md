# CLAUDE.md: JungleFlasher decompilation workbench

Decompiling JungleFlasher 0.1.96 (mixed-mode MC++, VS .NET 2003, .NET 1.1) into MC++ source whose
compiled IL is identical to the release's, function by function.

## Status and next step

- **Done:** the reference (release minus obfuscation, `tools/jfref`), its IL-identical rebuild
  (`build.ps1`, 870/870), the VS .NET 2003 pilot (baseline commit `5c4d68c`), and
  **`docs/DECOMPILATION.md` phases A and B** (2026-12-08): `src/` is the whole program with every method
  written, it builds, and all 870 of 870 method bodies match the reference, 100% of the IL, with no
  issues outside the bodies (`reports/src_match.txt`).
- **Done: phase C** (2026-12-08, commit `7d7ef6d`): `tools/match_program.py` finds the build identical to
  the release as a whole program (every metadata table, all 870 bodies byte for byte with token numbers,
  data, imports, relocations, resources, assembly) apart from the obfuscator, the signing key, build paths
  and times and the build machine, **with two known differences**: the `.bss` order of zero-filled
  storage, and the rich header's count of C++ objects (43 in the release, 41 in ours; one fits the VS
  template's `stdafx.cpp`, which is not in `src/`, the other is unidentified). See
  `reports/program_match.txt` and DECOMPILATION.md phase C.
- **Done: phase E, steps 2 to 4** (2026-12-08, DECOMPILATION.md phase E): `src/JungleFlasher.sln` is the
  build, in the VS .NET 2003 IDE (`src\build.cmd`, the command-line build of phases A to C, was retired
  once both gave the same program). Proof: `devenv src\JungleFlasher.sln /rebuild Debug`, then
  `match_il.py` gives 870/870, and `match_program.py` finds it identical to the release with the two
  known differences. Units compile the IDE's way: `.\<unit>.cpp` from the project folder, with the
  project's References as `/FU` (the designer needs them; `md5wrapper.cpp` lost its `<windows.h>` to keep
  its fault clauses). For the designer, the forms' container field is `components` (was de4dot's
  `icontainer_0`), and `InitializeComponent`'s event hookups are written `(this, handler)` (was
  `(this, &Form::handler)`). The IL is the same. The `.bss` known difference is now 28 globals (and 1064
  CRT addresses), with `.bss` 0x20 bytes smaller than the release's since the parameters' and locals'
  readable names (644 and the release's size before). It moves with names, paths and source details, a lead
  for the deferred research. Step 4: every form opens and saves in the designer, and `src/`'s forms are now as
  the designer saved them, building the same program. The forms' `.resx` are committed in `src/` (they
  compile to the release's resources, apart from the readable names below); the designer's saves still
  re-encode a bitmap and reorder entries, so restore the `.resx` with git after a designer session. The
  tag came later: `0.1.96b-reference` (2026-12-09, the user's request) is commit `c2f6d24`, the last
  source that matches the release. The `.bss` research is deferred.
- **Done: a self-contained `src/`** (the user's goal, 2026-12-08). `src/` is laid out as the
  author's solution was (the release's PDB and `__FILE__` paths show it): the solution folder `src\`
  (`JungleFlasher.sln`; the workbench's files `pairs.txt`, `form1_data.txt`,
  `freekey_locals.txt` and `gen_resx.cmd` are in `tools/`) and the project folder
  `src\JungleFlasher\` (the sources, `.resx`, the three data `.inc`, `JungleFlasher.res`,
  `libusb0.def`). The build links in the project folder and writes `src\Debug`. (The matched build also
  had the release's public key, to delay-sign with, and the SHDocVw interop assemblies: both gone since
  2026-12-09, see the modifications below.) Proven with `work`'s former
  inputs moved out of reach: the solution (and `build.cmd`, one last time, before it was retired) built
  from `src/` alone, identical to the release with the two known differences (`reports/program_match.txt`).
- **Done: readable names** (2026-12-09, the user's request; DECOMPILATION.md, "Readable names"): 1,253
  class members, designer components, handlers and types renamed from `tools/renames.tsv` by
  `tools/rename_members.py` (old names are the reference's). `match_il.py`: 858 of 870 bodies identical,
  the 12 forms' `InitializeComponent` differing only in their components' names (`Name` and resource
  strings). Given `tools\renames.tsv` as a fifth argument, it checks those names against the file and
  reports the 12 as RENAMED (0 DIFFERENT, exit 0). `match_program.py`: the release's apart from the two known differences and those names in the
  forms' resources; the larger `.rdata` moves `.data`, `.rsrc` and `.reloc` up 0xB000, which it now
  follows. Then 177 parameters, 94 locals and 9 native struct members (`param`, `local` and `member`
  lines of `tools/renames.tsv`, applied by `tools/rename_scoped.py`): none is compared, the IL and
  metadata are unchanged, and only the `.bss` known difference moved. The 41 locals left as `result`,
  `text` and the like keep them on purpose. Codes, statuses, opcodes and masks are written in hex (719
  literals), and counts and lengths in decimal. The IL is unchanged; write new code the same way.
- **Done: the known differences investigated** (2026-12-09, the user's request; DECOMPILATION.md phase
  C, open 1 and 2, and the playbook, ".bss"). The compiler's identifier hash is recovered from `c1xx.dll`
  with IDA (`tools/c1hash.py`: any name's bucket offline, exact on all 23,136 measured ones). `.bss` is a
  1,024-bucket walk: globals by name hash, the locals' dead storage at buckets set by the symbol sequence
  (every declaration before, headers included) and the build path's length. The author's path is known
  (110 characters, ours 47), but our headers aren't the author's, so it can be fitted, not recovered. The
  rich header's two objects: one fits the wizard's `stdafx.cpp` (no precompiled header in a managed
  project), the other is an empty unit nothing identifies. Experiments in `work/bss2`.
- **Done: the first modifications, phase E step 5** (2026-12-09, the user's requests; DECOMPILATION.md
  phase E step 5). No web browser controls (from the security audit): gone from `src/` are the sponsor
  banner and the IRC tab's chat page (both `AxWebBrowser`s, whose new-window handlers passed page URLs
  to `Process::Start`), the IRC tab, the static sponsor picture on the right, the `Sponsor` registry
  switch, and the SHDocVw interop assemblies (`#using`s, References, embedded resources, the assembly
  resolver, the DLLs). The main window is the author's no-banner size, 688 x 608 (688 x 565 on a
  600-line screen, as the banner path did). No donation buttons: the Firmtools tab's hidden Donate link
  and picture, the `Donate` form (the nag after every tenth Ctrl+F7) and its `Mods` counter. No key kill
  switch: `AddSourceKeyToDatabase` no longer opens the donation page and exits on one hard-coded key
  (audit 4.8). No links from `FixSerial`'s two example pictures (click, hand cursor, tooltip). The last
  three links to jungleflasher.net (User Guide, `activate.rar`, `79_Unlock.rar`) now open the
  ConsoleMods guide, `https://consolemods.org/wiki/Xbox_360:Drive_Flashing`; nothing in `src/` names
  jungleflasher.net. No strong-name signing: `src\jf.snk` and `AssemblyInfo.cpp`'s three signing
  attributes are gone (it was delay-signed, and the author's private key isn't available), and
  `gen_resources.py` no longer writes the key. Renamed JungleFlasherEx 0.1.97 in all visible text
  (window title and the `FindWindow`s that match it, captions, log, Welcome, CK3 Pro LCD) and in
  `JungleFlasher.res`'s version resource (don't copy `gen_resources.py`'s release `.res` over it);
  registry keys, the key database's CSV export header, the IRC channel and internal names unchanged.
  Against the matched build (the tag `0.1.96b-reference`, the last source that matches the
  release; `reports/` describe it): 837 bodies identical, 9 changed (`Form1`'s `.ctor`,
  `InitializeComponent`, `Form1_Load`, `Form1_KeyDown`, `AddSourceKeyToDatabase` and the three link
  handlers, and `FixSerial`'s `InitializeComponent`: only removals, the new sizes and the new URL), 24
  methods, 10 fields and the `Donate` class removed. Not run yet.
- **On branch `vs2010`: a VS 2010 build** (2026-12-09, the user's request; kept off `master` until the
  user takes it up). VS 2010's converter wrote `src\JungleFlasher\JungleFlasher.vcxproj` and rewrote
  `src\JungleFlasher.sln` in VS 2010's format. So on this branch VS .NET 2003 and the VM's
  `devenv src\JungleFlasher.sln` can't open the solution; `master` keeps the 2003 one. Fixed in the `.vcxproj`:
  `/EHa` (the converter wrote `/EHsc`, which `/clr:oldSyntax` rejects, D8016), the forms' resource names
  (it had put `$(IntDir)` in front of them), and the output goes to `src\vs2010\Debug` and
  `src\JungleFlasher\vs2010\Debug`, apart from the VS 2003 build's. Also no generated manifest: VS
  2010's own `asInvoker` manifest replaced the release's from `JungleFlasher.res`, losing the
  administrator prompt and the Common Controls 6 styles. And `/CLRTHREADATTRIBUTE:STA`: under .NET 2.0+
  the main thread is MTA before `WinMain`'s `ApartmentState = STA` runs, so that setting does nothing,
  and drag and drop's registration failed. In `src/`: the 213 designer hookups
  are written `(this, &Form::handler)` again (VS 2010 rejects `(this, handler)` with C3867). The user
  chose this over a build-time rewrite, knowing that the VS 2003 designer reports "Invalid identifier"
  on that form. `Form1.h` declares `_assert` when `_MSC_VER >= 1400`, and under the same test
  `WinMain` sets `Control::CheckForIllegalCrossThreadCalls = false`. Worker threads set control text, and
  .NET 2.0+ throws on that under a debugger, which .NET 1.1 never checked (the user's call). MSBuild 4.0 builds it for
  .NET 4.0 with 0 errors. Not checked yet: the VS 2003 build of this branch's `src/`. Same IL is
  expected, as it was before phase E step 4.
- **Next, the user's call:** check the renamed forms in the designer; more modifications (phase E step
  5, on `master`), phase D, or fitting `.bss` (build path length, per-unit `typedef`s, global names by bucket).
- Keep this section current when a phase ends.

## Starting a session

1. Make sure the XP VM's runner is up: `.\vm\vm.ps1 'cl'` should print `cl`'s banner. If it times out
   with "not picked up", ask the user to open `Z:\GitHub\JungleFlasherDecomp\vm\runner.cmd` in the VM.
2. `work/` (the reference, IL, ILSpy's C#, the venv) persists on this PC; regenerate it with `build.ps1`
   and `decompile.ps1` (docs/WORKBENCH.md) only if it's missing. The build itself needs only `src/`.
3. Rebuild and match to see where things stand (docs/WORKBENCH.md, "The XP VM"): the summary and the progress
   table at the top of the match report.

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
  `build.ps1`; IDA Pro 9.4 is installed (headless only).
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
