# A C# port of the C++/CLI source: feasibility

Measured on 2026-12-10 against `src/` on the branch `vs2010` after phase 2 (the port to C++/CLI, built
with VS 2010; `work/cppcli_new`). The numbers come from that build's IL (ildasm), from the source with
comments and literals masked, from a `/W4` compile, and from an ILSpy decompile of that build. The
scripts were scratch work and aren't in the repository.

## Verdict

- **Feasible.** Nothing in JungleFlasher needs a C++ feature that C# lacks. `unsafe` C# has pointers,
  pointer arithmetic, `stackalloc` with initializers, fixed-size buffers, explicit struct layout (for the
  packed structs and the union), function pointers and `goto`. The two things C# can't write directly,
  C varargs (`sprintf`) and initialized globals at fixed addresses, have standard replacements.
- **But it is a rewrite of most of the program, not a syntax change.** 437 of the forms' 701 methods,
  and 112 of the program's 114 C functions, use native C/C++: byte buffers with `memcpy`, native
  globals, C strings, `sprintf`, C stdio files, pointers into structs. They hold about 32,500 of the
  38,800 lines of method code. Each needs a translation that thinks about types and memory. That is about
  as many functions as the decompilation itself, done without its check.
- **It gives up the proof this project relies on.** No C# build can be compared with the C++/CLI
  build instruction by instruction: the compilers emit different IL for the same logic. "Matching", as
  this project means it, ends at C++/CLI. A C# port would have to be shown correct by tests, and for the
  drive code that means recording or emulating what is sent to a drive.
- **C# isn't needed for a modern .NET.** C++/CLI targets .NET 5 and later with `/clr:netcore`
  (VS 2019 or later), as a DLL that a small executable loads. That route keeps the source and the
  method-by-method comparison.

**Recommendation:** first move to a modern .NET in C++/CLI. If C# is still wanted after that, port in
stages behind a test harness. Put the small all-managed forms in a C# executable that references the
C++/CLI DLL, and move `Form1` last. Details are in "Routes" below.

## What the source is

| Part | Code lines | Notes |
| --- | ---: | --- |
| Data (`form1_data.inc`, `freekey_arrays.inc`, `setupdi_arrays.inc`) | 6,110 | Byte arrays: `static ReadOnlySpan<byte>` or `byte[]` in C# |
| Designer code (`InitializeComponent`, 11 forms) | 3,941 | Mechanical; C# designer files are the same calls in C# syntax |
| C units (`ata`, `devinst`, `setupdi`, `portio`, `crypto`, `md5`, `md5wrapper`, 5 hooks, headers) | about 4,500 | 114 functions; C with Win32, SetupAPI, libusb, port I/O |
| Forms (`Form1` and 10 others), outside the designer code | about 33,000 | `Form1.h` and `Form1.cpp` are 30,000 of these |
| **Total** | **47,448** | Plus 1,889 comment-only lines |

Methods with IL, by what they use (from the build's IL; "native" means unmanaged pointers, native globals,
C string literals, varargs, the program's C functions, native structs or the STL):

| Class | Methods | Managed only | Win32 calls only | Native | Source lines in native methods |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Form1` | 562 | 151 | 10 | 401 | 27,376 |
| `FreeKey` | 27 | 16 | 0 | 11 | 693 |
| 9 other forms | 107 | 80 | 2 | 25 | 1,219 |
| `SingleInstanceMutex` | 5 | 5 | 0 | 0 | 0 |
| C functions (`<Module>`) | 114 | 0 | 2 | 112 | about 3,200 |

Of the forms' 437 native methods, 412 use byte buffers, native globals, C strings or the C functions.
Only 13 are native just because of the Windows hook that centers message boxes (`SetWindowsHookEx`
appears 320 times). In C# that hook becomes one helper, but it doesn't make many methods simple.
`Welcome`, `WorkingFolder`, `Job_history` and `ProjectName` are entirely managed.

## How each construct maps to C#

Counts are over the masked source, except where marked as IL.

| Construct | Count | In C# | Effort |
| --- | ---: | --- | --- |
| Managed syntax (`->`, `::`, `gcnew`, `^`, `safe_cast`, `typeid`, `array<T>^`, delegates) | throughout | Direct equivalents | Scriptable, as phase 2 was. Harder than phase 2: `->`, `.` and `::` must become `.` knowing what each name is |
| Native arrays (locals, globals, struct members) | 1,414 declarations | `stackalloc byte[] { ... }`, `byte[]` or fixed buffers | Mechanical |
| `memcpy`/`memset`/`memcmp` | 1,615 | `Span<byte>.CopyTo`/`Fill`/`SequenceCompareTo`, or `Buffer.MemoryCopy` | Mechanical, but every pointer offset has to be checked |
| Pointer declarations, casts, `&x` | 598, 496, 1,072 | `unsafe` pointers with `fixed`, or spans and offsets | Hand work |
| Native globals (`channelList`, `slotData`, `usbDeviceList`, `portDriver`, buffers, hook handles) | 415 methods use them (IL) | Static fields. Those whose address is passed to C code go in unmanaged memory or need `fixed` | Design once, then mechanical |
| Initialized globals at fixed addresses (the data files above, AES tables) | 661 that ILSpy can't express | `static ReadOnlySpan<byte>` (read-only) or arrays copied to unmanaged memory | Mechanical, from the `.inc` files |
| Win32, SetupAPI, CfgMgr, libusb, port I/O calls | 2,159 sites, about 100 imports | `[DllImport]` (or the CsWin32 generator) | Mechanical |
| `sprintf` family | 175 | `string.Format`/`ToString("X2")`; formats used are simple (`%02X`, `%s`, `\\.\%c:`) | Easy, but output that reaches files must be byte for byte |
| C stdio (`fopen`, `fread`, `fwrite`, `fputs`...) | 243 | `FileStream` | Easy for `"rb"`/`"wb"` (54); the 7 text-mode opens need care (below) |
| `char*` from `Marshal::StringToHGlobalAnsi` | 125 | Encoding with the ANSI code page | Easy, if kept ANSI (below) |
| Narrowing conversions C++ does silently | 336 (C4244 at `/W4`), 14 constant truncations (C4309) | Explicit casts; C# is unchecked by default, so they wrap the same | Mechanical, but there are many |
| `int` used as `bool` (`if (AtapiDataIn(...))`) | many | `!= 0` | Mechanical |
| `goto` | 53 | Same; all 53 jump to a label in an enclosing block, which C# allows | None |
| `std::string`, `md5wrapper`, C++ destructors on unwind | 25 uses; 210 unwind calls in ILSpy's output | A C# class and `using`/`finally`; MD5 can use `System.Security.Cryptography.MD5`, AES the same | Small |
| CBT hook procedures (5) | 5 | `[UnmanagedCallersOnly]` methods passed as function pointers, or delegates kept alive | Small, but a GC'd delegate is a crash |
| Pointers kept in `int` (`(int)(void*)StringToHGlobalAnsi(...)`) | a few | `IntPtr` | Small; it is why the build is x86 only either way |

## Where a natural C# translation would change behavior

These are the traps. Each one is a place where idiomatic C# reads the same but doesn't do the same.

1. **String `==`.** C# compares string text, as C++/CLI does. The 17 comparisons phase 2 kept as
   reference comparisons (`(Object^)a == (Object^)"x"`) must become `(object)a == (object)"x"` or
   `ReferenceEquals`, or be fixed on purpose. That is the same decision STATUS.md already leaves open.
2. **Text-mode files.** The key database's CSV export (there is one in `DataBaseView` and one in `Form1`)
   builds its lines with `"\n"` and writes them with `fopen(name, "w+")` and `fputs`. Text mode turns each `"\n"` into `"\r\n"`, so the file on disk has
   CRLF lines. `File.WriteAllText` would write LF lines in UTF-8, which changes the CSV format, so it
   needs your approval first (CLAUDE.md, "Data files keep their format"). The two imports (`"r"`) and the
   session logs (`"a+"`) are text mode too.
3. **ANSI text.** File names and the CSV text pass through `StringToHGlobalAnsi`, which uses the ANSI code
   page, and the Win32 calls are the `A` versions. C# strings are UTF-16 and .NET's default file
   encoding is UTF-8. To keep the files the same, the port has to encode with the ANSI code page. On .NET 5
   and later that needs `CodePagesEncodingProvider` registered first.
4. **`strtok` in the CSV import.** It skips empty fields (two commas count as one). `string.Split`
   doesn't, so a row with an empty cell would be read into different columns.
5. **`char` is a different type.** C++ `char` is a signed byte; C# `char` is 16-bit UTF-16. Each `char`
   buffer has to become `byte` or `sbyte` by how it is used. A wrong choice changes comparisons with
   values of 0x80 and up.
6. **Integer conversions.** C# promotes arithmetic the way C++ does. The C++ compiler reports only one
   signed/unsigned comparison (C4018), whose meaning would differ. The 336 narrowing sites just need
   casts. The risk is a cast put in the wrong place, not a semantic gap.
7. **Varargs.** On modern .NET, `__arglist` calls (how ILSpy writes the `sprintf` calls) work only on
   Windows and are undocumented (dotnet/runtime issue 48796). The calls should become C# formatting, not
   P/Invoke.

## Routes

**A. Decompile the C++/CLI build with ILSpy.** Measured and rejected. The new build has real names, but
ILSpy's C# has the same shape as the release's decompile (`reports/csharp_decompile_stats.txt`): 152,649
lines, of which:
- 95,096 lines of byte-by-byte `Unsafe.As` stores (each local array initializer becomes one line per byte);
- 661 globals with their initial data lost;
- 156 native externs with no `DllImport`;
- 1,288 `Unsafe.AsPointer` uses;
- 178 `__arglist` calls;
- 210 unwind calls.

The source is a far better starting point than the IL.

**B. Translate the C++/CLI source to C#, all at once.**
- A script, like `tools/port_cppcli.py`, would do the managed syntax, the designer code and the data
  arrays.
- The native methods would be translated by hand, first as literal `unsafe` C# that keeps each
  function's structure so it can be reviewed against the C++, and made idiomatic later.
- The whole program changes at once, and nothing runs until all of it compiles.

**C. Port in stages (the better C# route).**
- A C# executable can reference a C++/CLI DLL, on .NET Framework 4.x and, with `/clr:netcore`, on modern
  .NET. So the program can be split: `WinMain` and the forms move to C# one at a time, and the rest stays
  C++/CLI until its turn.
- Order: the 4 all-managed forms first, then `DataBaseView`, `KeyCR`, `DumpFile`, `FixSerial`,
  `Common_Barcode`, `FreeKey`.
- `Form1` last: it is one class of 27,000 hand-written lines, so it has to be split into C# partial-class
  files as it moves.
- The C units can stay C++. Another option is to compile them as plain native C (no `/clr`) into a DLL
  with a C API that C# calls. That keeps their source unchanged, but turns their IL into x86 code, a
  change of its own.
- Each stage is a working program that can be tested.

**D. Stay in C++/CLI and move to a modern .NET.** This is what phase 2 was for. Microsoft's porting
guide lists the limits:
- `-clr:netcore` builds only a DLL. An executable isn't supported, so a small executable (C#, or
  native) loads it. `WinMain`'s work moves there.
- It is Windows only (as JungleFlasher is) and keeps a `.vcxproj` (no SDK-style project).
- It needs VS 2019 or later, a compiler change from VS 2010. Its IL differs more from this build's than
  phase 2's did, so expect more differences to explain; that hasn't been measured yet. The comparison is
  still method by method, of the same source.
- The guide doesn't mention the Windows Forms designer. A Microsoft Q&A answer (2024) says the designer
  that modern .NET uses doesn't support C++/CLI. So forms would be edited as code, as they are now.

## How a C# port could be verified

- **No identical-IL proof.** C# and C++/CLI emit different IL for the same logic. `compare_builds.py`
  can't pair them.
- **Pure functions** (AES, MD5, the firmware parsing, patching and key extraction that work on buffers):
  differential tests. Give both builds the same inputs and compare the outputs byte for byte. Many are
  private `Form1` methods that read controls, so the tests construct the form without loading it. That
  is still running JungleFlasher's code, so do it in the VM, and ask first.
- **Drive code:** record the commands each build sends for each operation. Use a shim in place of
  `DeviceIoControl`, libusb and the port I/O driver, with canned drive replies, and compare the two
  recordings (FEASIBILITY.md, Level 1). This harness doesn't exist yet, and it is the largest unknown:
  each drive family (Liteon, Hitachi, Samsung, BenQ) needs its replies scripted.
- **Data files:** round-trip tests for the CSV export and import, and for each `.bin` the program writes.
- **An untested idea:** for the managed-only methods, decompile both builds with ILSpy and compare the
  C#. ILSpy hides many compiler differences, so the two may come out close enough to diff.

## Sources

- Microsoft, [Porting a C++/CLI project to .NET](https://learn.microsoft.com/en-us/dotnet/core/porting/cpp-cli):
  `-clr:netcore`, DLL only, Windows only, no SDK-style projects, VS 2019 or later.
- Microsoft Q&A, [net8 windows form design view problem](https://learn.microsoft.com/en-gb/answers/questions/1663087/net8-windows-form-design-view-problem)
  (May 2024, Microsoft external staff): the out-of-process designer that modern .NET uses doesn't support
  C++/CLI.
- dotnet/runtime, [issue 48796](https://github.com/dotnet/runtime/issues/48796) (open): native varargs
  work only on Windows, through the undocumented `__arglist`.
