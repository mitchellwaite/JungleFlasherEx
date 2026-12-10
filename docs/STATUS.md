# Status and next step

Where the decompilation and the modifications stand: what is done, how it was proven, and what is next.
Keep this file current when a phase ends or a modification is made.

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
- **SPI flash writes on fast PCs** (2026-12-09, the user's request, after a Lite-On write through the
  X360USB Pro stopped at "Writing Bank 0: ."). `Wait{Phat,Slim,Slim2}SpiStatus` counted their checks
  (0x200 over USB), which on a modern PC ran out before a chip erase ended. Every caller ignored the
  erase's result, and a failed page write returned silently. Now: each wait keeps checking for at least
  `JF_SPI_WAIT_MS` (30 s) as well as its count; a failed erase logs "Erase did not complete!" and the 11
  write paths stop (the Slim patch write puts its sector back); a failed page logs "Write failed at bank
  N, page N". These are new log lines, which the user approved. The VS 2003 build: 0 errors, the same
  38 warnings. Against a build of the commit before it: 20 bodies changed, all ones this edit touches (the
  3 waits, 4 erases, 4 writes, and the 9 methods holding the 11 write paths and 2 Erase buttons);
  `GetTickCount` and the 2 report helpers added; the other 967 identical. Compare `?A0x` names masked:
  they hash the build path. Not yet run on a drive.
- **I/O port at startup** (2026-12-09, the user's report: after a run without the X360USB Pro, the I/O
  port dropdown came up empty until a port was picked by hand). The close handler saves `ioport` as the
  dropdown's index, -1 when nothing is selected (no ports found), and `Form1_Load` applied a saved -1,
  which cleared the selection, so `ApplySelectedPort` returned at once. Now a saved index below 0 selects
  the first port, as `COMPort`'s -1 already did; what is saved is unchanged. The VS 2003 build: 0 errors,
  the same 38 warnings. Against a build of the commit before it: only `Form1_Load` changed, the other
  847 bodies identical. Not yet run.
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
