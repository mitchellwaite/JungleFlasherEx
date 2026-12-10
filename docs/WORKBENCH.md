# The decompilation workbench

The workbench for decompiling JungleFlasher 0.1.96, the closed-source tool the Xbox 360 scene uses to
read, flash and pair DVD drives, into something that can be rebuilt, read and verified.

**Why:** console repair. When a console's board dies but its drive is good, or the drive dies but the
board is good, the working drive has to be paired to the other console (its DVD key moved over).
JungleFlasher is the tool that does this across drive models, it is abandoned, and it has no source.
The goal is source that is maintainable *and* trusted to send exactly the drive commands the original
sends, because a wrong command can brick a drive.

## Short answers

**Is it a weird .NET/C++ hybrid? Yes.** It is a mixed-mode *Managed Extensions for C++* (MC++)
assembly: VS .NET 2003 (VC 7.1, build 3077), .NET 1.1, **Debug** configuration, obfuscated with an
evaluation copy of 9Rays Spices.Net. Two things make it awkward:

- All of the application's own code (870 method bodies) is IL, but it's C++ compiled to IL. Native structs
  are opaque sized blobs, 661 globals are raw bytes in `.rdata`/`.data` (string literals, lookup tables,
  drive code blobs), and the code calls the C runtime directly, unwinds C++ destructors through
  `__CxxCallUnwindDtor`, and hands out callback pointers through vtfixup thunks.
- The rest is native: the statically linked VS2003 debug CRT, 93 linker import thunks, and a native
  entry point (`_WinMainCRTStartup`).

C# can't express any of that, so ILSpy's "save as project" gives 148,000 lines that don't build, and
wouldn't run correctly if they did. Details: [docs/ANALYSIS.md](ANALYSIS.md).

**What is the reference?** The release with only the obfuscation undone, built here by `tools/jfref`
(`work/ref/JungleFlasher.exe`). It replaces each string-decryptor call with the decrypted string, puts the
14 proxied bodies back, restores the resource names and removes the obfuscator's types. Every other byte
of code is left as VS .NET 2003 compiled it: `tools/verify_reference.py`, which decrypts the release's
strings independently, finds **all 870 IL bodies byte-identical to the release's apart from token
numbers** (headers, code and exception sections). Only the names come from the de4dot build in
`jfdeobfuscated`, which isn't usable as the reference itself: its control-flow cleanup rewrote 512 of
the 870 bodies and changed 195 headers. Those rewrites are probably harmless, but unproven. Details:
[docs/ANALYSIS.md §5](ANALYSIS.md#5-obfuscation-release-and-what-de4dot-changed).

**Can it be recompiled to match? It depends on what "match" means** (details:
[docs/FEASIBILITY.md](FEASIBILITY.md)):

| Level | Feasible? | Status |
| --- | --- | --- |
| Byte-identical to the released exe | No: the obfuscation isn't reproducible and the strong-name signature needs the author's private key. VS .NET 2003 doesn't change that. | Ruled out |
| **IL-identical rebuild** (every managed method body unchanged; only the native CRT layer replaced) | **Yes**, with ildasm 4.8, ilasm 2.0/4.0 and Python | **Done** against the reference (`build.ps1`: 870/870 bodies have the release's IL; headers differ only where ilasm can't do what VS2003 did). Not yet run-tested. |
| Readable C# that compiles and behaves the same, proven by differential tests | Yes, with work. The fixes are mechanical but numerous. | Planned: [docs/PLAN.md](PLAN.md) |
| MC++ source recompiled to the same IL as the release, function by function (decomp-project style) | **Yes**, with VS .NET 2003 (`cl` 13.10.3077) in the user's Windows XP VM | **Phases A and B done**: `src/` is the whole program with every method written, and all 870 method bodies compile to the reference's IL byte for byte (apart from token numbers): 100% of the program's IL, including `std::string` code with destructor unwinding, native callbacks, the two 42,201-store `FreeKey` methods, the PCI scan, the libusb layer, the drive flows, `switch` statements and all 12 forms' designer code (`tools/match_il.py`). **Phase C** (the whole program, `tools/match_program.py`): every metadata table, every IL body byte for byte with its token numbers, the data, imports, relocations and resources are the release's; open are the order of zero-filled storage in `.bss` and two C++ objects the release links that add nothing else: [docs/DECOMPILATION.md](DECOMPILATION.md). **Phase E**: a VS .NET 2003 solution (`src/JungleFlasher.sln`) builds the same program in the IDE, and every form opens in the designer. **Readable names** (2026-12-09): the class members, designer components and types have readable names (`tools/renames.tsv`); the forms' `InitializeComponent` then differ only in their components' names, and the resources only in those names. |

The recommended path is in [docs/PLAN.md](PLAN.md): with the reference, its IL-identical rebuild
(the oracle) and the VS2003 source tree building, smoke-test the rebuild in a VM, recover names, write the program
as MC++ that matches the reference function by function, then convert it to C++/CLI and prove the
conversion sends byte-identical drive commands using a recording/fake-drive harness at the P/Invoke
boundary.

## Layout

| Path | What |
| --- | --- |
| `build.ps1` | Makes the reference and rebuilds it: verify the de4dot build (for its names) → `tools/jfref` → verify the reference against the release → ildasm → `tools/rewrite_il.py` → ilasm → ildasm again → `tools/il_compare.py` → `tools/header_compare.py`. Fails unless all 870 bodies of the reference are the release's and all 870 come out of the rebuild identical. `-Source de4dot` runs the rebuild on the de4dot build instead. |
| `decompile.ps1` | ILSpy whole-project decompile of the reference to `work/cs` (`-Source de4dot` for the de4dot build); `-CompileProbe` measures how far it is from compiling. |
| `tools/jfref/` | The minimal deobfuscator (C#, compiles dnlib from source). Writes the reference and `reports/jfref.txt`. |
| `tools/jfref-dnlib.patch` | Patch to dnlib 4.4.0 (`f618525d`) so it writes method headers and exception sections as VS2003 did, instead of re-encoding them |
| `tools/verify_reference.py` | Pairs every type, method and field of a deobfuscated build (the de4dot build or the reference) with the release's and compares them structurally: code (decrypting the release's strings independently), headers, signatures, layouts, resources, and every image byte outside metadata and method bodies. `--pairs` saves the pairing for jfref. |
| `tools/header_compare.py` | Compares the method headers and exception sections of the reference and the rebuild, which ildasm doesn't fully show |
| `tools/match_il.py` | Checks code compiled from our MC++ source against the reference: pairs definitions from a few anchors, then compares IL, headers, raw bytes, types, globals and attributes structurally (names never compared); with `tools/renames.tsv`, a body that differs only in strings naming renamed designer components is RENAMED |
| `tools/match_program.py` | Checks the build against the release as a whole program (phase C): every metadata table row by row, the IL bodies' raw bytes with token numbers, the native layout and every image byte, the headers, the assembly; it explains what the obfuscator, the signing key, build paths and times and the build machine did (and sections that moved whole when our `.rdata` is larger, and forms' resources that differ only in renamed components), and reports the rest |
| `tools/rename_members.py` | Renames class members, designer components and types across `src/` from a map (`tools/renames.tsv`): each reference resolved the way C++ does (`Class::`, `this->`, a variable's declared class), a renamed component's designer strings and `.resx` entries with it, and `pairs.txt`'s side of ours |
| `tools/c1hash.py` | The VS .NET 2003 front end's identifier hash (recovered from `c1xx.dll`): a name's bucket in the compiler's 1,024-bucket tables, which order a unit's globals (Field rows, `.data`, `.bss`), and the `_<tag>` suffixes that put a name in a given range of buckets (DECOMPILATION.md, "Names in hash order") |
| `tools/objmeta.py` | Reads the CLR metadata of a VS .NET 2003 `.obj` (for experiments on what the compiler emits) |
| `tools/gen_resources.py` | Writes the build's inputs taken from the release as they are: the managed resources and the Win32 resources (`work/res`). `src/` holds copies of what the build uses. |
| `tools/gen_arrays.py` | Writes the C++ declarations of a method's element-by-element initialized local arrays from the reference's IL (`FreeKey`'s 132 arrays, `smethod_85`'s table, in `src/JungleFlasher/`) |
| `tools/gen_class.py` | Writes a class as MC++ from the reference: with `--all`, the whole header (fields in metadata order with their access, every method in order, stubbed unless written by hand, the designer's constructor and `Dispose`, `InitializeComponent` from `designer_to_mcpp.py`); with `--globals`, stubs for global functions with their exact signatures |
| `tools/designer_to_mcpp.py` | Turns ILSpy's C# of a form's `InitializeComponent` back into the MC++ the VS .NET 2003 designer wrote |
| `tools/show_il.py` | Prints methods of the reference (from `work/il/jf.il`), optionally with the signature noise removed, for writing their MC++ |
| `tools/il_diff.py` | Shows how look-alike methods of the reference differ from one of them, so one is written and the rest generated |
| `tools/drive_calls.py` | Lists `Form1`'s methods with the drive-layer functions and imports they call, marking the ones the match report lists as MATCH |
| `tools/apply_methods.py` | Puts a batch of written methods in place of their stubs in a form's header (`--replace` also replaces written ones) |
| `tools/gen_globals.py` | Writes C++ definitions of the reference's native data globals (key tables, uploaded drive code) with their initial bytes (`src/JungleFlasher/form1_data.inc`) |
| `src/` | JungleFlasher as a self-contained VS .NET 2003 solution, laid out as the author's was: the solution folder (`JungleFlasher.sln`) and the project folder `src/JungleFlasher/`. Nothing else: the workbench's files are in `tools/`. Was `pilot/` until phase A. |
| `tools/pairs.txt` | Which of our definitions is which in the reference where the names differ: the anchors for `match_il.py` and `match_program.py` |
| `tools/renames.tsv` | The readable names (2026-12-09): de4dot's and the designer's default names, the names that replaced them, and what each one is |
| `tools/form1_data.txt`, `tools/freekey_locals.txt` | The lists `gen_globals.py` and `gen_arrays.py` need to regenerate `form1_data.inc` and `freekey_arrays.inc` byte for byte from the reference (names, not data) |
| `src/JungleFlasher/` | The project (`JungleFlasher.vcproj`; on the branch `vs2010`, `JungleFlasher.vcxproj`, C++/CLI built with VS 2010 on this PC: "The VS 2010 build"): one translation unit per group of global functions and per form (the forms' classes in their headers, as the designer saved them), the forms' `.resx`, the data the sources include (`*.inc`), the Win32 resources (`JungleFlasher.res`) and `libusb0.def` (the two SHDocVw interop assemblies too, until the browser controls were removed, 2026-12-09). The IDE builds into `src\Debug`. XP VM only. |
| `tools/gen_resx.cmd` | Writes a missing form `.resx` into the project from `work\res` (`resgen`, then `tools/resx_language.py`). The 12 `.resx` in the project are its output, which compiles to the release's resources. |
| `tools/resx_language.py` | Writes a form's `$this.Language` into its `.resx` as the release's serialized bytes, which `resgen` would write by display name and compile to other bytes (DECOMPILATION.md, phase E) |
| `tools/cil.py` | Minimal CIL instruction decoder used by `verify_reference.py` |
| `tools/inspect_pe.py` | PE, Rich-header, CLR and metadata summary of a mixed-mode exe |
| `tools/rewrite_il.py` | Replaces the 141 native methods and the 24 native pointers so ilasm can assemble the IL |
| `tools/il_compare.py` | Method-by-method comparison of two ildasm listings |
| `tools/compare_builds.py` | Compares two VS 2010 builds of `src/` method by method from their ildasm listings, normalizing what differs without changing what runs (line numbers, offsets, tokens, the local numbering, the forms MC++ and C++/CLI give one call); on the branch `vs2010`, the proof of the C++/CLI port (`reports/cppcli_port.txt`) and of later changes |
| `tools/port_cppcli.py` | Ported `src/` from MC++ to C++/CLI (branch `vs2010`, phase 2): rewrites the syntax in code only, byte for byte, then applies its list of hand fixes, each checked for how many times it applies |
| `tools/ida_crt_startup.py` | IDA 9.4 headless script that maps the native CRT startup to WinMain and the initializers |
| `tools/jfdecomp/` | Console front end for ILSpy's `WholeProjectDecompiler` (ILSpy itself is GUI-only) |
| `vm/` | Runs commands in the Windows XP VM (VS .NET 2003) over a VMware shared folder: `runner.cmd` in the guest, `vm.ps1` on the host. See "The XP VM" below. |
| `reports/` | Outputs of the scripts above (summaries only, no decompiled code) |
| `work/` | Generated: inputs, the reference, the patched dnlib copy, IL, decompiled C#, rebuilt exe, venv. Git-ignored. |

## Running it

```powershell
.\build.ps1
```

```powershell
.\decompile.ps1 -CompileProbe
```

The scripts need: the released `JungleFlasher.exe` and the de4dot'ed one (default paths are the ones
on `Y:`; both SHA-1s are checked), a dnlib checkout at commit `f618525d` (default
`D:\Documents\GitHub\dnlib`; `build.ps1` copies its `src` into `work/dnlib` and patches the copy, never
the checkout), git (to apply the patch), Python 3 (`py`), the .NET SDK (for `jfref` and `jfdecomp`), the
.NET Framework 4.8 SDK tools (ildasm), .NET Framework 2.0/4.0 (ilasm), ILSpy 9.0 (for
`ICSharpCode.Decompiler.dll`), and for the probe, VS 2022 MSBuild. `build.ps1` takes about 20 seconds
and `decompile.ps1 -CompileProbe` about 20.

### The XP VM

VS .NET 2003 runs only in the Windows XP VM, so `vm/` gives the scripts here a way to run commands
there without any guest login or password:

1. In VMware Workstation, VM → Settings → Options → Shared Folders: enable it and add this folder
   (read/write). In XP it appears under `\\vmware-host\Shared Folders\` (VMware Tools must be
   installed).
2. In XP, open that share and double-click `vm\runner.cmd`. It loads the VS .NET 2003 environment,
   prints the `cl` version and then watches `vm\jobs\`. Leave its window open.
3. On the host: `.\vm\vm.ps1 'cl'`. The command runs in the VM with the workbench as its current
   directory; its output and exit code come back.

The runner only runs job files that appear in `vm\jobs\`. Close its window to stop it. If the folder is
mapped to a drive letter in XP (for example `Z:\GitHub\JungleFlasherDecomp`), run `runner.cmd` from
there; it works out the workbench path from its own location.

(On the branch `vs2010`, `src/` builds with VS 2010 on this PC instead: "The VS 2010 build", below.)
`src/` is built in the VM and checked here against the reference and the release. The build reads
nothing outside `src/`: the inputs taken from the reference and the release are in it (the byte arrays,
the data globals, the forms' resources, the Win32 resources). The
checks need `build.ps1`'s and `decompile.ps1`'s output in `work/`.

The build is the VS .NET 2003 solution, `src\JungleFlasher.sln` (phase E): open it in the VM, or build it
from here:

```powershell
.\vm\vm.ps1 'devenv src\JungleFlasher.sln /rebuild Debug' -TimeoutSec 1500
```

It writes `src\Debug\JungleFlasher.exe` (with its `.map` and `.pdb`) in about five minutes.
`/build` instead of `/rebuild` recompiles only the units that changed. `match_il.py` checks the program
function by function against the reference; `match_program.py` checks the whole program against the
release (phase C), proven for a clean build (`/rebuild`; an incremental relink isn't proven to give the
same layout):

```powershell
work\venv\Scripts\python.exe tools\match_il.py work\ref\JungleFlasher.exe src\Debug\JungleFlasher.exe tools\pairs.txt reports\src_match.txt tools\renames.tsv
```

`match_il.py` reports the forms' 12 `InitializeComponent` as RENAMED, not MATCH. They are the
reference's apart from strings carrying the components' readable names, each checked against
`tools\renames.tsv`. Without that last argument they are DIFFERENT (DECOMPILATION.md, "Readable names").

```powershell
work\venv\Scripts\python.exe tools\match_program.py "Y:\Xbox 360\_Utilities\X360ISO v6 No0b3rT\Jungle Flasher V0.1.96\JungleFlasher.exe" work\ref\JungleFlasher.exe src\Debug\JungleFlasher.exe tools\pairs.txt reports\program_match.txt src\Debug\JungleFlasher.map
```

The build links in the project folder. The program isn't strong-name signed: the release was
delay-signed with the author's key, which isn't available (DECOMPILATION.md, phase E, step 5). Each form's `.resx` is in the project, next to its header, and compiles to the release's
resources. The designer rewrites a `.resx` when it saves the form, with a few entries the release
doesn't have (DECOMPILATION.md, phase E, step 4): after a designer session, check `git diff` and restore
the `.resx` it saved with `git checkout`, unless you changed a resource on purpose. (`src\build.cmd`, the
command-line build of phases A to C, was retired in phase E: one build to keep in step with the project.)

The inputs in `src/` were made from the reference and the release with these (run them again only to
check them; `gen_resources.py` writes the resources to `work/`, which `src/` holds copies
of, apart from `JungleFlasher.res`, whose version resource now says JungleFlasherEx 0.1.97, and `tools\gen_resx.cmd` writes a missing `.resx` from `work\res`):

```powershell
work\venv\Scripts\python.exe tools\gen_arrays.py work\ref\JungleFlasher.exe ns0.FreeKey::FreeKey_Load src\JungleFlasher\freekey_arrays.inc --prefix blk --rename tools\freekey_locals.txt
```

```powershell
work\venv\Scripts\python.exe tools\gen_arrays.py work\ref\JungleFlasher.exe "<Module>::smethod_85" src\JungleFlasher\setupdi_arrays.inc --prefix blk
```

```powershell
work\venv\Scripts\python.exe tools\gen_globals.py work\ref\JungleFlasher.exe work\il\jf.il src\JungleFlasher\form1_data.inc '@tools\form1_data.txt'
```

```powershell
work\venv\Scripts\python.exe tools\gen_resources.py "Y:\Xbox 360\_Utilities\X360ISO v6 No0b3rT\Jungle Flasher V0.1.96\JungleFlasher.exe" work\ref\JungleFlasher.exe work
```

(`tools/form1_data.txt` lists Form1's data globals by name, `structN_k=name`, and `tools/freekey_locals.txt`
renames some of `FreeKey_Load`'s arrays; neither holds data.) The class headers were generated once
(phase A: `gen_class.py --all`, with `designer_to_mcpp.py`'s `InitializeComponent`) and are edited by
hand since: a stub is replaced by its method in place.
`reports/pilot_match.txt` is the pilot's last report, from before `pilot/` became `src/`.

### The VS 2010 build (branch `vs2010`)

On the branch `vs2010`, VS 2010 (`cl` 16.00.30319.01, RTM) is the only build, for the .NET Framework
4.0, on this PC rather than in the VM: `src\JungleFlasher.sln` is a VS 2010 solution and its project is
`src\JungleFlasher\JungleFlasher.vcxproj`. The VS .NET 2003 solution and project, and the VM's build of
`src/` above, are `master`'s. The `.vcxproj` is written by hand from the 2003 `JungleFlasher.vcproj`,
not by VS 2010's converter; the comment at its top lists each setting that differs from the 2003
project, and why.

```powershell
cmd /c '"C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86 && msbuild src\JungleFlasher.sln /t:Rebuild /p:Configuration=Debug /p:Platform=Win32'
```

It writes `src\Debug\JungleFlasher.exe` (with its `.pdb` and `.map`), and its intermediate files to
`src\JungleFlasher\Debug`, as the 2003 build did. Besides what the 2003 build needs, the exe needs the
.NET Framework 4.0 or later and VS 2010's debug runtime, `msvcr100d.dll` and `msvcp100d.dll` (in VS
2010's `VC\redist\Debug_NonRedist\x86`, for test machines only), next to it or installed.
`match_il.py` can't read a VS 2010 build yet (docs/STATUS.md).

The sources are C++/CLI, compiled with `/clr` (phase 2, docs/STATUS.md; DECOMPILATION.md phase D has
what to watch for when writing them). `tools/port_cppcli.py` made them from the MC++ sources of the commit
before. To see that the port gives the same sources again, check out that commit's `src/JungleFlasher/*.h`
and `*.cpp` and run it on them:

```powershell
work\venv\Scripts\python.exe tools\port_cppcli.py (Get-ChildItem src\JungleFlasher\*.h, src\JungleFlasher\*.cpp).FullName
```

`tools/compare_builds.py` compares two VS 2010 builds method by method from their ildasm listings: the
proof that a change to `src/` changed only what it meant to. Keep a build of the commit before the change,
disassemble both, and compare (here `work\cppcli_old`, phase 1's
`/clr:oldSyntax` build, against the C++/CLI build; `reports\cppcli_port.txt` is that comparison):

```powershell
& "${env:ProgramFiles(x86)}\Microsoft SDKs\Windows\v10.0A\bin\NETFX 4.8 Tools\ildasm.exe" /nobar /utf8 /out=work\cppcli_new\jf.il work\cppcli_new\JungleFlasher.exe
```

```powershell
work\venv\Scripts\python.exe tools\compare_builds.py work\cppcli_old\jf.il work\cppcli_new\jf.il reports\cppcli_port.txt work\cppcli_compare_details.txt
```

The summary counts each normalization (things that differ without changing what runs, listed at the top
of the tool) and lists every method that still differs; the details file has their diffs. Methods are
paired by name, so the two builds need the same names.

> **Don't run the rebuilt (or original) JungleFlasher on your main PC casually.** Depending on its saved
> settings (`HKCU\JungleFlasher`), `Form1_Load` extracts an embedded `portio32.sys`/`portio64.sys` and
> installs it as a kernel driver service. Test in a VM or on a spare PC. None of the scripts here run it.

## Provenance

| File | SHA-1 |
| --- | --- |
| JungleFlasher 0.1.96 as released (`Jungle Flasher V0.1.96\JungleFlasher.exe`, 2,711,552 bytes) | `88947F3968349F0049D4894859E918F9966D4053` |
| de4dot'ed build (`jfdeobfuscated\JungleFlasher.exe`, 3,244,032 bytes), the source of the names | `CF6811B4B54121E470D9EC91DB7559D121DB0097` |
| The reference (`work/ref/JungleFlasher.exe`, as `tools/jfref` writes it; deterministic, checked by `build.ps1`) | `19A04A6078AA13BFCE23165B61E03709E6B6079B` |

`work/` holds third-party code (decompiled source, IL, rebuilt binaries). It is git-ignored on purpose;
keep it out of any public repository.
