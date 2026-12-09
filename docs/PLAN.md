# Plan: from JungleFlasher.exe to trusted, rebuildable source

The goal is source that people can maintain for console repair (pairing a working drive to a
different console) and that can be *shown* to send the same drive commands as JungleFlasher 0.1.96.
Every phase keeps a machine-checkable link back to the released program.

```
release ──tools/jfref (phase 1, done)──► reference ──ildasm/rewrite/ilasm (done)──► IL-identical rebuild (oracle)
   │                         ▲               │                                      ▲
   └─ verify_reference ──────┘ names only    ├─ names.json (phase 2) ───────────────┤ IL comparison / differential tests
      de4dot build (most bodies rewritten)   ├─ VS .NET 2003: matched MC++ (phase 3A) ┘
                                             └─ ILSpy ──► C# port (phase 3B) ─────────┘
```

## Phase 0: baseline (done)

- Hashes of the released and de4dot binaries recorded; the scripts refuse other inputs.
- Analysis tools: `tools/inspect_pe.py`, `tools/ida_crt_startup.py`; findings in `docs/ANALYSIS.md`.
- `decompile.ps1` reproduces the ILSpy project and measures the compile gap.
- `build.ps1` rebuilt the de4dot build IL-identically (872/872 methods; still available as
  `-Source de4dot`).
- `tools/verify_reference.py` checks the de4dot build against the release: no unexplained differences,
  but de4dot's control-flow cleanup rewrote 512 of 870 bodies and changed 195 headers, so it is not the
  compiled code (ANALYSIS §5).

## Phase 1: a reference that is the release, minus the obfuscation

1. **Minimal deobfuscation. Done.** `tools/jfref` (C# on dnlib, compiled from a copy patched by
   `tools/jfref-dnlib.patch`) produces `work/ref/JungleFlasher.exe` from the *release*, undoing only
   what Spices.Net did:
   - each string decryptor call → `ldstr` of the decrypted string (same size, so no offsets move);
   - the 14 proxies → the moved body put back exactly as stored;
   - the resource-name scrambler → plain `ResourceManager`, resources renamed back (names verified by
     the hash);
   - the obfuscator's types, the markers and the decoy removed;
   - every other method body, header, local signature and exception section kept as compiled;
   - de4dot's names taken through the pairing `verify_reference.py` computes (names only, no code).

   Gate (in `build.ps1`): `verify_reference.py` against the release reports all 870 bodies as the
   release's IL, all 870 byte-identical apart from token numbers, 0 rewritten, 0 unexplained
   (`reports/verify_jfref.txt`). Details: ANALYSIS §5.
2. **IL-identical rebuild of the reference. Done.** `build.ps1` now rebuilds the reference by default:
   870/870 bodies identical, and `tools/header_compare.py` allows only the header details ilasm can't
   reproduce (ANALYSIS §7). `rewrite_il.py` needed no changes.
3. **Smoke test in a VM** (Windows 10/11 with .NET 3.5, and/or the Windows XP VM with .NET 1.1, which
   is the original's own runtime): run the original and the rebuild side by side. Compare startup (the
   log text box, `HKCU\JungleFlasher` writes, the portio driver install), opening and saving firmware
   files, the key database form, and drive detection with no drive attached. Capture any exception. A
   crash here most likely means the replacement CRT layer, not the IL.
4. **Spare-PC hardware test**: one sacrificial drive per family, reading operations before any writes.
   Compare the rebuild's `jf.log`/output with the original's on the same drive.
5. **Command-transcript shim** (prepares phase 4): add a `-Shim` option to `rewrite_il.py` that
   retargets the device-facing imports (`CreateFileA`, `DeviceIoControl`, `ReadFile`/`WriteFile`, the
   `usb_*` calls, the port I/O path) from their real DLLs to a small native `jfshim.dll` (C, VS 2022).
   The shim logs every call with its buffers and either forwards it or **emulates a drive** from a
   firmware image. Because only `pinvokeimpl` strings change, the IL comparison still passes.
6. Narrow the CRT replacement: the real STL helpers from `msvcp71.dll` (on this PC, same build as JF),
   or VS2003's debug runtime DLLs from the XP VM.

Exit: the reference passes the verifier, the rebuild behaves like the original in a VM and on
hardware, and the shim records a complete transcript of an operation.

## Phase 2: names (makes everything after it readable)

De4dot left `Form1`, `FreeKey` and the event handlers (`Form1_Load`, `DumpDrive_Click`, …) but
everything else is `smethod_N`, `method_N`, `GStructN`, `int_N`.

1. Keep a `names.json` (type, method, field and parameter renames) under version control, and apply it
   to the IL text before ilasm and before decompiling. Renaming at the IL level means the C#, the
   rebuild and the IL comparison all see the same names. The comparator just needs the same map. Note
   that renaming a form type means renaming its `.resources` too (`ResourceManager(Type)` looks it up
   by the type's name).
2. Sources of names, cheapest first:
   - Win32 and CRT calls and their struct sizes (`SCSI_PASS_THROUGH` and friends, `SP_DEVINFO_DATA`,
     `DCB`, `COMMTIMEOUTS`, `OVERLAPPED`, `SYSTEM_INFO`…) name the opaque `GStructN` types.
   - String literals in the 661 globals and the decrypted strings: log and error messages (`"Failed to
     open drive "`, `"ATA command error"`).
   - What is already known about the drives: DvdPairTool's `PAIRING_ANALYSIS.md`/`HITACHI.md`
     (vendor CDBs, Hitachi read routines, key slots) and JungleFlasher's own documentation in the
     `Documentation` folder.
   - WinForms wiring: `InitializeComponent` connects controls to handlers, and the control text names
     the feature.
3. Spend an hour on **Spices.Net's decompiler** (already installed) to see whether it emits usable
   MC++ for this mixed-mode image. If it does, it is the starting point for phase 3A.

Exit: every method a phase-3 reader will touch has a meaningful name; the rebuild still passes `build.ps1`.

## Phase 3: source. The pilot chose 3A

**Pilot (VS .NET 2003 in the XP VM). Done: 77 of 77 method bodies match, 37.5% of the program's IL.**

1. Compiler: the VM's `cl` prints `13.10.3077` (RTM), what JungleFlasher was built with. `vm/` runs the
   build there from this PC (WORKBENCH.md, "The XP VM").
2. Build settings recovered: `/clr /Od /MTd /Zi /EHsc`, linked with base relocations (ANALYSIS §8).
3. Written in MC++ (`pilot/`), in three rounds. First: five global helpers, the whole `Job_history` form
   (designer `InitializeComponent` and a Load handler), and the MD5 class plus its `std::string` wrapper,
   which covers destructor unwinding, `sprintf`, file I/O, 30 STL instantiations and a C++ `catch (...)`.
   Second, the cases C# can't express: `FreeKey_Load` (42,201 byte stores, its 132 arrays generated by
   `tools/gen_arrays.py`), a native callback (`FixSerial`'s CBT hook, passed to `SetWindowsHookExA`) and
   managed `catch` blocks. Third: the libusb-win32 layer (byte-packed structs), a sparse and a dense
   `switch`, and a first slice of `Form1`: its 417 fields (`tools/gen_class.py`), its 61,888-byte
   designer `InitializeComponent` (`tools/designer_to_mcpp.py`, from ILSpy's C#), the constructor,
   `Dispose`, the assembly resolver and the Hitachi drive search. Compared with `tools/match_il.py`
   (structural, with a pairing instead of names), `reports/pilot_match.txt`.
4. Result: all 77 bodies (522,151 bytes of IL) byte-identical to the reference apart from token numbers;
   types, fields, literals, pointer globals and custom attributes identical too. The first two rounds
   matched on the first compile; the third needed two fixes to the designer translation and one
   reference too few in `method_361`. Every near miss was a fact about the original source: two fields
   the author made `public`, the hook procedures in a translation unit of their own, string literals in
   the ANSI code page, `GetDriveType`'s result kept in an `int` local. The rules found (local slots
   ordered by use count, switch forms, literal pooling...) are in ANALYSIS §8.

**3A, chosen: matched MC++ source.** The plan for the whole program, in phases (A: everything compiles,
with stubs; B: function by function, drive code first; C: whole-program identity), the per-function
workflow and the playbook of rules are in [DECOMPILATION.md](DECOMPILATION.md). Every matched function
is proven to be the original. Then convert the matched MC++ to C++/CLI for VS 2022 (syntax only:
`__gc*` → `^`, `__gc new` → `gcnew`, properties, events), and test that conversion against the oracle
(phase 4). This route avoids every C#-specific transform below.

**3B, the fallback: readable C# port** (only for code that turns out not to match). Target C#, .NET Framework 4.8, x86, same WinForms and SHDocVw
interop. Produce it with a **re-runnable transformer** over ILSpy's output, either an ILSpy transform
or a Roslyn rewriter, never with hand edits until the output stabilizes, so name improvements from
phase 2 flow through. Transforms, in order of importance (counts from
`reports/csharp_decompile_stats.txt`):

1. Globals → one unmanaged block initialized from the original data bytes, with the 24 relocations
   applied (640 lost initializers, 1,752 address-of uses).
2. The 141 natives → `[DllImport]` (same mapping as `rewrite_il.py`; CRT → `msvcrt.dll`, cdecl, `__arglist`).
3. Per-byte store blocks → `static readonly byte[]` (≈96,000 lines; the two 42,500-line `FreeKey` handlers).
4. Callback pointers → kept-alive delegates.
5. C++ unwind and filter patterns (188 + 5 sites) → `try/finally` and `catch`.
6. `Main` instead of the native entry.
7. Leftover compiler-shape fixes (the 1,562 probe errors).

Exit: zero build errors, the app starts, and the phase-4 tests run.

## Phase 4: proof of equivalence

For 3A, identical IL is the proof for the matched MC++; the tests below cover the C++/CLI conversion.
For 3B they are the whole proof.

1. **Pure functions** (checksums, crypto, key and serial handling, firmware parsing): an x86 test
   runner loads the Level-1 rebuild by reflection, calls the original method and the port's method
   with the same generated inputs, and compares the results and output buffers.
2. **Device behavior**: drive both builds through the same operations against `jfshim` drive
   emulation, built from real firmware images (JungleFlasher's `firmware` folder and the dumps in
   `Y:\Xbox 360\_Console Data\_DVD_Firmware`; never print their keys). Require **byte-identical
   command transcripts**: CDBs, IOCTL buffers, port I/O, USB packets.
3. **Hardware confirmation** on spare drives, for the operations the transcripts cover.

Exit: transcripts identical for every operation the port exposes. Only then is the port trusted with a
customer's drive.

## Later / optional

- Refactor the port (split the 44,000-line `Form1`, replace the STL `std::string` structs with
  `string`), keeping the phase-4 tests green.
- Features the source enables, e.g. drive access paths that don't need the test-signed `portio`
  kernel driver on modern Windows.

## Rough size

| Phase | Size | What dominates |
| --- | --- | --- |
| 1 | Small to medium | Setting up the VMs and a spare PC; writing `jfshim` (the reference and its rebuild are done) |
| 2 | Medium, open-ended | Naming 160 global functions, about 700 form-class methods and 255 structs. Can stop at "enough". |
| 3 pilot | Done | `vm/`, `pilot/`, `tools/match_il.py`, `gen_arrays.py`, `gen_class.py`, `designer_to_mcpp.py`; 77/77 bodies match |
| 3A phase A | Done | `src/`: the whole program builds, every method written or stubbed; 114/114 written bodies match, 74.7% of the IL (`reports/src_match.txt`) |
| 3A phase B | Done | Every method written: 870/870 bodies match, 100% of the IL (`reports/src_match.txt`) |
| 3A phase C | Small to medium: 2–4 sessions (DECOMPILATION.md) | The whole program: definition order, data layout, resources |
| 3B | Large | Transforms 1–3. Once they work, the rest is mechanical. |
| 4 | Medium | The emulated-drive harness. DvdPairTool's off-console fake drive is a precedent. |
