# Full decompilation: plan and playbook

How to get from the pilot, via `src/`, to MC++ source for all of JungleFlasher 0.1.96 whose compiled IL is the
reference's, function by function and then as a whole program. Written for picking the work up session
after session: start here, run the build and the matcher to see where things stand, take the next batch.

## Where it stands (2026-12-08, end of phase A)

`src/` is the whole program: every one of the reference's 870 method bodies exists in it, written or as a
stub with the reference's signature, and it builds in the XP VM. `tools/match_il.py` finds **114 of 114
written bodies identical to the reference** apart from token numbers: 1,039,991 of 1,392,191 bytes of IL
(74.7%). The 728 stubs all have the reference's signature and flags; 28 STL instantiations aren't emitted
yet (they come with the code that uses them).

| Type | Bodies | IL bytes | MATCH | IL matched |
| --- | ---: | ---: | ---: | ---: |
| `FreeKey` | 26 | 910,019 | 6 | 99.6% |
| `Form1` | 574 | 375,688 | 5 | 16.8% |
| `<Module>` (global functions) | 159 | 70,825 | 65 | 69.6% |
| 10 other forms and `Class0` | 111 | 35,659 | 38 | 58.0% |
| **Total** | **870** | **1,392,191** | **114** | **74.7%** |

Constructs proven so far: designer code (all 12 forms' constructors, `Dispose` and `InitializeComponent`,
the largest 61,888 bytes), STL `std::string` code with destructor unwinding, C++ `catch (...)` filters,
managed `try`/`catch` (including `continue` out of a catch), `sprintf`/CRT calls, byte-packed native
structs (libusb, SetupAPI), native callbacks (`__unep`), byte-store blocks, sparse and dense `switch`,
native string literals, GUID globals, a `__gc` class with a destructor, a static constructor, and the
fields of every class with their exact types and access.

What remains is about 352 KB of IL in 756 bodies, nearly all of it ordinary code to write by hand:
`Form1`'s 569 methods (370 KB with the designer code done, 314 KB without), 66 global functions and the
other forms' 58 event handlers and helpers.

## Definition of done

1. **Every body matches**: `match_il.py` reports all 870 bodies MATCH, no STUBs, no other issues. Each
   function is then proven to be the original.
2. **The whole program matches**: our exe's metadata is the reference's table by table, in the same order
   (types, methods, fields, parameters, member references, signatures, custom attributes), with the same
   native globals and data, vtfixups, resources and manifest. What remains different from the release is
   then only what the obfuscator and the author's signing key did, and build paths and timestamps.
3. Then the C++/CLI conversion, proven by the differential tests of PLAN phase 4.

## Phases

### Phase A: the whole program compiles (done, 2026-12-08)

`pilot/` became `src/`, a source tree for the whole program in which every method exists, written or
stubbed, so that every later session only replaces stubs.

1. The translation units, one per group of global functions (their method order is their source order),
   plus one per form. To be confirmed in phase C:

   | Methods (`<Module>::smethod_N`) | What | File |
   | --- | --- | --- |
   | 0–21 | drive register access through the X360USB or the portio driver, ATA command helpers with timeouts, logging (`fprintf`); 4–6 written | `ata.cpp` |
   | 22–30 | Xecuter X360USB PRO over libusb-win32 (written) | `usbdev.cpp` |
   | 31–35 | per-form MessageBox-centering CBT hooks (33 written) | `hooks.cpp` |
   | 36–80, 90–99 | STL instantiations (`std::string`, allocator, char traits) | none: they come from `<string>` when the callers use it the same way |
   | 81–87 | the search for the drive's ATA channel: SetupAPI, and a PCI bus scan (85 written) | `setupdi.cpp` |
   | 89 | `WinMain`, and `Class0` (a named mutex) | `main.cpp` |
   | 100–117 | MD5 and its wrapper (written) | `md5.cpp`, `md5wrapper.cpp` |
   | 118–126 | device instances, eject and re-enumeration (123 written) | `devinst.cpp` |
   | 127–131 | storage queries over `DeviceIoControl` | `storage.cpp` |
   | 132–141, 146–158 | portio kernel driver: install/remove, port I/O IOCTLs (133, 146, 147, 149 written) | `portio.cpp` |
   | 142–145 | `_lrotl`/`_lrotr` crypto (key handling) | `crypto.cpp` |

   The forms keep the designer's layout: one header per form with the whole class in it (`Form1.h` ...),
   and a translation unit that includes it (`Form1.cpp` ...), which also defines the form's hook `HHOOK`
   where it has one.
2. `tools/gen_class.py --all` wrote each form's header once: the fields in metadata order with their
   access, every method in metadata order, the designer's constructor and `Dispose`, and
   `InitializeComponent` from `tools/designer_to_mcpp.py`. `--globals` wrote the global functions' stubs.
   Both print the exact signature: `long`/`unsigned long` for `IsLongModifier`, `__stdcall` for
   `CallConvStdcall`, `T&` for `IsCXXReferenceModifier`, `T*` for a managed byref of a value type
   (`WndProc(Message*)`), and the `FullTrust` demand on `WndProc`. The headers are edited by hand since.
3. The program's own native structs that aren't identified yet are placeholders of the right size in
   `src/structs.h` (`GStruct3`, `GStruct4`...): replace one with its real layout when a function that
   uses it is written (`GStruct86` already has its first fields).
4. The byte blocks: `FreeKey::comboBox1_SelectedIndexChanged` initializes exactly `FreeKey_Load`'s 132
   arrays, so one generated include serves both; `<Module>::smethod_85` is a PCI scan around a 3,678-byte
   table of IDE controllers. Both matched, which with the designer code brings the total to 74.7%.
5. `src\build.cmd` builds it all in the VM (or one unit: `src\build.cmd FreeKey`), and `src\pairs.txt`
   pairs every class and `<Module>` by name, so that stubs keep their reference names (`smethod_N`,
   `method_N`) and a written function with a new name gets one pair line.

Found on the way (also in the playbook below): every form's constructor, `Dispose` and designer code
matched on the first build; one label in the `FreeKey` handler is a native literal (`"..."`, where the
others are `S"..."`), which ILSpy's C# hides; `Class0::method_1` is the `__dtor` the compiler adds to a
`__gc` class with a destructor; `Welcome`'s `.cctor` is a static constructor. Native globals used only
by unwritten code are left to phase B (step 5 of the original plan): written code so far needed none
beyond string literals and a few `HHOOK`s.

### Phase B: function by function (most of the work)

Replace stubs with written functions, in this order:

1. **The drive-facing code first**, since its exactness is the point of the project: the register and ATA
   layer (0–21), portio (132–141, 151–158), storage and SetupAPI (81–87, 118–131), then `Form1`'s 69
   methods that send drive commands (38,648 bytes of IL: the Hitachi, Lite-On, BenQ and Samsung flows).
2. The key handling: the crypto (142–145) and the key/serial code in `Form1` and `FixSerial`.
3. The rest of `Form1` (UI handlers, settings in `Form1_Load`), the small forms, `WinMain`.
4. The STL instantiations, which should match once their callers do.

A session can take 30–60 functions, more when they are small. The progress table at the top of
`reports\*_match.txt` shows where things stand.

Per function:

1. Read it: `work\venv\Scripts\python.exe tools\show_il.py --short <name>`, next to ILSpy's C# in
   `work\cs\ns0\` (good for structure, wrong about native code: `Unsafe.AsPointer(ref global::...)` is a
   native global, often a string literal whose text `show_il.py` doesn't show but `work\il\jf.il`'s `.data`
   does).
2. Write the MC++ in its TU, replacing the stub in place (a class method keeps its place in the header,
   which is its declaration order), following the playbook below. A global function gets a readable name
   and a line in `src\pairs.txt`; a class method may keep its reference name (it then pairs by name) or
   get a new one and a pair line.
3. Build in the VM: `.\vm\vm.ps1 'src\build.cmd' -TimeoutSec 900` (about two minutes); for a quick
   compile check, `.\vm\vm.ps1 'src\build.cmd <unit>'` compiles one TU.
4. Run `match_il.py` (README, "The XP VM"). For a difference, its diff shows both sides; the playbook
   explains most of them.

A useful tool to write early in phase B: a draft generator that extends `designer_to_mcpp.py`'s expression
translator to ordinary method bodies (string concatenation to `String::Concat`, `this.` to `this->`,
native globals to their literal text, pointer arithmetic). Its output is only a draft for a person to fix;
the matcher decides.

### Phase C: the whole program

Make the build identical as a whole: TU order on the link line and definition order within each TU (they
fix the method, field and type table order), the native globals' layout in `.data`/`.rdata` (each TU's
globals are contiguous, which also confirms the TU boundaries), `__unep` pointer globals and vtfixup
order, string literal pooling, resources (the forms' `.resources`, the embedded interop assemblies and
portio drivers), assembly attributes and references. The comparator for this still has to be written; it
can grow out of `verify_reference.py`'s positional pairing: pair every table's rows by position and report
the first divergence in each table.

Open question for this phase: which DDK the author had. VS .NET 2003's Platform SDK lacks `cfg.h` (needed by
`cfgmgr32.h`, and JungleFlasher calls `CM_*` functions) and `ntddscsi.h` (`SCSI_PASS_THROUGH_DIRECT`). The
pilot declares what it needs by hand; IL doesn't care, but the order of native type definitions may.

### Phase D: C++/CLI and the proof of behavior

PLAN phases 3A (conversion) and 4 (differential tests against the IL-identical rebuild).

## Playbook: writing MC++ that VS .NET 2003 compiles to the reference's IL

Everything here was found while matching the pilot (details in ANALYSIS §8).

**Build.** `cl` 13.10.3077, `/clr /Od /MTd /Zi /EHsc /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS`; link
`/DEBUG /ASSEMBLYDEBUG /SUBSYSTEM:WINDOWS /FIXED:NO`. Source files in the ANSI code page (Windows-1252):
the compiler converts `S"..."` literals to UTF-16 from it, so UTF-8 source turns "Pógó" into "PÃ³gÃ³".

**Local variable slots.** Locals are numbered by how often the function refers to them, most first (so the
busiest get the one-byte `ldloc.0`–`3`), ties in reverse order of first reference. A struct or array
counts once, taking its address doesn't count, and the compiler's null-initialization of a `__gc` pointer
local at function entry counts once. Names, declaration order and declaration style never matter. So
natural code reproduces the order; a slot-order difference means a reference too many or too few
somewhere (a missing temporary, an expression written twice). The null-initializations at entry are in
declaration order, which recovers the declaration order of `__gc` pointer locals.

**Literals.** `S"text"` compiles to `ldstr`. A plain `"text"` where a `String*` is expected compiles to
`newobj String(int8*)` on a native string literal. Native literals appear in the reference as `<Module>`
globals (`struct18_12`), one per distinct text: the release has a single `"\r\n"` for all of `Form1`'s
uses, and `","` is shared by `Form1` and `DataBaseView`. In our build a literal's global is named by its
mangled name (`??_C@_03...`), which is what lets identical ones merge. Read their text from
`work\il\jf.il`'s `.data` directives.

**switch.** Dense cases compile to an IL `switch`, even partly dense ones (cases 1–4 and 200 gave a
200-entry table); sparse ones to a compare chain. A switch on a local or parameter uses it directly; a
switch on any other expression stores it in a temporary of the expression's type first. An `int` local
holding a `UINT` result (`int type = GetDriveType(...)`) was the original's way to an `int`.

**if/else and loops.** Written naturally they match. `while (true)` tests the constant; `break` and
`continue` are plain branches, and `continue` out of a `catch` is a `leave` to the loop's increment.

**Exceptions.** `try`/`catch (Exception* e)` gives a catch clause; C++ `catch (...)` gives a filter clause
with `__CxxExceptionFilter`; C++ destructors give fault clauses with `__CxxCallUnwindDtor`. VS2003 leaves
a stale class token in finally/fault clauses, which the matcher ignores and counts.

**Native types.** Byte-packed structs (libusb's, SetupAPI's on x86) show as `unaligned. 1` on every access.
A pointer to an incomplete type (`usb_dev_handle*`) is `void*` in signatures. A native array local is its
own value type (`$ArrayType$...`, the reference's `StructN`); a partial initializer `= {0}` gives one store
and an `initblk`.

**Functions and globals.** Methods are in definition order within a TU. A global function whose address
is taken (a callback) gets a vtfixup and an `__unep` pointer global, public when the function is defined in
the same TU or inline, privatescope when it is defined in another TU. Field and type access is as
declared: the designer declares controls private, and the author made a few public.

**Designer code.** Write it as the VS .NET 2003 designer did: `this->x->Size = System::Drawing::Size(...)`,
`__mcTemp__N` arrays filled element by element for `AddRange`, `__try_cast<T*>` for resources and
`ISupportInitialize`, delegates as `new System::EventHandler(this, &Form::handler)`. `designer_to_mcpp.py`
does this from ILSpy's C#.

**ILSpy hides native literals.** A `String*` built from a native literal (`ldsflda` of a `StructN` global,
then `newobj String(int8*)`) shows in ILSpy's C# as an `Unsafe.AsPointer(...)` expression, or not at all
when a filter drops those lines: check the IL. The text is the global's initial data (`match_il.py`'s
`Matcher.read` reads it). `FreeKey`'s handler sets one label from `"..."` where every other one is `S"..."`.

**Compiler-made members.** A `__gc` class with a destructor gets `Finalize` (the destructor's body) and a
public `__dtor` (`GC::SuppressFinalize`, then `Finalize`), which the reference calls `method_N`: pair it in
`src\pairs.txt`. A `.cctor` is a `static X()` constructor. `WndProc` overrides carry
`[PermissionSet(SecurityAction::Demand, Name="FullTrust")]`.

**JungleFlasher's bugs are part of the original.** Keep them: `method_361` `sprintf`s 3 bytes into a
1-byte buffer and calls `CloseHandle(INVALID_HANDLE_VALUE)`, and its `continue` skips the drive-mask shift;
`smethod_25` sends a write command without copying the data; the hook procedures unhook an `HHOOK` they
never set; `smethod_85` fills a channel record for a VIA controller's BAR 0 without counting it. A fix
belongs in the later C++/CLI port, after the matched source exists.

## Working across sessions

- Start each session by building and running `match_il.py`; the progress table at the top of the report
  is the state. `docs/DECOMPILATION.md` (this file) and ANALYSIS §8 are the knowledge; add new playbook
  rules here when a function teaches one.
- Commit only at the end of a major phase or when the user says to (CLAUDE.md), with the progress line
  in the message. Keep the repository private: `src/` is a reconstruction of JungleFlasher's source.
- Never run the original or the rebuilt exe on the main PC (README).

## Rough size

| Phase | Sessions | What dominates |
| --- | --- | --- |
| A | 1 (done) | `gen_class.py --all`, the other forms' designer code, the byte blocks |
| B | 15–25 | about 700 functions written by hand (352 KB of IL); the drive code first |
| C | 2–4 | definition order, data layout, resources |
| D | see PLAN | C++/CLI conversion, recording/fake-drive harness |
