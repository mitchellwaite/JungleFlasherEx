# Can JungleFlasher be recompiled to match?

"Matching" can mean four different things. Each level below is judged against the tools installed
on this PC, plus VS .NET 2003 in the user's Windows XP VM.

## Tools on this PC

| Tool | Version / where | Role here |
| --- | --- | --- |
| ILSpy | 9.0.0.7889 (GUI), `ICSharpCode.Decompiler.dll` driven by `tools/jfdecomp` | C# decompile |
| ildasm | Windows SDK "NETFX 4.8 Tools" | Disassembles the mixed-mode image fine (`SuppressIldasm` is gone from the reference and the de4dot build) |
| ilasm | .NET Framework 2.0.50727 and 4.0.30319 | Reassembles; refuses native method bodies |
| PEVerify | NETFX 4.8 Tools | Metadata check |
| IDA Pro 9.4 | `idat.exe` headless | Native CRT side |
| VS 2010 Ultimate | `cl` 16.00.30319 | **Still accepts `/clr:oldSyntax`** (deprecation warning). A test `__gc` class compiled and ran, but the output is CLR 4 metadata with `Microsoft.VisualC 10.0`. |
| VS 2017 / 2019 / 2022 / 18 | `cl` 19.16 / 19.29 / 19.44 / 19.52 | No MC++ old syntax (VS 2017 ignores `/clr:oldSyntax`, then fails); C++/CLI only |
| MSBuild (VS 2022), .NET SDK 5/9/10/11, .NET Framework 4.8 targeting packs | | C# builds (net48 x86) |
| NuGet cache | `System.Runtime.CompilerServices.Unsafe` 6.1.2, `System.Memory` 4.6.3 | Needed by ILSpy's output on net48 |
| Python 3.15 + pefile, dnfile | venv under `work/` | Analysis and IL rewriting |
| dnlib, dnSpyEx | Source checkouts in `D:\Documents\GitHub` | dnlib writes mixed-mode modules in place (`NativeModuleWriter`); the de4dot build was made that way. `tools/jfref` compiles a patched copy of dnlib's source (the checkout is left alone). |
| 9Rays Spices.Net 5.24 | `C:\Program Files (x86)\9Rays.Net\SpicesNet5` (includes `NineRays.Decompiler.dll`) | Same product family as JungleFlasher's obfuscator. Its decompiler advertises MC++ output; untested here. |
| `msvcrt.dll`, `msvcr71.dll`, `msvcp71.dll` | `SysWOW64` | Targets for the replaced CRT layer. `msvcrt` is on every Windows; the 71s are the VS2003 runtime, but not universal. |
| **Missing on this PC** | VS .NET 2003 (`cl` 13.10.3077), .NET 1.1 SDK/runtime (the `v1.1.4322` folder is an empty stub), de4dot and dnSpy binaries | |
| **In the user's Windows XP VM** (VMware Workstation) | VS .NET 2003, used for the early Xbox 360 SDK. `cl` reports **13.10.3077** (RTM, the same build as JungleFlasher), checked by the user. Reached from here through `vm/` (a shared folder and a job runner in the guest; see the README). | Level 3 |

## What "matching" is measured against

The useful target is the release's code with only the obfuscation undone: what VS .NET 2003 compiled,
before Spices.Net touched it. Byte comparison of raw IL doesn't work even then, because token numbers
are just row indexes that any rebuild renumbers. So "identical" here means every instruction, every
operand and every method header the same, with tokens resolved to what they name.

That target now exists: `tools/jfref` builds **the reference** from the release, undoing only the
three things the obfuscator did to code (string encryption, 14 proxies, the resource-name scrambler) and
removing its types. `tools/verify_reference.py` finds all 870 bodies byte-identical to the release's
apart from token numbers ([ANALYSIS.md §5](ANALYSIS.md#the-reference-toolsjfref)).

**The de4dot build isn't that target.** de4dot's control-flow cleanup rewrote 512 of the 870 method
bodies and changed 195 headers ([ANALYSIS.md §5](ANALYSIS.md#5-obfuscation-release-and-what-de4dot-changed));
only 163 bodies are the release's IL. `tools/verify_reference.py` found no unexplained difference
(every rewritten body references exactly the same calls, fields, types and strings, apart from 11 dead
stores), so it is a reasonable *readable* copy. But it's de4dot's rewrite, not the compiler's output.
The reference takes only its names.

## Level 0: byte-identical to the released exe. Not feasible.

- The release went through Spices.Net (evaluation): renaming, 2,016 string decryptors and other
  helpers in an added section, deliberately corrupt metadata. Reproducing that needs the same obfuscator
  build and its internal randomness. Nobody has the pre-obfuscation binary to match against instead.
- It is strong-name signed with the author's `jf.snk`.
- Timestamps and the module's GUID differ on every build.

Any one of these rules it out, with or without VS .NET 2003.

## Level 1: IL-identical rebuild. Feasible, done against the reference.

`build.ps1` makes the reference, disassembles it, replaces only the native layer and reassembles it.
**All 870 managed method bodies come out identical to the reference**, and so to the release's compiled
IL, by method-by-method comparison of ildasm listings, which is immune to token renumbering. Every one of
its 1,011 methods is accounted for: 870 identical, 136 native → P/Invoke, 5 deliberate replacements.
`tools/header_compare.py` then checks what ildasm doesn't show: 804 headers and exception sections are
identical, and the other 66 differ only where ilasm can't write what VS2003 wrote (init-locals on bodies
with no locals, the stale class token in finally/fault clauses, one tiny header), none of which changes
behaviour. It takes about 20 seconds. Details in [ANALYSIS.md §7](ANALYSIS.md#7-the-il-faithful-rebuild-buildps1).
(`build.ps1 -Source de4dot` still rebuilds the de4dot build: 872/872 identical to it.)

What still differs at run time, by design:

| Change | Effect | Risk |
| --- | --- | --- |
| Static VS2003 **debug** CRT → `msvcrt.dll` | No debug-heap fill patterns (`0xCD` on allocation, `0xDD` on free) or heap checks. Separate CRT state from any other DLL. | Only matters if JungleFlasher reads uninitialized heap memory. Phase 4 differential tests would catch that. |
| `_Xlen`/`_Xran` throw `System.Exception` | Instead of `std::length_error`/`out_of_range` | A C++ `catch` wouldn't see it. Only reached on string-overflow bugs. |
| `std::_Lockit` | One reentrant `Monitor` instead of per-kind critical sections | Serializes a little more; no behavior change expected |
| Native entry → IL entry | WinMain gets zero arguments, which it never reads | None |
| Not signed; runs on CLR 2 like the original (CLR 4 fallback in `.config`) | | None expected |
| Not run yet | The original's startup can install a kernel driver | Needs a VM or spare PC (PLAN phase 1) |

ilasm stamps a timestamp and a new MVID, and leaves the unused class field of some finally/fault clauses
uninitialized, so the rebuilt file's hash changes on every run. The IL and header comparisons are the
reproducible checks. The reference itself is deterministic.

Two ways to narrow the runtime differences: `SysWOW64\msvcp71.dll` on this PC is build 7.10.3077, the
same as JungleFlasher's, and exports the real `std::_Lockit` constructor/destructor and
`_String_base::_Xlen`/`_Xran`, so 4 of the 5 replacements could call the real functions. And VS .NET
2003 ships the debug runtime DLLs (`msvcr71d.dll`, `msvcp71d.dll`): the same code as the debug CRT the
original links statically, including the debug heap and the debug `operator new`.

Why this level matters: it is a program whose IL is known exactly (the shipped code), in a form that
can be assembled, diffed, patched
as text and instrumented. For example, retargeting `DeviceIoControl` to a logging or emulating
shim is a one-word change to a `pinvokeimpl`. That makes it the oracle for everything else.

## Level 2: readable C# that compiles and behaves the same. Feasible, real work.

The decompiled project is 1,562 compile errors away from building after mechanical fixes
([ANALYSIS.md §6](ANALYSIS.md#6-why-ilspys-c-project-doesnt-just-work)). The real work is semantic.
These changes have to be made by a tool, so they can be re-run on fresh decompiler output:

1. **Globals**: allocate one unmanaged block at startup holding the original `.rdata`/`.data` bytes
   (taken from the IL's `.data` blocks) with the 24 relocations applied. Every global becomes a pointer
   into it. This fixes both the 640 lost initializers and the GC-movable addresses.
2. **Native methods**: `[DllImport]` with the same DLL, entry and calling convention mapping
   `rewrite_il.py` already computes; `__arglist` for the varargs.
3. **Byte-store blocks**: fold the 96,000 single-byte stores back into `static readonly byte[]`
   initializers. `FreeKey.cs` drops from 86k lines to a few thousand.
4. **Callbacks**: the 21 vtfixup-thunk pointers become delegates kept alive, passed with
   `Marshal.GetFunctionPointerForDelegate`.
5. **C++ unwind**: `__CxxCallUnwindDtor` fault blocks → `try/finally`; `__CxxExceptionFilter` → catch.
6. **Entry point**: a `Main` that does what `rewrite_il.py`'s entry does.
7. Compiler-shape fixes: `IntPtr` offsets, `ref` overloads, `stackalloc`, reinterpret casts.

Compiling proves nothing about drive safety, so this level is only "done" when differential tests
against Level 1 agree: per-function for pure code, and command transcripts for device code
(PLAN phase 4).

*Why C# and not C++/CLI?* C++/CLI would express native globals, structs and CRT calls naturally,
and VS 2022 compiles it. But no decompiler here produces C++/CLI from this binary: ILSpy has no C++
output, and Spices.Net's MC++ output is untested. Hand-translating 148,000 lines isn't
realistic. If Spices.Net's decompiler turns out to handle mixed-mode MC++, that changes the calculation;
it is worth a one-hour evaluation (PLAN phase 2).

## Level 3: MC++ source recompiled to the same IL per function (decomp-project style). Feasible: the pilot matched.

**Pilot result** ([ANALYSIS.md §8](ANALYSIS.md#8-the-vs-net-2003-pilot-pilot-toolsmatch_ilpy)): 77 method
bodies written as MC++ compile with VS .NET 2003 in the XP VM to IL that is byte-identical to the
reference's apart from token numbers: global helpers, a whole form, the MD5 class and its `std::string`
wrapper with 30 STL instantiations, the cases C# can't express (the 42,201-store `FreeKey_Load`, a native
callback, managed `catch` blocks), the libusb layer with its byte-packed structs, `switch` statements,
and a first slice of `Form1`, whose 61,888-byte designer code was generated from ILSpy's C#. That is
522,151 bytes, 37.5% of the program's IL. The flags are `/clr /Od /MTd /Zi /EHsc`.

Matching IL from source requires the exact compiler: `cl` 13.10.3077 (VS .NET 2003 RTM) for MC++ on
.NET 1.1. VS 2010's `cl` 16.0, on this PC, still accepts the old syntax, but it targets CLR 4 and its IL
codegen differs, so matches would be approximate at best. The user has VS .NET 2003 in a Windows XP
VM (for the early Xbox 360 SDK), and its `cl` prints `13.10.3077`: RTM, the exact compiler (SP1 is
`13.10.6030`). So this level is practical. The target is the reference (the **release's** IL with the
obfuscation undone), not the de4dot build: the compiler emits exactly the `/Od` patterns de4dot rewrote.

Why it now looks better than a C# port as the route to trusted source:

- **The hard part of Level 2 disappears.** The C# transforms (lost global data, address-of globals,
  native calls, the 96,000 byte stores, callbacks, unwind) exist only because C# can't express C++. In
  MC++ source those are an initialized global, `&global`, a `sprintf` call, a local array initializer, a
  function pointer, a destructor. `FreeKey.cs`'s 86,000 lines become a few array initializers; the
  pilot matched `FreeKey_Load` that way, with the initializers generated from the IL.
- **The proof is stronger and cheaper.** A function whose compiled IL is identical to the release's is
  the release's function. No differential tests or drive emulation are needed to trust it. The build is
  unoptimized, so IL follows source closely and matching should be quicker than in native decomp
  projects.
- **The output is the real thing:** a mixed-mode exe with the genuine VS2003 debug CRT linked in, so
  none of Level 1's run-time differences apply.

The costs:

- Most functions are written by hand, with ILSpy's C# as the guide (Spices.Net's MC++ output is still
  untested): of the 870 bodies, the designer code and the byte blocks (about 70% of the IL) can be
  generated, which leaves about 700 functions, most of them small (363 bodies are 100 bytes or less).
  The loop (write, compile in the VM, compare IL, fix) is mechanical; [DECOMPILATION.md](DECOMPILATION.md)
  plans it.
- Old-syntax MC++ is a dead dialect: only VS2003 matches, and VS2005–2010 compile it with
  `/clr:oldSyntax`. Modern source means converting the matched code to C++/CLI afterwards. That's a
  syntax change with the semantics carried over, tested against the oracle like any port, but far less
  risky than C#.
- The comparison needs a pairing between the new source and the reference. `tools/match_il.py` needs
  only a few anchors (`pilot/pairs.txt`) and finds the rest through calls and signatures; PLAN phase
  2's `names.json` can grow out of the same list.
- The toolchain lives in the VM. `vm/vm.ps1` runs a command there from this PC (through a shared folder,
  with no guest login), so the compile-and-compare loop can still be scripted here. `/clr` compilation
  needs the .NET 1.1 runtime in the VM, so it is also a natural place for the PLAN phase 1 run test (the
  original's own runtime).

The pilot settled the unknowns this section started with: the compiler version (RTM), the flags, and
whether real functions match exactly (all 77 did, including the byte-store, callback, catch, packed
struct, switch and designer cases). The matching also recovers facts about the source that the IL alone
doesn't state plainly, such as field visibility, which translation unit a function lives in, and how
often each local is used (ANALYSIS §8).

## Verdict

- A **matching recompile at the IL level** is feasible with this PC's tools, and done: the reference (the
  release minus its obfuscation) rebuilds with all 870 bodies identical.
- A **byte-matching** recompile isn't feasible at all, for reasons unrelated to tooling.
- **Rebuildable source verified against the release** is feasible two ways: matched MC++ with VS .NET
  2003 (proof by identical IL, then a conversion to C++/CLI), or C# (proof by differential tests). The
  VS2003 pilot matched every function it tried, so matched MC++ is the route
  ([PLAN.md](PLAN.md) phase 3A), with C# only as a fallback.
