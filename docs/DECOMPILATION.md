# Full decompilation: plan and playbook

How to get from the pilot, via `src/`, to MC++ source for all of JungleFlasher 0.1.96 whose compiled IL is the
reference's, function by function and then as a whole program. Written for picking the work up session
after session: start here, run the build and the matcher to see where things stand, take the next batch.

## Where it stands (2026-12-08, phase C done with two known differences)

`src/` is the whole program with every method written, and it builds in the XP VM. `tools/match_il.py`
finds **all 870 of the reference's method bodies identical to the reference** apart from token numbers:
all 1,392,191 bytes of IL, no stubs, no issues outside the bodies (the one "other difference" left,
`smethod_159` against `new[]`, is the obfuscator's name for the CRT's `operator new[]`).

Phase C's comparator, `tools/match_program.py`, finds the build **the release's as a whole program**
apart from what the obfuscator, the signing key, the build paths and times and the build machine did:
every metadata table row by row, all 870 IL bodies byte for byte *with* their token numbers, the
initialized data, the method and data addresses, vtfixups, imports, base relocations, resources and the
assembly. Two known differences remain open (phase C below): the order of the zero-filled storage in
`.bss` (27 globals' addresses, which the CRT's `.bss` addresses follow), and two C++ objects the release
links that add nothing else (one fits the template's `stdafx.cpp`).

| Type | Bodies | IL bytes | MATCH | IL matched |
| --- | ---: | ---: | ---: | ---: |
| `FreeKey` | 26 | 910,019 | 26 | 100% |
| `Form1` | 574 | 375,688 | 574 | 100% |
| `<Module>` (global functions) | 159 | 70,825 | 159 | 100% |
| 10 other forms and `Class0` | 111 | 35,659 | 111 | 100% |
| **Total** | **870** | **1,392,191** | **870** | **100%** |

Phase B wrote everything phase A had left as a stub, all of it matched by building and running the
matcher:
- the global functions: the ATA layer, portio, device enumeration, SetupAPI, the USB hub walk, the hooks
  and the AES;
- all 574 of `Form1`'s methods: the 184 drive methods (the register-level vendor commands, the port I/O
  wrappers, the X360USB PRO's libusb transfers, the SCSI and ATA flows), the key, serial and firmware-slot
  code, `Form1_Load` and the UI handlers;
- the other forms' handlers and `WinMain`;
- the STL instantiations, which the compiler emits once the callers use `<string>` the same way.

Constructs proven: designer code (all 12 forms' constructors, `Dispose` and `InitializeComponent`, the
largest 61,888 bytes), STL `std::string` and `md5wrapper` code with destructor unwinding, C++ `catch (...)`
filters, managed `try`/`catch` (including `continue` out of a catch), `sprintf`/CRT calls, byte-packed
native structs (libusb, SetupAPI), native callbacks (`__unep`), byte-store blocks, sparse and dense
`switch`, native string literals and data tables, GUID globals, a 2-D managed array, a `__gc` class with a
destructor, a static constructor, and the fields of every class with their exact types and access.

Next: the user decides whether to research the `.bss` difference; then phase E.

## Definition of done

1. **Every body matches**: `match_il.py` reports all 870 bodies MATCH, no STUBs, no other issues. Each
   function is then proven to be the original.
2. **The whole program matches**: our exe's metadata is the reference's table by table, in the same order
   (types, methods, fields, parameters, member references, signatures, custom attributes), with the same
   native globals and data, vtfixups, resources and manifest. What remains different from the release is
   then only what the obfuscator and the author's signing key did, and build paths and timestamps.
3. Then the C++/CLI conversion, proven by the differential tests of PLAN phase 4.
4. A Visual Studio solution that builds the matched source, tagged as the known good starting point for
   modifications (phase E).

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
   | 127–131 | the USB hub walk (USBView's), string descriptors | `usbhub.cpp` (was `storage.cpp`) |
   | 132–141, 146–158 | portio kernel driver: install/remove, port I/O IOCTLs (133, 146, 147, 149 written) | `portio.cpp` |
   | 142–145 | AES: `rijndael-alg-fst.c` v3.0 (`_lrotl`/`_lrotr` byte swaps) | `crypto.cpp` |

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

### Phase B: function by function (done, 2026-12-08)

Replace stubs with written functions, in this order (all four steps are done):

1. **The drive-facing code first**, since its exactness is the point of the project: the register and ATA
   layer (0–21), portio (132–141, 151–158), storage and SetupAPI (81–87, 118–131) (all done), then
   `Form1`'s methods that call the drive layer: 184 of them, about 113 KB of IL (the Hitachi, Lite-On,
   BenQ and Samsung flows). **Done** (all 184 match).
   `tools\drive_calls.py work\il\jf.il --drive --written reports\src_match.txt` lists them with what
   they call and marks the matched ones.
2. The key handling: the crypto (142–145) and the key/serial code in `Form1` and `FixSerial`.
3. The rest of `Form1` (UI handlers, settings in `Form1_Load`), the small forms, `WinMain`.
4. The STL instantiations. They matched once their callers did, except five that no IL calls (the debug
   STL's copy constructors of `allocator<void>`, `_DebugHeapString`, `_Timevec` and `locale`, and
   `_DebugHeapString`'s destructor): the compiler emits them all the same, and the matcher reaches them only
   through their lines in `src\pairs.txt` (the 18 functions they call then pair through calls).

A session can take 30–60 functions, more when they are small. The progress table at the top of
`reports\*_match.txt` shows where things stand.

Batches of look-alike methods go fastest: `tools\il_diff.py method_A method_B ...` shows how each
differs from one read in full (often a command byte or a buffer size), so one is written and the rest
generated; `tools\apply_methods.py <batch.txt>` puts a batch of written methods in place of their stubs
in `Form1.h` (`--replace` also replaces methods already written, to redo one after a failed match;
`--bodies` takes blocks of body statements only and keeps the stub's signature and parameter names, which
is the fastest way to write a batch: `@@ method_N`, then the statements indented with two tabs). Keep
the batch files outside the repository. Write a batch with a small Python generator (shared snippets such
as the hooked message box or the KeyDB lookup as functions), saved with an editor rather than a shell
heredoc: heredocs mangle the `\\` of C++ escapes.

Native data a method reads (a key table, uploaded drive code) is generated, not typed:
`tools\gen_globals.py` writes `work\src_gen\form1_data.inc`, which `Form1.cpp` includes (the command is in
the README). Add the new global's `structN_k=name` to `src\form1_data.txt` (the list that command reads) and
an `extern` to `Form1.h`.

Per function:

1. Read it: `work\venv\Scripts\python.exe tools\show_il.py --short <name>`, next to ILSpy's C# in
   `work\cs\ns0\` (good for structure, wrong about native code: `Unsafe.AsPointer(ref global::...)` is a
   native global, often a string literal whose text `show_il.py` doesn't show but `work\il\jf.il`'s `.data`
   does).
2. Write the MC++ in its TU, replacing the stub in place (a class method keeps its place in the header,
   which is its declaration order), following the playbook below. A global function gets a readable name
   and a line in `src\pairs.txt`; a class method may keep its reference name (it then pairs by name) or
   get a new one and a pair line.
3. Build in the VM: `.\vm\vm.ps1 'src\build.cmd' -TimeoutSec 900` (about five minutes now that `Form1` is
   large; run it in the background and decode the next methods meanwhile); for a quick
   compile check, `.\vm\vm.ps1 'src\build.cmd <unit>'` compiles one TU.
4. Run `match_il.py` (README, "The XP VM"). For a difference, its diff shows both sides; the playbook
   explains most of them.

A useful tool to write early in phase B: a draft generator that extends `designer_to_mcpp.py`'s expression
translator to ordinary method bodies (string concatenation to `String::Concat`, `this.` to `this->`,
native globals to their literal text, pointer arithmetic). Its output is only a draft for a person to fix;
the matcher decides.

### Phase C: the whole program (done 2026-12-08, with two known differences)

The build is the release as a whole program, by `tools/match_program.py` (README: the command, and
`MATCH_PROGRAM_DUMP=<dir>` for both sides' rows, the pairings, differing bodies and unexplained bytes). It
compares the release itself, not the reference, wherever the reference's writer may have changed bytes:
- the definition tables (TypeDef, MethodDef, Field): reference row k against ours, all in place;
- every other table by position against the release's rows, less the obfuscator's (found by
  reachability): TypeRef, MemberRef, StandAloneSig, TypeSpec, AssemblyRef, CustomAttribute, FieldMarshal,
  DeclSecurity, ClassLayout, FieldRva, NestedClass, Param: all equal;
- the IL bodies' raw bytes with their token numbers: all 870 equal;
- the native layout: method addresses, global addresses, vtfixup slots, base relocations, every byte of
  every section;
- the headers (the PE header, the linker's rich header) and the assembly: version, key, references,
  attributes, manifest resources.

Explained, and not counted:
- The obfuscator's work:
  - its rows, its `.odata` section and the checksum;
  - its re-sort of the CustomAttribute table, which reordered rows within an owner;
  - its string decryptors, and the ResourceManager subclass it constructs in `InitializeComponent`;
  - the 14 bodies it moved;
  - the metadata, which it rewrote in place, 0x98c bytes larger. Everything after the metadata in
    `.rdata` therefore moved: the CodeView record, the vtfixup directory, RTTI, EH tables and import
    tables. It is compared where it went, and every address and RVA of it elsewhere moves with it.
- The signing key: the strong-name signature (the author delay-signed with `jf.snk`).
- Build paths and times:
  - the PDB path in the CodeView record (the author's was `C:\Documents and Settings\Administrator\My
    Documents\Visual Studio Projects\Podges\JungleFlasher\Debug\JungleFlasher.pdb`);
  - the PE time stamp;
  - `AssemblyVersion("1.0.*")`, whose build and revision the linker takes from the time of the build
    (the release's: 2013-09-13 22:28).
- The build machine:
  - the AssemblyRef hashes of mscorlib and System, which hash the framework files the linker saw. The
    VM's .NET 1.1 is 1.1.4322.2407; the author had another update;
  - the libusb-win32 `libusb0.lib`, made by VC6's lib (rich header entry 0x4/8447), where ours is made
    from `src\libusb0.def`.

What it took (each in the playbook below):
- **Translation units and link order.** 25 units, in the release's link order (`build.cmd`): the runs of
  methods and data by unit show the boundaries. The hook procedures are five units, `devinst.cpp` holds
  the device walk, the USB hub walk and the portio IOCTL wrappers, and `AssemblyInfo.cpp` comes first.
- **Names in hash order.** The definition order of a unit's globals, and of the types its locals and
  referenced externals introduce, comes from a hash of names. Names carry `_<tag>` suffixes where needed.
- **Includes and definitions.** `Form1.h` includes the forms in the release's order, and `WndProc` is
  declared before the fields. Out-of-class members are `inline`. Each unit includes what gives the
  release's STL and exception metadata, and the libusb handle is a `void*`.
- **Fault clauses.** Their class token is the unit's own TypeRef index. That showed `WIN32_LEAN_AND_MEAN`
  in `Common_Barcode`, `Form1` and `md5wrapper`.
- **Libraries.** They go on the link line, in a VS .NET 2003 project's order, which gives the import
  order. `libusb0.def` lists all 43 exports, which gives the hints.

Known differences, open (phase C was committed with them, the user's call; whether to research the
first is still the user's to decide). `match_program.py` reports them as known:
1. **The `.bss` layout.** The compiler gives every local of a managed function dead storage in its
   unit's `.bss`. Its order follows the compiler's internal counters, not the names (playbook, ".bss").
   Every unit's order differs from the release's, so 27 zero-filled globals are at other addresses, and
   so are 644 addresses of the CRT's own `.bss` in its code and data. Nothing reads the dead storage and
   the globals start zeroed wherever they are, so this changes no behavior. Matching it would need each
   unit's exact original declarations.
2. **Two more C++ objects.** The rich header counts 43 objects compiled by `cl` 13.10.3077 in the release
   and 41 in ours: two units that add nothing else to the image.
   - One fits the VS .NET 2003 Windows Forms template's `stdafx.cpp`. The template (`Vc7\VCWizards\mc++winapp`)
     makes `assemblyinfo.cpp`, the form and `stdafx.cpp`. Compiled from the template as one more unit and
     linked with the build's objects (an experiment in `work/sx`), it brings the count to 42 and changes
     nothing else in the image.
   - The other is unidentified: some unit the author added that compiles to nothing.
   - `src/` doesn't have `stdafx.cpp` yet; it can come with phase E's project, which has it anyway.

DDKs: VS .NET 2003's Platform SDK lacks `cfg.h` and `ntddscsi.h`; `src/` declares what it needs by hand
(`cfgmgr.h`, `scsi.h`), and nothing in the image shows a difference from that.

### Phase D: C++/CLI and the proof of behavior

PLAN phases 3A (conversion) and 4 (differential tests against the IL-identical rebuild).

### Phase E: a project to modify (the user's request)

Goal: a known good starting point for changing JungleFlasher. That is source that matches the release,
in a Visual Studio solution that builds it, with the forms open in the designer. Phase E needs only phase
C (the whole program matches), so it can come before phase D.

1. **Freeze the baseline.** Tag the commit where phase C ends (e.g. `jf-0.1.96-matched`) and keep its
   match report. That tag is the known good state: every later change is measured against it.
   `build.cmd` stays the build that proves it.
2. **A VS .NET 2003 solution** in `src/`: `JungleFlasher.sln` and `JungleFlasher.vcproj`, with:
   - every translation unit and header;
   - `build.cmd`'s compiler and linker settings;
   - the framework references and the two SHDocVw interop assemblies;
   - the libusb import library;
   - each form's `.resx` next to its header, compiled to the release's resource names;
   - the embedded resources (the interop assemblies and the portio drivers);
   - the icon and manifest.

   It works only in the XP VM, since newer Visual Studio versions don't take the old MC++ syntax.
3. **Prove the solution equals the baseline.** Build it in the IDE, then run `match_il.py` (and phase C's
   whole-program comparator) on its output. It must match exactly as `build.cmd`'s output does, before
   anything is changed.
4. **Check the designer.** Open every form in the designer and save it without changing anything, then
   use `git diff` and `match_il.py` to record what the designer rewrites (statement order, formatting,
   the container field's name). If it rewrites anything, find out whether the matching layout survives a
   save, or note which forms to edit by hand. Write the result into this file.
5. **Modify on a branch** from the tag; the tag stays untouched. Against the tagged build, `match_il.py`
   then lists exactly which methods a change touched, which makes each modification easy to review.
   Test the modified program only in a VM or on a spare PC (README).

If phase D is done by then, its C++/CLI port is the other starting point (a modern Visual Studio
project, proven by the differential tests). The same steps apply to it: tag, build, prove, then branch.

## Playbook: writing MC++ that VS .NET 2003 compiles to the reference's IL

Everything here was found while matching the pilot (details in ANALYSIS §8).

**Build.** `cl` 13.10.3077, `/clr /Od /MTd /Zi /EHsc /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS`; link
`/DEBUG /ASSEMBLYDEBUG /SUBSYSTEM:WINDOWS /FIXED:NO`, the libraries on the link line (see "Libraries"),
the release's resources (`gen_resources.py`), delay-signed with its public key (`work/jf.snk`), and
`AssemblyVersion("1.0.*")`. Source files in the ANSI code page (Windows-1252):
the compiler converts `S"..."` literals to UTF-16 from it, so UTF-8 source turns "Pógó" into "PÃ³gÃ³".
`src\build.cmd` sets the include path as the IDE has it (`$(VCInstallDir)include`, so `...\Vc7\include`),
not as vsvars32.bat spells it (`...\VC7\INCLUDE`): the debug STL's `__FILE__` string for `xdebug` is a
native global, and its text carries the spelling.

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
`work\il\jf.il`'s `.data` directives. A `C4129` warning ("unrecognized character escape sequence") is a
lost backslash, not a quirk of the original: the reference's registry paths and file names have real ones
(`S"JF_KeyDB\\SerList"`, `S"\\jf.log"`, the native `"JF_KeyDB_Import\\KeyList"`). Treat it as an error.
ildasm shows a backslash in a string doubled, so compare a literal's text with the decoded string, not with
ildasm's escaped form.

**switch.** Dense cases compile to an IL `switch`, even partly dense ones (cases 1–4 and 200 gave a
200-entry table); sparse ones to a compare chain. A switch on a local or parameter uses it directly; a
switch on any other expression stores it in a temporary of the expression's type first. An `int` local
holding a `UINT` result (`int type = GetDriveType(...)`) was the original's way to an `int`.

**if/else and loops.** Written naturally they match. `while (true)` tests the constant, `for (;;)` doesn't;
`break` and `continue` are plain branches, and `continue` out of a `catch` is a `leave` to the loop's
increment. A jump is never threaded: a `br` to a `br` means a block ended where the second one is (the end
of a then-block jumping over its `else`, then a `break`), which is how to read where `break`/`continue`
stood. `x = c ? a : b` stores once after both values; a store in each branch is `if`/`else`. A `bool`
compared with `== true` is `ldc.i4.1; bne.un`, plain `if (b)` a `brfalse`. Unused locals with initializers
are real (`int outLen = 262;` beside a literal 262): they keep their slots.

More shapes seen in `Form1`'s drive methods:
- `if (x == 0)` and `if (!x)` are `brtrue` over the then-block; `if (x != 0)` and `if (x)` are `brfalse`.
- A then-block that ends in `return`, `break` or `goto` gets no `br` over an `else`. So when the IL has
  none, the original had separate `if`s (`if (st == 0xF2) {...; break;} if (st == 114) {...; break;}`).
  An `if`/`else if` chain whose blocks fall through has a `br` after each block.
- `&` and `|` between comparisons don't short-circuit: each comparison is a value. `(x == K)` is `ceq`,
  `(x != K)` the branchy `bne.un; ldc.i4.0; br; ldc.i4.1`, combined with `and`/`or`
  (`if ((st == 112) | (st == 114) | (st == 115))`). `&&` and `||` are branch chains.
- A retry loop whose test comes after statements is `retry: ...; if (X) { ...; goto retry; }`, and a
  label with backward `goto`s (`rescan:`) where the IL jumps back to the top of a block.
- A busy wait is `while (ReadReg8(ctx.regs.status) & 0x80) ;` (test, `brfalse` out, `br` back).
- Nested `if (a != K) { Sleep(250); if (a != K) {...} } else {...}` gives a cascade whose inner false
  branches all land on the outer then-block's closing `br` (`method_191`'s vendor intro retries).
- `while (c) {...}` tests at the top and jumps back with a `br` at the bottom.
- Since jumps are never threaded, a `br` from inside nested blocks straight to the function's `ret` is a
  `return;` (`method_419`: the success branch ends in `return;`, the failure falls through to a `printf`).
- Inside the scope of a local with a destructor (`std::string`, `md5wrapper`), the compiler splits the
  body into try regions. A conditional jump out of the current region is inverted into a branch to the
  near block plus a `leave` (`if (type == 1) {...} else if ...` is `beq then; leave else`). An early
  `return` is a `leave` to cleanup code that calls the destructors, and that cleanup is placed after the
  statement holding the `return`, where new regions then begin. So its place tells the statement:
  `if (String::Compare(hash, S"...") == 0) { ... } else return;` puts it after the whole `if`/`else` (the
  IL: `brfalse` into the then-block, `leave` to the cleanup), while `if (String::Compare(...) != 0)
  return;` followed by the same statements puts it right after the `if` (`brtrue` to a `leave`, and a
  `leave` into new regions for the rest). Wrapping the rest in `else { }` changes nothing (`method_224`).
- Comparing an enum with its 0 value (`checkBox3->CheckState == CheckState::Unchecked`) is `brtrue`, like
  `x == 0`; with 1 (`CheckState::Checked`, `DialogResult::OK`) it is `ldc.i4.1; bne.un`.
- The vendor command wrappers (`method_265`–`287`, through `method_416`'s libusb exchange) retry with a label:
  `retry: if (tries == 8) return 0; if (method_416(...) == 1) { if (ok) return 1; if (reply[0] != X)
  { tries++; goto retry; } ... } else { tries++; goto retry; } return 0;`. A `bool saved = false;` before
  `saved = bool_2;` is real when the IL stores 0 first.

**Conversions.** Storing an `int` into a narrower variable, field or array element emits no conversion,
but a change of signedness does: an `unsigned char` stored into a `char` element is `conv.i1`, and a
`char` read compared as `(unsigned char)` is `ldind.i1; conv.u1`. Arguments are always converted to the
parameter's type (`port + 6` to `unsigned short` is `conv.u2`). A constant stored into a `char` is folded
signed: `cmd[0] = 0x94` is `ldc.i4.s -108`, so a negative constant in such a store means a `char` array.

**Exceptions.** `try`/`catch (Exception* e)` gives a catch clause; C++ `catch (...)` gives a filter clause
with `__CxxExceptionFilter`; C++ destructors give fault clauses with `__CxxCallUnwindDtor`. VS2003 leaves
a stale class token in finally/fault clauses, which `match_il.py` ignores and counts (see "Fault
clauses").

**Fault clauses.** A fault clause's class token is the unit's own TypeRef for `System.ClassReferenceNull`
(a `.obj`'s token, which the linker leaves as it is), created near the end of the unit. So its index is
about the unit's count of TypeRefs, and the release's values show which headers a unit saw.
`<windows.h>` without `WIN32_LEAN_AND_MEAN` adds `_GUID`, `tagPROPVARIANT` and `tagVARIANT`. The
release's `Common_Barcode`, `Form1` and `md5wrapper` have the lean count (`md5wrapper` includes
`<windows.h>` for nothing but its `_GUID`), while `ata.cpp` has the full one: the release's first
TypeDefs are those three. With the lean header, `Form1.h` needs `<winioctl.h>` for `CTL_CODE`. Only the
units whose fault clauses the linker kept show this. Compare a `.obj`'s TypeRefs with
`tools/objmeta.py`.

**Native types.** Byte-packed structs (libusb's, SetupAPI's on x86) show as `unaligned. 1` on every access.
A pointer to an incomplete type is a TypeRef with no resolution scope in signatures (`valuetype
[*]usb_dev_handle*`); the release has `void**` in libusb's, so JungleFlasher's `usb.h` made
`usb_dev_handle` a `void*` (`src/usb.h`). A native struct's field names,
unions and array sizes don't reach the IL, only the offsets do: `GStruct90`'s serial block at +0x7EC is
0x100 bytes, declared as a union with `serialInquiry` at +0x86C. A native array local is its
own value type (`$ArrayType$...`, the reference's `StructN`); a partial initializer `= {0}` gives one store
and an `initblk`.

**Array locals.** A full brace list gives one store per element, so write every element, trailing zeros
included (`{'J', 'u', ..., 0}`: a string literal initializer gives a `cpblk` instead). The element type
must be the one whose `$ArrayType` the reference's `StructN` pairs with, or the matcher reports the type
pairing as conflicting: `Struct55` is `unsigned char[32]`, `Struct84` `char[40]` (drive-letter buffers:
cast to `unsigned char*` where a function takes that), `Struct37` `unsigned char[40]`, `Struct28`
`unsigned char[16]`, `Struct52` `unsigned char[12]`, `Struct85` `unsigned char[116]`, `Struct20`
`char[1]` (JungleFlasher's `char hex[1]` that `sprintf` writes 3 bytes into). Initializers run in
declaration order, a mid-function declaration's where it stands; arrays nobody reads still have theirs
(`Form1_KeyDown`'s four keys). Element stores into a `cdb` are plain assignments (`cdb[0] = 0xFD;`, index 0
without an `add`).

**The program's data.** `struct38_0` is `channels` (`GStruct86[20]`, the ATA channels found; the selected
one is `channels[comboBox1->SelectedIndex]`), `struct123_0` is `slotPointers` (`GStruct90*[3]`, malloc'd
2,392-byte firmware slot records: type at +0, key at +0x118, image pointer at +0x954; `struct121_0` is an
array of them), `struct122_0` is `usbDeviceList`, `gstruct10_0` is `usbState` (the X360USB PRO's libusb
handles). `src/drive.h` declares the global functions the forms call; `structs.h` the shared structs.
Library code is worth recognizing before writing it: the AES is `rijndael-alg-fst.c` verbatim (its
tables are the standard ones; the matcher compares their data with the reference's).

**Form1's recurring patterns.** A message box is shown inside a CBT hook: `hForm1Hook_cv =
SetWindowsHookEx(WH_CBT, &CBTProcMain, (HINSTANCE)GetWindowLong(pGstruct11_0, GWL_HINSTANCE),
GetCurrentThreadId()); MessageBox::Show(...); UnhookWindowsHookEx(hForm1Hook_cv);` (`hForm1Hook_cv` is
`pGstruct14_10`; `&CBTProcMain` is the `ppInt_12$PST0400024F` load, 273 of them). The selected drive letter
is `letter = (char*)(void*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(comboBox16->Text);`
written as one expression: the compiler makes both `native int` temporaries the reference has. The check
after it is the non-short-circuit `if ((*letter < 'A') | (*letter > 'z'))` (`clt`, `cgt`, `or`). The
SCSI methods use `method_361`'s buffer: `unsigned char buffer[62]`, `spt` at its start, `sense` after the
44-byte `SCSI_PASS_THROUGH_DIRECT`, and fail on `!DeviceIoControl(...) || (sense[2] & 0x0F)`. The ATA
methods open the channel with `InitAtaContext(&ctx, port, 0, 1, timeout)` and use `ctx.regs.<register>`
(`GStruct7`'s names: `data` +0, `lbaLow` +8, `device` +14, `status` +16, `command` +18); a status read is
`st = (unsigned char)ReadReg16(ctx.regs.command)`. `result = MessageBox::Show(...)` stores into an `int`
or `unsigned int` without a cast; a 5-argument `MessageBox::Show` with `MessageBoxDefaultButton::Button2`
is the Yes/No "NOT sent" confirmation. `String::Concat` with more than four strings resolves to the
`params Object[]` overload by itself. Dialogs are created as `ProjectName* project = new ProjectName();
if (project->ShowDialog(this) == DialogResult::OK)`; `Form1.h` includes the self-contained form headers
(`FreeKey.h` and `FixSerial.h` need their TU's hook declarations first, so they wait until a method creates
them) after `#undef`ing windows.h's `MessageBox`, `GetObject`, `CreateDirectory` and `SetCurrentDirectory`,
and `<time.h>` for `method_93`'s `clock()` timing and `Form1_KeyDown`'s session stamp.
The serial-port methods (`method_62` DVDKey32) declare `DCB`, `OVERLAPPED` and `COMMTIMEOUTS` as
`GStruct96`, `GStruct95` and `GStruct94`; `Form1_Closing`'s `SetCommMask(pVoid_0, 64)` is `EV_BREAK`.
A second `HHOOK`, `pGstruct14_9` (`hKeyHook_g`), is set with hInstance 0 by the key warnings
(`textBox11_TextChanged`, `method_26`, `method_119`). `method_11`'s `CreateDC`/`GetDeviceCaps` are in
`gdi32.lib` (see "Libraries"). A `String*[]` from `IDataObject::GetData` is
`__try_cast<String*[]>(...)` into `String* files[]`, and `files->Length` is `ldlen`.

**WinMain** (`smethod_89`) is in `Form1.cpp` with `Class0`, as the VS .NET 2003 Windows Forms template puts
it (its `new Form1()` needs the class): a second instance sends its command line to the first one's hidden
`EasyToFind...` text boxes with `WM_SETTEXT`. An `int32` local holding `StringToHGlobalAnsi`'s result is
`LPARAM path = (LPARAM)(void*)Marshal::StringToHGlobalAnsi(...)`.

**Functions and globals.** Methods are in definition order within a TU. A global function whose address
is taken (a callback) gets a vtfixup and an `__unep` pointer global, public when the function is defined in
the same TU or inline, privatescope when it is defined in another TU. Field and type access is as
declared: the designer declares controls private, and the author made a few public. A form's methods are
compiled both in its own TU and in `Form1`'s (`Form1.h` includes the form headers), and the linker keeps
the copy from the first `.obj` on the link line: `Form1`'s for `FreeKey`, `KeyCR`, `ProjectName`,
`Welcome` and `WorkingFolder`.

**Translation units and link order.** The linker merges every table first-seen, `.obj` by `.obj` in link
order. So the release's methods and data fall into runs, one per unit, and the runs give the units and
their order: 25 units, `build.cmd`'s `UNITS`. A run of IL bodies followed by the same number of native
thunks is one unit: `devinst.cpp` is the device walk, the USB hub walk and the portio IOCTL wrappers
together (24 and 24). The forms are in alphabetical order, with the native units between them.

**Names in hash order.** The compiler emits a unit's defined globals (their Field rows, and their
addresses in `.data`) in the order of a 1,024-bucket hash table of their names: ascending bucket, the
last declared first within a bucket. At the end of the unit it walks the referenced external globals and
functions the same way, each giving the types of its signature their TypeDefs (an array type before its
element type). A function's locals are in a 16-bucket table (the same hash's bucket & 15, ascending, last
declared first within a bucket), and each local's type gets its TypeDef when the walk first meets it.
- The hash function isn't known, but a name's bucket can be measured. Compile a pool: one anchor name of
  known bucket per bucket, then the new names as `int` globals that one function uses. A new name's
  Field row then lands just before the next anchor's (the pool scripts in `work/exp`).
- A name that has to move gets a `_<tag>` suffix that puts it in the right bucket. The tags mean nothing
  else.
- Examples: `src/form1_data.txt` names `Form1`'s data globals this way. `src/freekey_locals.txt` renames
  12 of `FreeKey_Load`'s 132 arrays through `gen_arrays.py --rename`. Locals such as `DumpFile`'s
  `image_a`, `method_62`'s `data_b` and `serial_a`, and the globals `slotPointers`, `usbDeviceList` and
  `FindCommPorts` were renamed the same way.
- A `static` global's Field is named with the unit's `?A0x...` prefix, but its bucket is that of its
  plain name.

**Includes and definitions.**
- Include order matters where it decides which unit or point first meets a type or a string literal.
  `Form1.h` includes the forms in the release's order (`Job_history` first), and its `WndProc` is
  declared before the fields, since the release imports `Message` before the fields' types.
- `DataBaseView.cpp` and the forms that need it include `<string>` though they don't use it: it gives the
  release's STL globals and methods in that unit. `md5.cpp` includes it for the `__unep` global of
  `std::_Lockit`'s destructor after `PADDING`.
- A member function defined outside its class (`Form1`'s `method_32`, `method_391` to `424`) has to be
  `inline` to share the class body's pooled `??_C@` literals. A non-inline one gets its own per-function
  `unnamed-global` copies.

**Libraries.** They go on the link line, not in `#pragma comment(lib)`: the project's own (winmm,
setupapi, advapi32, libusb0), then the default libraries the IDE adds. That gives the release's import
order, with all of them before the CRT's functions. An import's hint is its index among the DLL's sorted
export names, so `libusb0.def` lists all 43 exports of the `libusb0.dll` that ships with JungleFlasher.

**.bss.** A unit's `.bss` holds its zero-filled globals, its `$T` temporaries, and also dead storage for
every local of its managed functions. That storage has no symbol and no Field row, and nothing refers to
it. The order isn't the names' hash order. The experiments (`work/exp/e1.cpp` to `e7.cpp`) showed:
- swapping two functions' local names changes nothing, so the order isn't by name;
- reversing the functions moves the storage with them;
- adding an empty function before them, or more functions after them, reorders everything, and the `$T`
  numbers move with it.

So the order comes from the compiler's internal counters. Neither `$T<n>` nor `$S<n>` names hashed like
the globals fit, so the key is still unknown, and every unit's layout differs from the release's.
Matching it would need each unit's exact original declarations, headers included (phase C, open 1).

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

- Start each session by building and running `match_il.py` and `match_program.py`; the progress table
  at the top of the match report and the comparator's summary are the state. `docs/DECOMPILATION.md` (this file) and ANALYSIS §8 are the knowledge; add new playbook
  rules here when a function teaches one.
- Commit only at the end of a major phase or when the user says to (CLAUDE.md), with the progress line
  in the message. Keep the repository private: `src/` is a reconstruction of JungleFlasher's source.
- Never run the original or the rebuilt exe on the main PC (README).

## Rough size

| Phase | Sessions | What dominates |
| --- | --- | --- |
| A | 1 (done) | `gen_class.py --all`, the other forms' designer code, the byte blocks |
| B | done (2026-12-08) | about 700 functions written by hand (352 KB of IL); the drive code first |
| C | 2–4 | definition order, data layout, resources |
| D | see PLAN | C++/CLI conversion, recording/fake-drive harness |
| E | 1–2 | the VS .NET 2003 solution, proving it builds the baseline, the designer check |
