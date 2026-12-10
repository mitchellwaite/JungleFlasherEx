# Full decompilation: plan and playbook

How to get from the pilot, via `src/`, to MC++ source for all of JungleFlasher 0.1.96 whose compiled IL is the
reference's, function by function and then as a whole program. Written for picking the work up session
after session: start here, run the build and the matcher to see where things stand, take the next batch.

## Where it stands (2026-12-08, phase C done with two known differences; phase E done, tagged 2026-12-09)

`src/` is the whole program with every method written, and it builds in the XP VM. `tools/match_il.py`
finds **all 870 of the reference's method bodies identical to the reference** apart from token numbers:
all 1,392,191 bytes of IL, no stubs, no issues outside the bodies (the one "other difference" left,
`smethod_159` against `new[]`, is the obfuscator's name for the CRT's `operator new[]`).

Phase C's comparator, `tools/match_program.py`, finds the build **the release's as a whole program**
apart from what the obfuscator, the signing key, the build paths and times and the build machine did:
every metadata table row by row, all 870 IL bodies byte for byte *with* their token numbers, the
initialized data, the method and data addresses, vtfixups, imports, base relocations, resources and the
assembly. Two known differences remain open (phase C below): the order of the zero-filled storage in
`.bss` (28 globals' addresses since phase E, which 1,064 of the CRT's `.bss` addresses follow; `.bss` is 0x20
bytes smaller than the release's since the readable names of parameters and locals), and two C++ objects the release links that add nothing else (one fits the template's
`stdafx.cpp`).

Since phase E, `src/` is a self-contained VS .NET 2003 solution, laid out as the author's was, and
`src/JungleFlasher.sln` is the build (phase E below): it reads nothing outside `src/`, and its output is
the program above. Every form opens and saves in its designer, and the forms in `src/` are as the
designer writes them, with the same program.

Since 2026-12-09 the class members, designer components, types, parameters, locals and native struct
members have readable names ("Readable names", after phase E). The table below is the matched program before them; with them, 858 bodies are identical
and the forms' 12 `InitializeComponent` differ only in their components' names (their `Name` and
resource-name strings), and the whole program is the release's apart from the two known differences and
those names in the forms' resources.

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

Since 2026-12-09, `src/` is modified (phase E, step 5): the web browser controls and the donation buttons
are gone, so it no longer matches the release. The tag `0.1.96b-reference` (commit `c2f6d24`) is the last
source that does, and `reports/` describe it.

Next, the user's call: more modifications (phase E, step 5), phase D, or closing the `.bss` known
difference, now that its mechanism is known (2026-12-09: phase C, open 1, and the playbook, ".bss"; the
compiler's name hash is `tools/c1hash.py`).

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
   `src/JungleFlasher/structs.h` (`GStruct3`, `GStruct4`...): replace one with its real layout when a function that
   uses it is written (`GStruct86` already has its first fields).
4. The byte blocks: `FreeKey::comboBox1_SelectedIndexChanged` initializes exactly `FreeKey_Load`'s 132
   arrays, so one generated include serves both; `<Module>::smethod_85` is a PCI scan around a 3,678-byte
   table of IDE controllers. Both matched, which with the designer code brings the total to 74.7%.
5. `src\build.cmd` built it all in the VM (retired in phase E for the solution), and `tools\pairs.txt`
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
   through their lines in `tools\pairs.txt` (the 18 functions they call then pair through calls).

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
`tools\gen_globals.py` writes `src\JungleFlasher\form1_data.inc`, which `Form1.cpp` includes (the command is
in WORKBENCH.md). Add the new global's `structN_k=name` to `tools\form1_data.txt` (the list that command reads)
and an `extern` to `Form1.h`.

Per function:

1. Read it: `work\venv\Scripts\python.exe tools\show_il.py --short <name>`, next to ILSpy's C# in
   `work\cs\ns0\` (good for structure, wrong about native code: `Unsafe.AsPointer(ref global::...)` is a
   native global, often a string literal whose text `show_il.py` doesn't show but `work\il\jf.il`'s `.data`
   does).
2. Write the MC++ in its TU, replacing the stub in place (a class method keeps its place in the header,
   which is its declaration order), following the playbook below. A global function gets a readable name
   and a line in `tools\pairs.txt`; a class method may keep its reference name (it then pairs by name) or
   get a new one and a pair line.
3. Build in the VM: `.\vm\vm.ps1 'devenv src\JungleFlasher.sln /build Debug' -TimeoutSec 1500` (it
   recompiles the units that changed; a full build takes about five minutes, so run it in the background
   and decode the next methods meanwhile). `match_il.py` works on any build; for `match_program.py`,
   use `/rebuild`, the proven case (phase E, step 3).
4. Run `match_il.py` (WORKBENCH.md, "The XP VM"). For a difference, its diff shows both sides; the playbook
   explains most of them.

A useful tool to write early in phase B: a draft generator that extends `designer_to_mcpp.py`'s expression
translator to ordinary method bodies (string concatenation to `String::Concat`, `this.` to `this->`,
native globals to their literal text, pointer arithmetic). Its output is only a draft for a person to fix;
the matcher decides.

### Phase C: the whole program (done 2026-12-08, with two known differences)

The build is the release as a whole program, by `tools/match_program.py` (WORKBENCH.md: the command, and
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
    from `src\JungleFlasher\libusb0.def`.

What it took (each in the playbook below):
- **Translation units and link order.** 25 units, in the release's link order (the project's file order): the runs of
  methods and data by unit show the boundaries. The hook procedures are five units, `devinst.cpp` holds
  the device walk, the USB hub walk and the portio IOCTL wrappers, and `AssemblyInfo.cpp` comes first.
- **Names in hash order.** The definition order of a unit's globals, and of the types its locals and
  referenced externals introduce, comes from a hash of names. Names carry `_<tag>` suffixes where needed.
- **Includes and definitions.** `Form1.h` includes the forms in the release's order, and `WndProc` is
  declared before the fields. Out-of-class members are `inline`. Each unit includes what gives the
  release's STL and exception metadata, and the libusb handle is a `void*`.
- **Fault clauses.** Their class token is the unit's own TypeRef index. That showed `WIN32_LEAN_AND_MEAN`
  in `Common_Barcode`, `Form1` and `md5wrapper` (`md5wrapper`'s became the References' `/FU` in phase E).
- **Libraries.** They go on the link line, in a VS .NET 2003 project's order, which gives the import
  order. `libusb0.def` lists all 43 exports, which gives the hints.

Known differences, open (phase C was committed with them, the user's call; whether to research the
first is still the user's to decide). `match_program.py` reports them as known:
1. **The `.bss` layout.** The compiler gives every local of a managed function dead storage in its
   unit's `.bss`. Its order follows the compiler's internal counters, not the names (playbook, ".bss").
   In phase C's build every unit's order differed from the release's, so 27 zero-filled globals were at
   other addresses, and so were 644 addresses of the CRT's own `.bss` in its code and data. Nothing reads the dead storage and
   the globals start zeroed wherever they are, so this changes no behavior. Matching it would need each
   unit's exact original declarations.
   - Since phase E, each unit is compiled as the IDE does: from the project folder as `.\<unit>.cpp`,
     with the solution's References as forced `#using`s (`/FU`). Both change the layout, and together they
     brought it much closer: 26 zero-filled globals elsewhere, no address of the CRT's `.bss`, `.bss`
     the release's size. (The spelling alone gave 27 globals, 1064 CRT addresses and a `.bss` 0x20 bytes
     larger.) Names move it too: renaming the forms' container field from de4dot's `icontainer_0` to
     `components` put it at 28 globals and 644 CRT addresses. Writing the event hookups the designer's
     way, `(this, handler)` instead of `(this, &Form::handler)`, which gives the same IL, made `.bss`
     0x40 bytes smaller than the release's: 28 globals, 1064 CRT addresses. Both were needed for the
     designer (phase E, step 4). The self-contained layout (the sources in `src\JungleFlasher\`, the data
     includes beside them) moved it once more, back to the release's size: 28 globals, 644 CRT
     addresses. The readable names of parameters, locals and struct members made it 0x20 bytes
     smaller again: 28 globals, 1064 CRT addresses. `match_program.py` reports up to 28 globals and a `.bss` up to 0x40
     bytes off as the known difference, and more as an issue. The CRT's addresses only follow where
     `.bss` ends, so their count isn't checked.
   - **The mechanism (2026-12-09, the playbook, ".bss").** A unit's zero-filled globals and its locals'
     dead storage are laid out in one walk of 1,024 buckets: the globals by their names' hash (now
     computed, `tools/c1hash.py`), the dead storage at buckets that follow the compiler's symbol sequence
     and memory, which every declaration before the function (headers included) and the length of the
     build path move. So every unit's layout differs: our build path is 47 characters, the author's 110.
     The release names it: `Form1.h`'s `assert` carries `c:\documents and settings\administrator\my
     documents\visual studio projects\podges\jungleflasher\jungleflasher\Form1.h`, and the PDB path is the
     solution folder's `Debug`. Built from a folder of those lengths, the layout still isn't the release's:
     the five hook units' release offsets fit no single size of ata's `.bss` whatever their globals' names.
     With the template's `stdafx.h` (`WIN32_LEAN_AND_MEAN` and four CRT headers) first they fit one,
     0x1d8, but that is near chance (each unit reaches about 10 of the 15 offsets), and ata then can't put
     `usbState` at the release's 0x4 under any name. Our headers (`structs.h`,
     `usb.h` and the like are ours) declare other things than the author's did. The template's `stdafx.h`
     first in every unit is refuted: `devinst.cpp` and `setupdi.cpp` then lack `<winioctl.h>` and the
     GUIDs, and in the other 23 the CRT headers' types (`_Ctypevec`) move the TypeDef, TypeRef and
     ClassLayout tables (all 870 bodies still match function by function).
   - **Where the size differs.** The CRT's `.bss` starts 0x14 bytes later in the release than in ours (its
     addresses there are ours + 0x14, then + 0x10 from `tidtable.obj` on, the first 8-aligned one), and the
     release's `.bss` ends 0x10 bytes later again. So the program's own units take 0x14 bytes more: the
     padding between items in another order is enough for that, and it needs no other object.
   - **Closing it** would be a fit, not a recovery: build from a folder of the author's path lengths (or his
     path), then per unit shift the symbol sequence (a `typedef` before the code shifts it by one and adds
     nothing to the metadata) and give the 28 globals names in the right buckets (`c1hash.py --tag`), keeping
     the Field order. The experiments and their tools are in `work/bss2` (`unit.cmd` compiles one unit the
     IDE's way, `variants.cmd` every variant folder).
2. **Two more C++ objects.** The rich header counts 43 objects compiled by `cl` 13.10.3077 in the release
   and 41 in ours: two units that add nothing else to the image.
   - One fits the VS .NET 2003 Windows Forms template's `stdafx.cpp`. The template (`Vc7\VCWizards\mc++winapp`)
     makes `assemblyinfo.cpp`, the form and `stdafx.cpp`. Compiled from the template as one more unit and
     linked with the build's objects (an experiment in `work/sx`), it brings the count to 42 and changes
     nothing else in the image.
   - The other is unidentified: some unit the author added that compiles to nothing.
   - `src/` doesn't have `stdafx.cpp`. The IDE's build of phase E's project counts 41 objects too, so the
     IDE adds none by itself; the project doesn't compile the template's `stdafx.cpp`.
   - The wizards fit it (2026-12-09): the Windows Forms project wizard (`mc++winapp`) creates `stdafx.cpp`
     and `stdafx.h` but sets no precompiled header for a managed project (`AddDefaultManagedConfigs` in
     `common.js`), so `stdafx.cpp` is an ordinary unit that adds nothing; and the "Windows Form (.NET)"
     item (`addmc++winform`) writes `#include "stdafx.h"` first in every new form's `.cpp` when the project
     has one. The CRT objects can't be the other two: both builds link the same libraries for the same
     symbols, and a library member pulled in adds its code (a Debug link keeps every COMDAT). So the
     second is an empty unit too, unidentified; nothing in the image names it.

DDKs: VS .NET 2003's Platform SDK lacks `cfg.h` and `ntddscsi.h`; `src/` declares what it needs by hand
(`cfgmgr.h`, `scsi.h`), and nothing in the image shows a difference from that.

### Phase D: C++/CLI and the proof of behavior

PLAN phases 3A (conversion) and 4 (differential tests against the IL-identical rebuild).

**The conversion** (branch `vs2010`, 2026-12-10; docs/STATUS.md has the counts and the proof). VS 2010
compiled both the MC++ (`/clr:oldSyntax`) and the C++/CLI (`/clr`), so comparing the two builds
(`tools/compare_builds.py`, `reports/cppcli_port.txt`) shows what the language change did and nothing
else. `tools/port_cppcli.py` is the conversion. What C++/CLI does differently from MC++, and how `src/`
is written so that the program does what it did (write new code the same way, and check a change with
`compare_builds.py` against a build of the commit before):

- **`==` and `!=` on handles call the type's operator.** On two `String^` that is `String::op_Equality`,
  which compares the text; MC++ compared the pointers. Where the release compares references, `src/`
  says so: `(Object^)a == (Object^)b` (the same IL as MC++'s, `ceq`/`beq`, and no C4130). To compare
  text, `String::Equals` or `==` on `String^`. The same goes for `Type^` (`Type::op_Equality` since .NET
  4.0) and `Delegate^`.
- **A null handle is `nullptr`.** A `0` or `NULL` is an error for a typed handle (C2440, C2446) and an
  `Int32` boxed into an `Object^` (C4965, which the project makes an error), so `GetValue(...) == 0` would
  compare with a boxed zero.
- **Overrides say so:** `virtual void WndProc(Message% m) override`. A method with a base's signature and
  no `override` is a new method (C4485, "'new' is assumed"), which the framework never calls. A pointer to
  a value type, MC++'s `Message*`, is a tracking reference, `Message%`.
- **`~T` is `Dispose`, `!T` the finalizer.** C++/CLI reserves `Dispose`: a form's cleanup is its destructor
  (`~Form1() { if (components) delete components; }`), and the compiler writes `Dispose(bool)` from it, and
  a `try`/`fault` around the constructor that disposes the form if the constructor throws. MC++'s `~T` was
  the finalizer: `SingleInstanceMutex`'s is `!SingleInstanceMutex` now.
- **Managed enums don't convert to `int`** (`answer = (int)MessageBox::Show(...)`), and in a form the
  names `DialogResult` and `MouseButtons` are the form's properties: the enums are written
  `System::Windows::Forms::DialogResult::OK`. The default indexed property is `x->default[i]` (MC++:
  `x->Item[i]`).
- **String literals.** `"..."` where a `String^` is wanted is an `ldstr`. MC++ made some narrow literals a
  `String` at run time from their bytes (`newobj String(int8*)`, with the run-time ANSI code page): all
  234 are ASCII, so the text is the same. `String::Concat` of 5 or more strings takes a `string[]` (MC++
  called the vararg `Concat(object, object, object, object, ...)`, which .NET Core and later don't have);
  C++/CLI builds the array before it evaluates what precedes the `Concat` in the expression, harmless for
  the field loads `src/` has there but not for a call. A one-argument `Concat` is `Concat(object)`, the
  release's call (MC++ in VS 2010 picked .NET 4.0's `Concat<char>(IEnumerable<char>)`).
- **Casts.** `safe_cast<T^>` is `castclass`, as `__try_cast` was, but not on an upcast, which can't fail.

### Phase E: a project to modify (the user's request; steps 2 to 4 done 2026-12-08, the tag 2026-12-09)

Goal: a known good starting point for changing JungleFlasher. That is source that matches the release,
in a Visual Studio solution that builds it, with the forms open in the designer. Phase E needs only phase
C (the whole program matches), so it can come before phase D.

1. **Freeze the baseline** (done 2026-12-09; deferred on 2026-12-08). The tag `0.1.96b-reference`
   (annotated, local) is commit `c2f6d24`, the last source that matches the release; the one commit
   after it changes only `.gitignore`. That tag and its match reports are the known good state that
   every later change is measured against; the solution's clean build (Rebuild) proves it.
2. **The VS .NET 2003 solution** (done): `src/JungleFlasher.sln` and `src/JungleFlasher/JungleFlasher.vcproj`,
   one configuration, `Debug|Win32`. It works only in the XP VM, since newer Visual Studio versions don't
   take the old MC++ syntax. It is the build: `src\build.cmd`, the command-line build of phases A to C,
   was retired (2026-12-08) once both gave the same program from the self-contained `src/` (step 3),
   so that there is one build to keep in step with the project. Its settings, and why:
   - **Layout: self-contained, as the author's was** (2026-12-08, the user's goal). The release names the
     author's folders: its PDB path is `...\Visual Studio Projects\Podges\JungleFlasher\Debug\JungleFlasher.pdb`
     (the solution folder, with the template's output `$(SolutionDir)Debug`), and `Form1.h`'s `__FILE__` is
     `...\podges\jungleflasher\jungleflasher\Form1.h` (the project folder under it). So `src\` is the
     solution folder: `JungleFlasher.sln` and the key `jf.snk`. (The workbench's files, `pairs.txt`,
     `form1_data.txt`, `freekey_locals.txt` and `gen_resx.cmd`, are in `tools\`: nothing in the build
     reads them.) `src\JungleFlasher\` is the project folder:
     the sources and `.resx`, the data the sources include (`form1_data.inc`, `freekey_arrays.inc`,
     `setupdi_arrays.inc`), the Win32 resources `JungleFlasher.res`, the two SHDocVw interop assemblies
     and `libusb0.def`. The build reads nothing else. It links in the project folder, where the
     release's `AssemblyKeyFile("..\\jf.snk")` (a path relative to the linker's directory) is `src\jf.snk`,
     the release's public key. (Until then the inputs were in `work\` and the solution copied the key to
     the workbench root.) Since 2026-12-09 the key and the interop assemblies are gone and the build
     isn't signed (step 5).
   - **Units:** the 25 `.cpp` files in the release's link order (phase C). The IDE keeps the project's order. It
     links the objects in the `.vcproj`'s order, unsorted (only Solution Explorer shows them sorted), and
     compiles them in one `cl` batch in reverse order, which changes nothing. Check the link order in the
     `.map` after adding a file in the IDE.
   - **Compiler:** the flags recovered from the release (PLAN phase 3): `/Od /MTd /Zi /EHsc /W3`; `WIN32;_DEBUG;_WINDOWS`, plus
     `_MBCS` from the character set. `cl` runs in the project folder, where `Form1.h`'s `#using` finds the
     interop assemblies. No `/RTC`, `/Gm`, `/GS` or precompiled headers. The IDE adds `/FD`, `/TP` and
     `/AI` for its output directory, none of which changes the output.
   - **References:** mscorlib, System, System.Data, System.Drawing, System.Windows.Forms and System.XML,
     and the two interop assemblies in the project folder, in the order of the sources' `#using` lines. The designer
     needs them: without them it can't load `System.Windows.Forms.Form` (the user's first try, step 4).
     The IDE passes every reference to `cl` as a forced `#using` (`/FU`), and VS .NET 2003 can't keep one
     out of the build (`build.cmd` passed the same `/FU`s while it was kept). They change one unit: `md5wrapper.cpp` has
     no `#using` of its own, and they give it a TypeRef to `System.Object`. With `<windows.h>` still in it
     for its `_GUID` (phase C's fit), its five fault clauses got class token 0x01000075 instead of the
     release's 0x01000074. Without `<windows.h>` it has the release's count again (playbook, "Fault
     clauses"). The forced usings also bring `.bss` much closer to the release's (phase C, open 1): the
     release was evidently built with the template's References.
   - **The container field is `components`** in the five forms that have one, as the designer needs:
     with de4dot's `icontainer_0` it reported "The variable 'icontainer_0' is either undeclared or was
     never assigned" (step 4). The template's `Dispose` and `InitializeComponent` use `components`, so the
     author's code did too. The IL is the same (the field is a token), and only the `.bss` layout moved.
   - **Resources:** each form's `.resx` is nested under its header and compiled by the IDE to
     `JungleFlasher.<form>.resources`, the release's name. The `.resx` files (images, icons, the web
     browsers' saved state, the designer's settings) are in the project, as `tools\gen_resx.cmd` writes them
     from `work\res` with .NET 1.1's `resgen`: they compile to the release's resources byte for byte. They
     were git-ignored until the user chose to commit them, for a self-contained `src/` (2026-12-08).
     The two interop assemblies are Embed Managed Resource Files.
     The IDE embeds those first, then the forms in project order: the release's manifest order.
     `JungleFlasher.res` (icon, version information, manifest: the release's, from `gen_resources.py`)
     is a project file, which the IDE links before the objects, with no effect.
   - **`$this.Language`.** The release's is 1447 bytes in every form: the invariant culture, serialized
     with its compare, text and number info caches filled in. `resgen` writes it into the `.resx` by its
     display name, "Invariant Language (Invariant Country)", which converts back to a new culture object
     with empty caches: 376 bytes. The designer writes `(Default)`, which converts to .NET's shared
     invariant culture, whose caches the compiling process has used: the release's 1447 bytes, from
     `devenv` and `resgen` alike (step 4). So the author's `.resx` were the designer's.
     `tools/resx_language.py` (run by `gen_resx.cmd`) writes the release's bytes into the `.resx` as
     `binary.base64`, and they compile back to the same bytes; a designer save turns them into
     `(Default)`, with the same result.
   - **Linker:** Additional Dependencies `winmm setupapi advapi32 libusb0`, then the IDE's default
     libraries: the release's import order (playbook, "Libraries"). Also `/INCREMENTAL` (the template's),
     `/DEBUG`, `/ASSEMBLYDEBUG`, `/SUBSYSTEM:WINDOWS`, `/FIXED:NO`, the map and the PDB. The IDE puts the
     `.res` before the objects, with no effect.
   - **Pre-build event:** it makes `libusb0.lib` from `libusb0.def`.
   - **Output:** the template's directories: `src\Debug\JungleFlasher.exe` (`$(SolutionDir)Debug`), with
     its `.map` and `.pdb`, and the intermediate files in `src\JungleFlasher\Debug` (both git-ignored).
     Until the layout above it was `work\vs\Debug`.
3. **The proof** (done): `devenv src\JungleFlasher.sln /rebuild Debug` (or `/build` into an empty output
   directory). `match_il.py` finds 870 of 870 bodies, 100% of the IL, and `match_program.py` finds the
   program identical to the release apart from the obfuscator, the signing key, build paths and times and
   the build machine, with the two known differences (`reports/program_match.txt`).
   - **The self-contained `src/`** (2026-12-08, step 2's layout) was proven with `work`'s former inputs
     (`work\src_gen`, `work\il`, `work\res`, `work\jf.snk`) moved out of reach: the solution and
     `build.cmd`, run one last time, both built from `src/` alone, and both got that report, the two
     differing only in the exe's path and build time. The new folders moved the `.bss` layout again,
     within the known difference (phase C, open 1). Then `build.cmd` was retired.
   - Before that, the solution was proven against `build.cmd`, the build of phases A to C: the two
     reports differed in three lines only: the exe's path, the build path (the PDB path in the CodeView
     record) and the build time (`AssemblyVersion("1.0.*")`).
   The two maps put every symbol at the same address, except the end of `.rdata` after the CodeView
   record, which the longer path moves. Besides step 2's choices (the References and `md5wrapper.cpp`,
   `$this.Language`), it took and found:
   - **`build.cmd` compiles as the IDE does.** The first IDE build (then without References) differed
     from `build.cmd`'s only in `.bss`: `Form1.obj`'s was 0x14 bytes larger. Compiling `Form1.cpp` alone
     each way showed why. Only how the source's path is spelled on `cl`'s command line matters: from
     `src\` as `.\Form1.cpp` (the IDE) against from the root as `src\Form1.cpp` (phase C's `build.cmd`).
     `/FD`, `/TP`, the PDB's name, the extra `/AI` and the compile order change nothing. So `build.cmd`
     compiled in `src\` as `.\<unit>.cpp` from then on, with the References' `/FU`s. The `.bss` known
     difference shrank with them (phase C, open 1).
   - **`match_program.py` and a longer build path.** The end of `.rdata` moves by one amount up to a
     padded cut and by another after it. With `build.cmd`'s path the release pads more; with the IDE's
     longer `work\vs\Debug` ours does. The comparator now takes both.
   - **The rich header** counts 41 C++ objects in the IDE's build too (phase C, open 2).

   The proof is for a clean build (an empty output directory, or Rebuild Solution). An incremental build
   relinks with `/INCREMENTAL`, which isn't proven to give the same layout. `match_il.py` compares bodies,
   not layout, so it works on any build.
4. **Check the designer** (done 2026-12-08; the user ran the VS GUI in the VM). Open every form in the
   designer and make it save its code. A form saved without changes isn't written, so change a property
   (`Text`) and change it back. Then compare the headers, the `.resx` and the project with copies taken
   before (`work\vs\before`, `work\resx\before`), and rebuild with `build.cmd` and the solution for
   `match_il.py` and `match_program.py`.

   **Result: every form opens and saves, and the designer's code builds the same program.** `src/`'s
   forms are now as the designer writes them. Both builds get the same reports as before the saves
   (`.bss` unchanged too), and a second save changes nothing (tried on `Common_Barcode`). It took three
   tries and these fixes:
   - First try (2026-12-08, project without References): `Form1` didn't open: "The base class
     'System.Windows.Forms.Form' could not be loaded. Ensure the assembly has been referenced or built if
     it is part of the project." The designer resolves types only through the References, not the
     source's `#using`s. Hence the References (step 2).
   - Second try (with References): the forms open. `Form1` reported "The variable 'icontainer_0' is
     either undeclared or was never assigned" (fixed: the field is `components`, step 2). It also
     reported "Invalid identifier: 'Form1.button3_Click'" and so on, at line 0, for the event hookups.
     `designer_to_mcpp.py` had written them as `new System::EventHandler(this, &Form1::button3_Click)`,
     which the designer reads as a qualified name. The designer writes `(this, button3_Click)`, and
     that's what the 235 hookups in the ten forms' `InitializeComponent` are now (playbook, "Designer
     code"). Saving a form while the designer reports such errors would drop or rewrite what it couldn't
     read.
   - Third try: no errors, and all 12 forms saved. In the headers the designer kept every statement of
     `InitializeComponent` in its order and changed only how some are written, all to the same IL: a
     `// name` comment block before each component's properties, `12` for `12.0F` and
     `(System::Byte)0` for `0` in fonts, `__typeof(System::Int32)` for `__typeof(int)`,
     `(__try_cast<T *  >(...))` for `__try_cast<T*>(...)`, and a blank line before the closing brace.
     Nothing outside `InitializeComponent` changed. Two rewrites did change the program, and were put
     back by hand:
     - `Form1` loads its browsers' state with `GetObject(S"axWebBrowser1.OcxState")`, a name the designer
       makes from the field's. With de4dot's `axWebBrowser_0` it wrote `"axWebBrowser_0.OcxState"`,
       another string and another resource name. The fields are now the author's `axWebBrowser1` and
       `axWebBrowser2` (the release's resource names show which is which), so a save keeps the names.
       The IL is the same; the event handlers keep de4dot's names. (Since renamed with the rest,
       `bannerWebBrowser` and `ircWebBrowser`, their resources with them: "Readable names" below.)
     - `Welcome`'s `groupBox1` came back at `Point(3, 2)` instead of the release's `Point(3, -2)`
       (moved by the designer or by hand; not known).
   - **The `.resx` the designer writes** differ from the release's resources in two ways that matter,
     measured by compiling them (`resgen`, and the IDE's build for `Common_Barcode`):
     - It renames the design-time entries (`Modifiers`, `Location`, `Locked`) of components whose fields
       have de4dot's names to those names: `toolTip1` to `toolTip_0` in `Common_Barcode`, `FixSerial`
       and `FreeKey`, and 20 components in `DataBaseView` and 61 in `Form1`. The release's resources
       have as many author's names without a field, but only single ones pair with a field for sure
       (Form1's 53 menu items don't). Since the readable names, the entries and fields have the same
       names, so this no longer happens.
     - It re-encodes `FixSerial`'s `pictureBox2.Image`, a bitmap, with `0xAA` in the 84 bytes of row
       padding where the release has zeros. The pixels are the same.

     The rest compiles to the release's bytes: it reorders the entries (the resource writer sorts them
     by name hash), drops the byte order mark and writes `$this.Language` as `(Default)` (step 2). So
     after a designer session, `git diff` shows what it did to the `.resx`; restore the ones it saved
     with `git checkout`, unless the session changed a resource on purpose. Here they were written again
     with `tools\gen_resx.cmd`, and the IDE build matched again.
   - **Two side effects in the VM.** The designer copies the two interop assemblies to the project's
     `temp` folder (git-ignored). And after VS closes, VMware's shared folder can keep the files VS had open locked
     against writes from the host (`vmware-vmx.exe` holds them): edit them from the guest
     (`.\vm\vm.ps1`) or restart the guest.
5. **Modify** (the user's; on `master`, with no feature branch unless the user asks: CLAUDE.md, the
   user's rule of 2026-12-09): against the baseline build, `match_il.py` lists exactly which
   methods a change touched, which makes each modification easy to review. Test the modified program
   only in a VM or on a spare PC (WORKBENCH.md).

   To compare two builds of `src/`, keep the baseline's exe and give `match_il.py` an identity pairs
   file: every candidate name of `tools\pairs.txt` paired with itself (`X = X`), plus a line
   `<new name> = <old name>` for each method the change renamed.

   **The first modification: no web browser controls** (2026-12-09, the user's request, from the
   security audit). The release hosts two Internet Explorer controls in its elevated process: the
   sponsor banner on the right (`LoadSponsorBanner`, unless `HKCU\JungleFlasher\Sponsor` is `"1"`) and
   the IRC tab's chat page (`LoadChatPage`, always), both from `http://jungleflasher.net` on every
   launch. Their `NewWindow3` handlers passed the page's URL, unchecked, to `Process::Start`. Removed:
   both controls and their handlers, the IRC tab and its Connect, Disconnect and donate controls, the
   static sponsor picture the banner fell back to (and its `modtraders.co.uk` link), the `Sponsor`
   switch, and the SHDocVw interop assemblies (the `#using`s, the project's References and Embed
   Managed Resource Files, `ResolveEmbeddedAssembly` and its hookup, the two DLLs) with the removed
   components' `Form1.resx` entries. The window is the author's own no-banner size, client
   682 x 576 (688 x 608 outside); a 600-line screen still gets the banner path's shorter window and
   log, now 688 x 565. Against the matched build (the tag `0.1.96b-reference`): 856 bodies identical, 3 changed
   (`.ctor`, `InitializeComponent`, `Form1_Load`; with offsets and local numbers ignored, only the
   removals and the new sizes), 11 methods and 7 fields removed. The exe embeds no interop assembly
   and references no SHDocVw. The other fixed links (the manual, the two `.rar`s, `FixSerial`'s
   pictures, `Welcome`'s `irc://` link) are unchanged.

   **The second: no donation buttons** (2026-12-09, the user's request). Removed: the Firmtools tab's
   Donate link (`donateLinkLabel`) and donate picture (`donatePictureBox`), both hidden in the release,
   with their handlers (the picture's click and hand-cursor handlers, which the IRC and sponsor
   pictures had shared) and `Form1.resx` entries; the `Donate` form (`Donate.h`, `.cpp`, `.resx`), the
   nag Ctrl+F7 showed after every tenth session reset when a backup folder is set, its Yes opening the
   donation page; and the `Mods` counter (`modCount`, the registry value), which only drove that nag.
   Ctrl+F7 still saves the log and starts a new session. `AddSourceKeyToDatabase` created a `Donate` it
   never showed; that went too. Against the first modification's build: 848 bodies identical, 4
   changed (`InitializeComponent`, `Form1_Load`, `Form1_KeyDown`, `AddSourceKeyToDatabase`), each only
   losing instructions.

   **The third: no key kill switch** (2026-12-09, the user's request; the audit's section 4.8, finding
   10). `AddSourceKeyToDatabase` compared the source firmware's drive key with one hard-coded key (the
   only place it appears) and, on a match, opened the donation page and called `Application::Exit`
   before saving anything. The check is gone, so the method only saves the key unless the key database
   is off or the key is empty. The two hard-coded keys rejected as "from a bad LO83info file" are a
   sanity check, not this, and stay. Against the second modification's build: 851 bodies identical, and
   `AddSourceKeyToDatabase` changed, only losing the check's 35 instructions.

   **The fourth: no links from the Fix Serial pictures** (2026-12-09, the user's request). Clicking
   `FixSerial`'s two example pictures (the laser's and the board's) opened `IMAGE_094.jpg` and
   `IMAGE_095.jpg` from `http://www.jungleflasher.net/files/` in the default browser. The pictures
   stay; their click handlers, the hand cursor on hover (`_MouseEnter`, `_MouseLeave`) and the "Click
   to see an Example" tooltips are gone. Against the third modification's build: 845 bodies identical,
   `FixSerial::InitializeComponent` changed (only losing 48 instructions), 6 methods removed.

   All four against the matched build: 840 bodies identical, 6 changed (`Form1`'s `.ctor`,
   `InitializeComponent`, `Form1_Load`, `Form1_KeyDown`, `AddSourceKeyToDatabase`, and `FixSerial`'s
   `InitializeComponent`), 24 methods, 10 fields and the `Donate` class removed.

   **The fifth: the last links go to a current guide** (2026-12-09, the user's request). The three
   links left to the site, all in `Form1` and all clicked, opened files from
   `http://www.jungleflasher.net/files/`: `userGuideLinkLabel` ("User Guide", FirmwareTool tab) the
   manual `JungleFlasher.pdf`, `activateIsoLinkLabel` ("activate.iso", BenQ tab) `activate.rar`, and
   `unlock79CdLinkLabel` ("Insert the 79 Unlock Audio CD.", Hitachi tab) `79_Unlock.rar`. All three now
   open ConsoleMods' guide to drive flashing, `https://consolemods.org/wiki/Xbox_360:Drive_Flashing`,
   which the user chose as the modern guide. The labels' text is unchanged. Nothing in `src/` names
   jungleflasher.net any more. Against the fourth modification's build: 843 bodies identical, and the
   three handlers changed, each only in its `ldstr`.

   All five against the matched build: 837 bodies identical, 9 changed (`Form1`'s `.ctor`,
   `InitializeComponent`, `Form1_Load`, `Form1_KeyDown`, `AddSourceKeyToDatabase` and the three link
   handlers, and `FixSerial`'s `InitializeComponent`), 24 methods, 10 fields and the `Donate` class
   removed.

   **The sixth: no strong-name signing** (2026-12-09, the user's request: it can't be signed properly).
   The release was delay-signed: `AssemblyInfo.cpp` had `AssemblyDelaySign(true)`,
   `AssemblyKeyFile("..\\jf.snk")` and `AssemblyKeyName("")`, and `src\jf.snk` held the release's public
   key (160 bytes); the author's private key, which would complete the signature, isn't available. All
   three attributes, the template's comment on signing and `src\jf.snk` are gone, and
   `tools/gen_resources.py` no longer writes `work\jf.snk`. The program is now an ordinary unsigned
   assembly. Against the fifth modification's build: all 846 bodies identical; the exe has no public
   key, no strong-name signature slot (128 bytes before) and no signing attributes. A delay-signed
   assembly whose signature was never filled in doesn't load on .NET 1.1 unless strong-name
   verification is skipped for it (`sn -Vr`), so the unsigned build should start where the delay-signed
   builds would not have.

   **The seventh: JungleFlasherEx 0.1.97** (2026-12-09, the user's request). The visible name is
   JungleFlasherEx and the version 0.1.97:
   - the main window's title, `JungleFlasherEx 0.1.97 Beta`, and every `FindWindow` that looks for it
     by that title (`WinMain`'s single-instance hand-off in `Form1.cpp`, `Form1_Load`'s
     `mainWindowHandle`, `DataBaseView`, and the five CBT hooks `hook_*.cpp` that centre message boxes
     on the main window), which have to change with it;
   - message box captions ("Jungle Flasher" and "JungleFlasher"), the log's banner (it carried the
     author's build number, `(323)`, which went; the banner goes into `jf.log`, and the user is fine
     with the new one there), the Notepad windows' titles for the log and the key
     database, the key database report's heading (shown in Notepad, never saved by the program), the
     help text in `Form1` (`DumpFile`'s copy of it was renamed, then restored outside this change, and
     still says JungleFlasher), and the CK3 Pro's
     LCD (`JungleFlasherEx` / `Ver 0.1.97`, within its 16 characters);
   - `Welcome`'s title, `JungleFlasherEx 0.1.97 b`, about 250 px at 15.75pt bold: its label widened
     from 242 to 282 px, leftwards, clear of the logo;
   - the Win32 version resource in `JungleFlasher.res`, which still said 0.1.94 in the release:
     FileVersion and ProductVersion 0.1.97.0, ProductName and InternalName `JungleFlasherEx` (the
     block was parsed and written back, the unmodified tree first, byte for byte; the icons and the
     manifest are unchanged). `gen_resources.py` writes the release's `.res`, so don't copy its output
     over `src/`'s.
   - the User Guide link's tooltip, which said "Click to download JungleFlasher.pdf": it opens the
     ConsoleMods guide now (the fifth modification).

   Left as they were: the key database's CSV export header (`,,JungleFlasher Key Database,`, in
   `Form1::ExportKeyDatabaseCsv` and `DataBaseView::ExportKeyDatabaseToCsv`: renamed at first, then put
   back, since the files the program writes keep their format, the user's rule in CLAUDE.md), the
   settings' registry keys (`HKCU\JungleFlasher`, `JF_KeyDB`; renaming them
   would lose the user's settings and key database), the IRC channel `#JungleFlasher` on the Welcome
   screen (the channel's name), and internal names (the namespace, `JungleFlasher.exe`, its resources'
   names, `OriginalFilename`). Against the sixth modification's build: 834 bodies identical, 12 changed,
   each only in those strings (and `Welcome`'s label in its position and width), and the 8 native
   strings (the `FindWindow` titles and the log window's title) longer by the name. The exe's version
   information reads JungleFlasherEx, 0.1.97.0.

   None of the seven is run yet.

If phase D is done by then, its C++/CLI port is the other starting point (a modern Visual Studio
project, proven by the differential tests). The same steps apply to it: tag, build, prove, then modify.

### Readable names (2026-12-09, the user's request)

de4dot's names (`method_N`, `string_N`, `bool_N`, `pByte_N`, `menuItem_N`, `GStructN`, `Class0`) and the
designer's defaults (`label12`, `button3`, `textBox6`) said nothing about the code, so the class members,
the designer components and the types got readable names, each from reading the code that defines and
uses it:

- 1,253 names in `tools\renames.tsv` (kind, class, old name, new name, what it is): 455 methods, 106
  fields, 486 designer components (controls, menu items, context menus, tool tips, data columns, the
  container, which is `components` as in the designer's template), 196 event handlers and 10 types.
  Handlers follow their components the designer's way, `<component>_<Event>`: `button17_Click` became
  `mtkIntroButton_Click`, and de4dot's `menuItem_35_Click` became `halfTrayDelayUpMenuItem_Click`. The
  old names are the reference's (or the designer's), which the match reports and the notes in this
  document use.
- `tools\rename_members.py` applies them. It resolves each reference the way C++ does: after `Class::`,
  that class; after `this->`, the class the code is in; after `x->`, the class `x` is declared as; bare,
  the class whose file (or, in `Form1.cpp`, whose body) it is in. It renames in comments too, and in
  `tools\form1_data.txt`'s comments. A renamed component also gets new strings in its form's
  `InitializeComponent` (its `Name`, its resources' names such as `"pictureBox3.Image"`) and new
  entries in the `.resx`, as the designer would write them. It refuses a name that is already in use.
- The names were proposed by agents reading the code, ten parts at once; clashes between parts were
  settled by hand (`work\names`, not committed), and a look at the built metadata found six names the
  lists had missed (the web browsers' handlers, named after de4dot's field names, and the main window's
  handle). None is a Windows API macro name (`windows.h` would
  turn `CreateFile` into `CreateFileA`, a different name in the metadata) or a `Form` or `Control` member.
  After the build, every new name is in the metadata.
- Parameters, locals and the native structs' members followed (the user's request, the same day): 177
  parameters with de4dot's names (`int_0`, `pByte_0`...), 94 locals with ILSpy's (`num`, `text`,
  `result`...) and 9 placeholder struct members (`flag2`, `handle3`, `field92C`...), 280 more lines of
  `tools\renames.tsv`, of kind `param`, `local` or `member`, whose class is the function
  (`Class::Function`, or `::Function` for a global one) or the struct. `tools\rename_scoped.py` applies
  them: a parameter or local in its function's definition, in code and comments but not in strings, a
  parameter also in the function's separate declarations, and a member in its struct and every
  `.member` and `->member`. It refuses a name the function already uses. Agents proposed the names,
  three parts at once (`work\names2`, not committed). Twins share names (`data`, `length` and `offset`
  in the hex and text formatters, `slot` for a firmware slot), and a local that holds a
  `MessageBox::Show` answer is `answer`. 41 locals keep a name that already fits: `result` where it is
  the return value or a call's status, `text` where it is the string the function builds, and the
  Rijndael and MD5 code's own names.
- None of these names is compared. The release has no parameter names (the obfuscator removed the
  Param rows that only named them, and `match_program.py` compares the rest by sequence and flags),
  a native struct is an opaque sized value type in the metadata, and locals have names only in the
  PDB. A local's name decides only when its type gets its TypeDef, if the type is new to the unit (the
  playbook, "Names in hash order"); the locals' slot numbers in the IL don't follow the hash (the
  build's PDB shows them). None of the 94 moved a TypeDef. The names do move the `.bss` known
  difference, below.
- Numbers that are codes rather than quantities are now written in hex (the user's request, the same
  day). That is 719 literals, chosen by rules and then read over (`work\hex`, not committed):
  - the drives' vendor-mode status bytes (0x70, 0x72, 0x73, 0x52), in comparisons and as the
    vendor-register helpers' `ready` argument;
  - CDB opcodes and their first fields, and command codes (`SendXt2Command`, the CK3's, the X360USB
    PRO's `cmd[0]` and its replies);
  - ATA status masks and the device-select bit (`dev = 0x10`), register values and flash chip IDs;
  - firmware bytes compared at fixed offsets, bit masks, and byte tables that already held hex.

  Counts, lengths, sizes, indices, timeouts, ASCII ranges, enumerations (subtypes, menu selectors) and
  the Hitachi revisions (`32` is `"0032"`) stay decimal, as do 0 to 9. Hex is upper case with at least
  two digits, as elsewhere in `src/`. Write new code the same way. It costs nothing: a literal up to
  0x7FFFFFFF is an `int` in either base, and the build matched exactly as before.

What it cost, measured on a clean build (`reports\`):

- **`match_il.py`: 858 of 870 bodies identical**. The 12 others are the forms' `InitializeComponent`,
  which differ only in those strings: each renamed component's `Name` and resource names. They change
  what `Control::Name` returns, which nothing in the program reads. Given `tools\renames.tsv` as its
  last argument, `match_il.py` reports them as RENAMED, with 0 DIFFERENT. A body is RENAMED when every
  string that differs is the reference's with one component's old name replaced by its new one, for
  that class: whole (`'textBox15'` → `'sourcePathTextBox'`) or before a dot
  (`'pictureBox1.Image'` → `'logoPictureBox.Image'`). These are 413 strings in all. A wrong entry
  makes the body DIFFERENT again, tested by swapping two buttons' new names and moving one control to
  another class. Members nothing in the IL reaches (unused methods and
  fields) paired with the reference's by name before; now 64 lines of `tools\pairs.txt` pair them.
- **`match_program.py`: identical to the release apart from the two known differences**, and the 12
  forms' resources, which differ only in the renamed components' names: each component the designer
  code names (its `Name` and resource strings) carries exactly the release's entries under its new name,
  and the rest (menu items and the like, whose design-time entries alone carry their names) the same
  entries up to the name. `.rdata` is 0xA690 bytes larger than the release's (our metadata 0x5370 bytes
  larger, though the obfuscator had made the release's 0x998 bytes larger than ours was; the resources
  0x5368 bytes), which moves `.data`, `.rsrc` and `.reloc` up by 0xB000. `match_program.py` now compares
  sections that moved whole where they are, with the addresses and RVAs that point into them: 1,091 in the
  code, 183 in `.rdata`, 22 in `.data` and `.rsrc`, 134 globals' FieldRVAs, all 159 vtfixup slots and the
  relocations, every one moved by exactly 0xB000. With the parameters' names the metadata is 0x5388
  bytes larger and `.rdata` 0xA6B0, and 673 and 20 of those addresses move with the sections (the
  others are the CRT's `.bss` addresses, the known difference).
  The author's names were shorter: the release's `.data` is at 0x260000, where `.rdata` had 0xEAA bytes
  to spare before the renames.
- **The `.bss` known difference**: 28 globals elsewhere, as before, and since the parameters', locals'
  and struct members' names 1,064 addresses of the CRT's `.bss` and a `.bss` 0x20 bytes smaller than the
  release's (with the class members' names alone: 644, the release's size). An experiment with six
  functions' parameters and three members gave the same, as did a build before the class members' last
  eight names. `match_program.py` accepts up to 28 globals and 0x40 bytes as the known difference.

The `.resx` entries now carry the same names as the fields, so the designer's saves no longer rename
entries (step 4). It still re-encodes `FixSerial`'s bitmap and reorders the entries, so restore the `.resx`
with git after a designer session, as before. Whether the renamed forms still open in the designer is for
the user to check in the VM.

## Playbook: writing MC++ that VS .NET 2003 compiles to the reference's IL

Everything here was found while matching the pilot (details in ANALYSIS §8).

**Build.** `cl` 13.10.3077, `/clr /Od /MTd /Zi /EHsc /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS`; link
`/DEBUG /ASSEMBLYDEBUG /SUBSYSTEM:WINDOWS /FIXED:NO`, the libraries on the link line (see "Libraries"),
the release's resources (`gen_resources.py`), delay-signed with its public key (`src/jf.snk` in the
matched build; removed in phase E step 5), and
`AssemblyVersion("1.0.*")`. Source files in the ANSI code page (Windows-1252):
the compiler converts `S"..."` literals to UTF-16 from it, so UTF-8 source turns "Pógó" into "PÃ³gÃ³".
The include path is the IDE's (`$(VCInstallDir)include`, so `...\Vc7\include`), not as vsvars32.bat
spells it (`...\VC7\INCLUDE`): the debug STL's `__FILE__` string for `xdebug` is a native global, and its
text carries the spelling (a command-line build has to set `INCLUDE` the IDE's way). `/FIXED:NO`:
JungleFlasher keeps its base relocations (file characteristics 0x10E, a `.reloc` section).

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
release's `Common_Barcode` and `Form1` have the lean count, while `ata.cpp` has the full one: the
release's first TypeDefs are those three. A forced `#using` (`/FU`, from the project's References) adds
`System.Object` to a unit without a `#using` of its own: `md5wrapper.cpp` has the release's count with
the References and no `<windows.h>` (phase C had it include `<windows.h>` lean for its `_GUID`). With the lean header, `Form1.h` needs `<winioctl.h>` for `CTL_CODE`. Only the
units whose fault clauses the linker kept show this. Compare a `.obj`'s TypeRefs with
`tools/objmeta.py`.

**Native types.** Byte-packed structs (libusb's, SetupAPI's on x86) show as `unaligned. 1` on every access.
A pointer to an incomplete type is a TypeRef with no resolution scope in signatures (`valuetype
[*]usb_dev_handle*`); the release has `void**` in libusb's, so JungleFlasher's `usb.h` made
`usb_dev_handle` a `void*` (`src/JungleFlasher/usb.h`). A native struct's field names,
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
handles). `src/JungleFlasher/drive.h` declares the global functions the forms call; `structs.h` the shared structs.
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
their order: 25 units, the project's file order. A run of IL bodies followed by the same number of native
thunks is one unit: `devinst.cpp` is the device walk, the USB hub walk and the portio IOCTL wrappers
together (24 and 24). The forms are in alphabetical order, with the native units between them.

**Names in hash order.** The compiler emits a unit's defined globals (their Field rows, and their
addresses in `.data`) in the order of a 1,024-bucket hash table of their names: ascending bucket, the
last declared first within a bucket. At the end of the unit it walks the referenced external globals and
functions the same way, each giving the types of its signature their TypeDefs (an array type before its
element type). A function's locals are in a 16-bucket table (the same hash's bucket & 15, ascending, last
declared first within a bucket), and each local's type gets its TypeDef when the walk first meets it.
- The hash is the front end's identifier hash (`c1xx.dll`, found 2026-12-09), and `tools/c1hash.py`
  computes a name's bucket (`c1hash.py <name>`) and the suffixes that put a name in a range of buckets
  (`c1hash.py --tag <name> <lo> <hi>`). It reproduces all 23,136 buckets measured before it was known,
  with a pool: one anchor name of known bucket per bucket, then the new names as `int` globals that one
  function uses, a new name's Field row landing just before the next anchor's (`work/exp`).
- A name that has to move gets a `_<tag>` suffix that puts it in the right bucket. The tags mean nothing
  else.
- Examples: `tools/form1_data.txt` names `Form1`'s data globals this way. `tools/freekey_locals.txt` renames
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

What the 2026-12-09 experiments showed (`work/bss2`), with the hash known (`tools/c1hash.py`):
- The `.bss` is one walk of a 1,024-bucket table in ascending bucket order, as `.data` is: the globals sit
  in their names' buckets, the dead storage of locals at fixed buckets between them, and the `$T`
  temporaries after the walk, in number order. Sweeping a global's name over 64 buckets moves it
  monotonically through the dead storage; a global's offset is the size of the dead storage in lower
  buckets.
- The dead storage's buckets don't depend on the locals' names (renamed up to 8 characters longer), the
  parameters', the function's, comments, an added environment variable or the `/Fo` and `/Fd` paths. They move
  with each declaration before the function (an `extern`, a `typedef` or a `struct`, which also count up
  `$T`; one after it doesn't) and with the length of the project folder's path, in steps of 2 to 4
  characters; two paths of the same length give the same layout. A few names change `$T` by one and move
  it too. None of the generated names tried (`$S<n>`, `$T<n>` and 30 other prefixes, with the compiler's
  hash) fits the dead storage's buckets.
- So the layout is a fingerprint of everything the compiler read before each function and of the build
  path's length, and the author's path is in the release (phase C, open 1): it can be fitted, but not
  recovered.

A lead from phase E, not followed up: the layout also depends on how the source's path is spelled on
`cl`'s command line. `Form1.cpp` compiled from `src\` as `.\Form1.cpp` gives a `.bss` 0x14 bytes larger
than from the root as `src\Form1.cpp`, with the same flags. The compile order, `/FD`, `/TP`, the PDB name
and an extra `/AI` change nothing (experiments in `work/bx`, `work/tpl/bssexp.cmd`). The IDE spells
sources the first way. Forced usings (`/FU`, from the project's References) move the layout too, and
with both the IDE's spelling and the References' `/FU` only 26 globals were out of place (phase C, open
1). The build is the IDE's since phase E. Names move it as well: renaming a field of five
forms (`icontainer_0` to `components`) put two more globals and 644 CRT addresses out of place, with no
other change. So does the source's form where the IL is the same: delegates written `(this, handler)`
instead of `(this, &Form::handler)` made `.bss` 0x40 bytes smaller, and moving the sources to
`src\JungleFlasher\` (with the data includes beside them) moved it again, back to the release's size.
The readable names of parameters, locals and struct members made it 0x20 bytes smaller again. So
the names that aren't the author's may be what is left: de4dot's names for members
the release had obfuscated (`Form1`'s `string_22`, `menuItem_5` and so on; the `.resx` keeps the
author's names for the forms' components, e.g. `menuItem5.Modifiers`), and our names for units (the
hooks, `setupdi`, `devinst`, `crypto`, `portio`).

**Designer code.** Write it as the VS .NET 2003 designer did: `this->x->Size = System::Drawing::Size(...)`,
`__mcTemp__N` arrays filled element by element for `AddRange`, `__try_cast<T*>` for resources and
`ISupportInitialize`, delegates as `new System::EventHandler(this, handler)`. `designer_to_mcpp.py`
does this from ILSpy's C#. The designer reads only what it writes: it reads `&Form::handler` as
`Form.handler` and reports "Invalid identifier", and it needs the container field to be `components`
(phase E, step 4). Both forms compile to the same IL, but not to the same `.bss` (playbook, ".bss").
Since phase E, `src/`'s forms are as the designer saved them, in its spellings (`// name` comment
blocks, `(System::Byte)0` and so on), which compile to the same IL as `designer_to_mcpp.py`'s. A field
whose name the designer turns into a resource name (an ActiveX control's `OcxState`) must have the
author's name.

**ILSpy hides native literals.** A `String*` built from a native literal (`ldsflda` of a `StructN` global,
then `newobj String(int8*)`) shows in ILSpy's C# as an `Unsafe.AsPointer(...)` expression, or not at all
when a filter drops those lines: check the IL. The text is the global's initial data (`match_il.py`'s
`Matcher.read` reads it). `FreeKey`'s handler sets one label from `"..."` where every other one is `S"..."`.

**Compiler-made members.** A `__gc` class with a destructor gets `Finalize` (the destructor's body) and a
public `__dtor` (`GC::SuppressFinalize`, then `Finalize`), which the reference calls `method_N`: pair it in
`tools\pairs.txt`. A `.cctor` is a `static X()` constructor. `WndProc` overrides carry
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
- Never run the original or the rebuilt exe on the main PC (WORKBENCH.md; the README says how to keep its driver from loading).

## Rough size

| Phase | Sessions | What dominates |
| --- | --- | --- |
| A | 1 (done) | `gen_class.py --all`, the other forms' designer code, the byte blocks |
| B | done (2026-12-08) | about 700 functions written by hand (352 KB of IL); the drive code first |
| C | 2–4 | definition order, data layout, resources |
| D | see PLAN | C++/CLI conversion, recording/fake-drive harness |
| E | 1 (done 2026-12-08, tagged 2026-12-09) | the VS .NET 2003 solution, proving it builds the baseline, the designer check |
