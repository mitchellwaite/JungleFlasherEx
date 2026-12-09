# What JungleFlasher.exe is made of

Everything here comes from the two binaries (hashes in WORKBENCH.md), using `tools/inspect_pe.py`
(outputs in `reports/inspect_*.txt`), `tools/verify_reference.py`, ildasm, ILSpy 9.0 and IDA 9.4.
"Original" or "release" is the released 0.1.96 exe. The "de4dot build" is a deobfuscated copy made
elsewhere with de4dot. The "reference" is the release with only the obfuscation undone, made here by
`tools/jfref`; it is what the rebuild and the decompile now consume (§5).

## 1. Compiler and language: Managed Extensions for C++, VS .NET 2003, Debug

| Evidence | Meaning |
| --- | --- |
| PE linker version 7.10; Rich header `Linker710`/`Utc1310_CPP`/`Utc1310_C`/`Masm710`, build **3077** | Linked by VS .NET 2003 RTM (7.10.3077). 43 C++ objects (`Utc1310_CPP`), 143 C and 26 MASM objects (the static CRT), resources by `Cvtres710`. Two `Linker600` (VC6) entries, probably the libusb0 import library. |
| CLR header flags `0x8`: **ILONLY clear**, strong-name signed | Mixed-mode image: managed and native code in one PE ("It Just Works" interop) |
| Metadata `v1.1.4322`; references `mscorlib 1.0.5000.0` and **`Microsoft.VisualC 7.0.5000.0`** | Built for .NET 1.1, by the C++ compiler (Microsoft.VisualC holds MC++'s `modopt` types and attributes). On Windows 10 it rolls forward to CLR 2 (.NET 3.5). |
| `modopt(IsConstModifier)`, `IsLongModifier`, `CallConvCdecl/Stdcall/Thiscall` in signatures; 255 `DebugInfoInPDB`, 122 `MiscellaneousBits` attributes | MC++ (`/clr`, old `__gc` syntax). C++/CLI didn't exist until VS2005. |
| `DebuggableAttribute(true, true)` (`01 00 01 01 00 00`) | JIT optimizer disabled: a **Debug** build (`/Od`). The IL is unoptimized and very literal. |
| CRT source names `dbgheap.c`, `dbgrpt.c`, `checkclr.c`, `f:\vs70builds\3077\vc\crtbld\crt\src\sprintf.c`; a debug `operator new(size, _DebugHeapTag, file, line)` | Linked against the VS2003 **debug** static CRT |
| `…\visual studio projects\…\jungleflasher\Form1.h` | The code lives in headers, as the VS2003 MC++ Windows Forms template generates it |
| `AssemblyKeyFile("..\\jf.snk")`, `AssemblyDelaySign(true)`; the original has a real signature | Strong-named with the author's key; the de4dot build's signature is zeroed (invalid) |

## 2. Where the code is

| Part | Size | Contents |
| --- | --- | --- |
| IL method bodies | 871 bodies, about 1.4 MB of IL, `.text` `0x1000`–`0x1599B8` | **All application code.** 12 Windows Forms classes (`Form1`, `FreeKey`, `DataBaseView`, `DumpFile`, `FixSerial`, `KeyCR`, `Common_Barcode`, `Job_history`, `ProjectName`, `Welcome`, `WorkingFolder`, `Donate`) plus about 160 global functions (`<Module>`) |
| Native code | about 130 KB, `.text` after the IL | The VS2003 debug CRT only. IDA shows nothing application-specific. |
| Native methods visible to IL | 141 | 93 linker import thunks (`jmp [IAT]`: KERNEL32, SETUPAPI, ADVAPI32, USER32, GDI32, WINMM, libusb0); 43 CRT functions (`malloc`, `sprintf`, `fopen`, `memcpy`, `strstr`, `new`/`delete`, the `__Cxx*` exception helpers…); 4 VC7.1 STL helpers (`std::_Lockit` ctor/dtor, `_String_base::_Xlen`/`_Xran`); and the entry point `_WinMainCRTStartup` |
| Native globals visible to IL (FieldRVA) | 661 (499 in `.rdata`, 162 in `.data`) | String literals, constant tables, drive-side code blobs (e.g. the Hitachi read routines), mutable state |
| Opaque value types (ClassLayout) | 255 | Native C++ structs/arrays as fixed-size blobs; fields are reached by byte offset |
| VTable fixups | 159 | Managed functions that native code (or a native function pointer) calls: WinMain, callbacks, C++ unwind destructors |
| Resources | 12 `.resources` + `Interop.SHDocVw.dll`, `AxInterop.SHDocVw.dll` | WinForms designer data; the IE WebBrowser control interop |

## 3. Startup (IDA, `tools/ida_crt_startup.py`, `reports/crt_startup.txt`)

The CLR entry-point token is the **native** `_WinMainCRTStartup`. It runs the CRT's C initializers
(`__xi_a..__xi_z`) and C++ initializers (`__xc_a..__xc_z`), then calls WinMain through a linker thunk
`jmp [0x66A764]`, whose vtfixup slot holds token `0x0600005A` (`smethod_89` in the de4dot build).
All 8 initializers are native CRT (the `checkclr.c` CLR version check, `__security_init_cookie`, STL lock
init, stdio/onexit setup), so there are **no managed static initializers** to preserve. WinMain never
reads its arguments. It does a single-instance check and `FindWindowA`, then runs `Form1`.

## 4. Native pointers in data

The image has 3,630 base relocations, but only **24** fall inside data that managed code reads:

- 12 function-pointer globals point at linker `jmp [slot]` thunks of managed functions (e.g. the
  `SetWindowsHookExA` hook procedure, C++ unwind destructors),
- 9 point at the native `std::_Lockit::~_Lockit` (used by C++ unwind),
- 3 form a table of pointers to string literals.

Everything else that is relocated belongs to the CRT.

## 5. Obfuscation (release) and what de4dot changed

`tools/verify_reference.py` pairs every definition of the de4dot build with the release's and compares
them (`reports/verify_reference.txt`). What Spices.Net (evaluation copy) did to the release:

| Release | de4dot build |
| --- | --- |
| **String encryption:** 2,016 decryptor methods in an added `.odata` section, each `Encoding.Unicode.GetString(table, offset, length)` over a 78,448-byte table that a class constructor decrypts at startup (XOR with the assembly's public key). Every string literal is a call to one of them. | `ldstr` of the plain string. Every one matches the verifier's own decryption of the release. |
| **Proxies:** the bodies of the 12 forms' `Dispose`, `Form1.WndProc` and `Class0.Finalize` moved into 13 obfuscator types; the originals just forward their arguments | Inlined back; each equals the moved body |
| **Resource names:** each form's `.resources` renamed to a hash (`0.803209257`), loaded through a `ResourceManager` subclass that hashes the name it looks up | Renamed back (`ns0.Form1.resources`), plain `ResourceManager`. All 12 names match the hash of their form's type name, and every resource's content is identical. |
| Type/member names `0.0`, `0.1`, … `0.┌` | Renamed in de4dot style: `ns0.Form1`, `Class0`, `GStructN`/`StructN`, `method_N`, `smethod_N` (event handlers like `Form1_Load` survived) |
| Markers `NineRays.Obfuscator.Evaluation`, `NineRays.Decompiler.NotDecompile`, `SuppressIldasmAttribute`; a decoy type (TypeDef #272: an interface nested in a compiled struct, its name offset `0xFEF0` past the end of `#Strings`, one static field whose FieldRVA row says `0x7FFFFFFF`) | Markers and the attributes using them removed; the decoy kept as `Interface0` with its FieldRVA row dropped |
| Valid strong-name signature | Signature zeroed |

Everything else matches: every image byte outside the metadata, the IL method bodies and the
resources (`.data`, `.rsrc`, `.reloc`, the native CRT code, the 661 globals' data, the vtfixup table and
its 159 slots), all 141 native methods (same RVAs), and the signatures, flags, layouts and marshaling of
every paired type, method and field.

**But de4dot also ran its control-flow cleanup, so its method bodies are not the release's compiled
IL.** Of the 870 IL bodies:

| Bodies | Compared with the release (obfuscation undone, tokens resolved) |
| --- | --- |
| 163 | Same IL. Only 7 are also byte-identical; the rest differ only in token numbers. |
| 195 | Same instructions, but de4dot wrote a tiny header: max stack 8 instead of the compiler's value, "init locals" cleared. None has locals or uses `localloc`, so this can't change behaviour. |
| 501 | Rewritten (blocks reordered, branches to the next instruction dropped, unused locals removed and the rest renumbered, branch conditions inverted). Exactly the same calls, field accesses, types and strings, as multisets. |
| 11 | Rewritten, and also lost a load into a local nothing reads (`ldstr ""` 8 times, `ldsflda` 3 times): dead stores de4dot removed |

The debug build's `/Od` code is full of exactly the patterns de4dot "cleans up", so these rewrites
aren't undoing obfuscation; they change the compiler's output. de4dot's cleanup is meant to preserve
behaviour, and the reference counts above are consistent with that, but it isn't proven. For anything
that has to match the compiled code (a VS .NET 2003 source match, or "the rebuild is the shipped
program"), the reference has to come from the release itself.

### The reference (`tools/jfref`)

`tools/jfref` (C#, on dnlib) makes `work/ref/JungleFlasher.exe` from the release and undoes exactly
the rows of the table above, nothing else (`reports/jfref.txt`):

- 6,802 decryptor calls become `ldstr` of the string, decrypted by jfref from the release's own table
  and public key. `call` and `ldstr` are both 5 bytes, so no offset moves.
- The 14 proxies get the moved body back as stored (header, locals and exception clauses included).
- The 11 `new` of the scrambler become `new ResourceManager(Type)`, using the release's own MemberRef.
  The 12 hashed resource names get their form's name back. The hash is weak (`P` and `2I` collide on
  `0.796917801`), so a collision goes to the type that derives from a WinForms class.
- 20 types are removed: the string table and its 2,016 decryptors, the scrambler, the 13 proxy
  holders, the 3 markers (and the 3 assembly attributes that use them) and the decoy. A check
  refuses to write if anything kept still references them, or if anything kept has code or data in
  `.odata`.
- Names come from the de4dot build through the pairing `verify_reference.py` found (`--pairs`): names
  only, never code. The release keeps Param rows for only a few methods, so jfref adds de4dot's 1,563
  parameter names. Every kept TypeDef, MethodDef and Field keeps its row number (269/1,011/1,276, the
  same as in the de4dot build), and no dummy rows are needed: everything removed sits after the last
  compiled row.
- dnlib's `NativeModuleWriter` leaves the native code, data, vtfixups and FieldRVAs in place and puts each
  body back at its old address. The image keeps the release's sections and size. Stock dnlib would
  still re-encode the bodies (tiny headers where they fit, small exception sections, zeros in unused
  clause fields), so jfref builds against a copy patched by `tools/jfref-dnlib.patch`, which keeps:
  - fat headers fat (VS2003 writes every body fat, with init-locals set, even 3-byte ones);
  - fat exception sections, with VS2003's DataSize, which leaves out the 4-byte section header (the
    CLR counts DataSize / 24, so both forms read the same);
  - the class-token field of finally/fault clauses. The CLR ignores it, but VS2003 leaves a stale
    token from the object file there (`0x01000074`, `0x010000C4`, `0x010001FC`; 192 clauses, some
    pointing past the end of the TypeRef table).

Result, checked by `verify_reference.py` against the release (`reports/verify_jfref.txt`): **all 870 IL
bodies have the release's IL, and all 870 are byte for byte the release's** (header, code, padding,
exception sections) apart from token numbers. No header changes, no rewrites, no unexplained
differences. Every image byte outside metadata and method bodies is identical, and section layout and
image size are unchanged. jfref's output is deterministic (SHA-1 in WORKBENCH.md).

## 6. Why ILSpy's C# project doesn't just work

`decompile.ps1` output for the reference (`reports/csharp_decompile_stats.txt`): 256 files, 148,096
lines. The de4dot build gives almost the same counts (259 files, 148,050 lines, 1,734 address-of uses,
the same 1,562 probe errors). `Form1.cs` is 44,521 lines and `FreeKey.cs` 85,951, of which two event
handlers (`FreeKey_Load`,
`comboBox1_SelectedIndexChanged`) are ~42,500 lines each. Those are C++ local-array initializers that
MC++ compiled into one store per byte (96,000 `Unsafe.As<…>(ref Unsafe.AddByteOffset(…)) = 0x85;` lines).

What C# can't express, counted in the generated source:

| Construct | Count | What ILSpy does with it |
| --- | --- | --- |
| Global with initial data (FieldRVA on a non-array type) | 640 | Emits a plain static field with the bytes in a `/* Not supported: data(…) */` comment, so the data is **lost** |
| Address of a global | 1,752 | `Unsafe.AsPointer(ref global)`. Compiles with a package, but C# statics live in the GC heap and can move, unlike the original's image-backed globals. |
| Native method without an import record | 141 | `extern` with `MethodCodeType.Native` and no `DllImport`: compiles, fails at run time |
| Callback pointer through a vtfixup thunk | 21 | `int**` globals holding the original's absolute thunk addresses |
| C varargs (`sprintf`, `fprintf`, `printf`) | 275 `__arglist` | Some are in positions C# rejects |
| C++ destructor-on-unwind | 188 `__CxxCallUnwindDtor` calls | Kept as calls inside fault handlers |
| Native entry point | 1 | No `Main` |

Compile probe (`decompile.ps1 -CompileProbe`, .NET Framework 4.8 x86, VS 2022 MSBuild):

1. Retargeted to net48 with the interop DLLs referenced: **5 errors**, all in declarations (missing
   `jf.snk`; `unmanaged[Stdcall, Stdcall]` function pointers; in the de4dot build, the decoy interface
   nested in a struct), which hide the rest. Steps 1 and 2 were measured on the de4dot build.
2. Those fixed: **195,136 errors**, of which 194,617 are the missing `System.Runtime.CompilerServices.Unsafe`,
   415 private `<Module>` globals, 97 `__arglist`, 2 `Span`, 4 struct reinterpret casts, 1 missing `Main`.
3. With `System.Runtime.CompilerServices.Unsafe`/`System.Memory` added and the globals made internal:
   **1,562 errors** (`reports/csharp_compile_probe.txt`): 1,267 `int`→`IntPtr` offset arguments,
   191 `ref` arguments to `Unsafe` overloads that .NET Framework lacks, 97 `__arglist`, 4 casts,
   2 `stackalloc`, 1 `Main`.

So compiling is a few mechanical passes away. Running correctly needs the semantic work in the first
table, which is what [PLAN.md](PLAN.md) phase 3 is about.

## 7. The IL-faithful rebuild (`build.ps1`)

ildasm handles the mixed image (669,000 lines of IL, 1,247 `.data` blocks, 159 `.vtfixup`s); ilasm
rejects only the 141 native methods. `tools/rewrite_il.py` changes exactly these
(`reports/rewrite_report.txt`):

- 93 import thunks → `pinvokeimpl("<same dll>" as "<same name>" winapi|cdecl)`, with the calling
  convention taken from the `CallConv*` modopt.
- 43 CRT functions → `msvcrt.dll`, which exports every one of them, including the mangled
  `new`/`delete` and the `__Cxx*` exception helpers. The debug `operator new(size, tag, file, line)` binds
  to `malloc`, which is safe because it is cdecl.
- `std::_Lockit` ctor/dtor (a CRT critical section in VC7.1) → `Monitor.Enter`/`Exit` on one shared
  object, because JungleFlasher starts worker threads; `_Xlen`/`_Xran` → throw.
- `_WinMainCRTStartup` → an IL entry point that calls WinMain with zero arguments and `SW_SHOWDEFAULT`.
- The 24 native pointers: function-pointer globals are moved onto their vtfixup slot (the CLR writes
  the unmanaged-callable thunk address there at load); the 9 `_Lockit` destructor pointers onto a new
  slot for the stub; the string table becomes `&(label)` items so ilasm emits relocations.
- `.corflags` `0x8` → `0x2` (32-bit required, not signed).

Result on the reference (`reports/il_compare.txt`): all **1,011** methods accounted for. **870
identical** (every IL body, so the release's compiled IL; §5), 136 native → P/Invoke, 5 deliberate
replacements. (`build.ps1 -Source de4dot` still gives the earlier result: 872 identical to the de4dot
build, its 870 bodies plus the 2 methods de4dot added.)

ildasm doesn't show everything in a method header, so `tools/header_compare.py` compares the reference's
and the rebuild's headers and exception sections directly (`reports/header_compare.txt`): 804 of the 870
are identical. The other 66 differ only where ilasm can't do what VS2003 did, and none of it changes
behaviour:

- 51 bodies lose "init locals". They have no locals, and none uses `localloc`, the only other thing the
  flag affects.
- 14 bodies lose VS2003's stale class-token field in finally/fault clauses. ilasm writes zeros, or in
  some bodies leaves the field uninitialized, so ilasm's output isn't byte-for-byte deterministic (the
  rebuild's SHA-1 changes from run to run).
- 1 body (`smethod_149`: max stack 8, no locals) gets a tiny header.

PEVerify `/md`, run on the de4dot-based rebuild, found nothing new: its metadata messages are a subset
of the de4dot input's (the same 961 FieldRVA-field and 20 MemberRef notes; the input has 4 more). The
rebuild hasn't been run (see the warning in WORKBENCH.md).

## 8. The VS .NET 2003 pilot (`pilot/`, `tools/match_il.py`)

> `pilot/` became `src/` in DECOMPILATION phase A: `pilot.cpp` was split into `ata.cpp`, `portio.cpp` and
> `main.cpp`, `cbtproc.cpp` is `hooks.cpp`, `fixserial.cpp` is `FixSerial.cpp` and `FixSerial.h`, and the
> generated includes are inline in the form headers. This section describes the pilot as it was.

Can MC++ source compiled by the original compiler reproduce JungleFlasher's IL exactly? The pilot wrote
pieces of the program as source in `pilot/`, compiled them with `cl` 13.10.3077 in the XP VM
(`pilot/build.cmd`, run through `vm/`) and compared the result with the reference using
`tools/match_il.py`. It ran in three rounds. The first took ordinary code:

- five global functions: the portio driver helpers (`timeGetTime`, `DeviceIoControl`, `CreateFileA`,
  the service install, `GetModuleFileNameA`/`strrchr`);
- the whole `Job_history` form: constructor, `Dispose`, the designer's `InitializeComponent` and the
  Load handler (registry reads, `String::Concat`, a `while (1)` loop);
- the MD5 helper: RFC 1321's reference MD5 as members of a class `MD5` (`MD5Transform` is 2,396 bytes
  of IL from the `FF`/`GG`/`HH`/`II` macros) and the "md5wrapper" class around it, including two
  methods the JungleFlasher author added. These pass `std::string` by value, so they bring destructor
  unwinding (`__CxxCallUnwindDtor` in nested fault blocks), a `sprintf` call, `fopen`/`fread`, and 30
  VC7.1 STL template instantiations (`basic_string`, `char_traits`, `allocator`). One of those,
  `basic_string::_Copy`, has VC7.1's `catch (...) { _Tidy(true); throw; }`, so C++ catch blocks
  (filter clauses calling `__CxxExceptionFilter`, a rethrow through `_CxxThrowException`) are covered
  too; JungleFlasher's own code has no C++ `catch`, only managed ones.

The second took the cases C# can't express and that looked hardest to match:

- **`FreeKey_Load`**, the method that is 42,201 single-byte stores into 132 local arrays (451,306 bytes
  of IL, a third of all the IL in the program), followed by combo-box and label setup. Every array has
  every byte stored, i.e. the source listed every element (`unsigned char a[N] = { ... };`); a partial
  initializer compiles to stores plus an `initblk`. The arrays are never read afterwards.
  `tools/gen_arrays.py` writes the 132 declarations from the reference's IL into
  `work/pilot/freekey_arrays.inc` (JungleFlasher's data, git-ignored), in the order the method
  initializes them; the rest of the method and `method_0` are written by hand in `pilot/FreeKey.h`.
- **A native callback**: `FixSerial`'s copy of the CBT hook that centres a `MessageBox` over its form
  (`smethod_33`), whose address the click handlers pass to `SetWindowsHookExA`. `&CBTProc` compiles to
  a load of a `__unep` pointer global that holds the address of the function's vtfixup thunk; the
  matcher compares the pointer by what it points to.
- **Managed catch blocks**: `FixSerial::pictureBox1_Click`/`2_Click` (`try { Process::Start(...) }
  catch (Exception* ex) { ...MessageBox... }`).

The third took what was left untried, and a first look at `Form1`:

- **libusb-win32 code** (`smethod_22` to `30`, and the copies `smethod_4`/`5`): the driver layer for the
  Xecuter X360USB PRO (USB vendor `0x11D4`, product `0x8333`/`0x8337`), 64-byte bulk packets on endpoints
  `0x01`/`0x81`. libusb's `usb_bus` and `usb_device` are byte-packed (532 and 556 bytes); VS2003 marks
  every access through them with `unaligned. 1`. `pilot/usb.h` declares the parts of libusb-win32's API
  that are used, and `pilot/libusb0.def` makes the import library for `libusb0.dll`.
- **switch statements.** The program has one dense switch (`Form1::method_361`, on `GetDriveType`) and
  about 14 sparse ones, which compile to compare chains. `smethod_123` is JungleFlasher's copy of the
  well-known `GetDrivesDevInstByDeviceNumber` sample (SetupAPI enumeration of the disk and CD-ROM
  interfaces), changed so that floppies and fixed drives return 0.
- **`Form1`**: its 417 fields, generated from metadata by `tools/gen_class.py` (with stubs for the 147
  methods the written ones use); its 61,888-byte `InitializeComponent`, generated from ILSpy's C# by
  `tools/designer_to_mcpp.py`; the constructor, `Dispose`, the interop assembly resolver `method_0`, and
  `method_361`, which lists the drive letters, sends an INQUIRY through `IOCTL_SCSI_PASS_THROUGH_DIRECT`
  to each CD/DVD drive and selects the first Hitachi GDR3120L (a dense switch, a `try`/`catch` with
  `continue` inside a `for` loop, a hand-filled `SCSI_PASS_THROUGH_DIRECT`).

`match_il.py` pairs the candidate's definitions with the reference's from a list of anchors
(`pilot/pairs.txt`) and grows the pairing through calls, field accesses and signatures, like
`verify_reference.py`. It compares every instruction with the operands resolved, the method headers,
the exception clauses and the raw body bytes with token numbers masked. It also compares the types
(flags, class layout), the fields (for native globals, the initial bytes; a pointer by what it points
to) and the custom attributes. Names are never compared.

Result (`reports/pilot_match.txt`): **all 77 method bodies match the reference byte for byte apart from
token numbers**, 522,151 bytes of IL (37.5% of the reference's), and nothing else differs: 77 types, 458
fields (`Form1`'s 417, string literals, GUIDs, the MD5 padding table, two `__unep` pointers, the hook
handles, the USB device state), 180 custom attributes and 56 native methods. The 147 `Form1` stubs are
reported apart and not compared (a stub calls `PilotStub()`). The first two rounds matched every body on
the first compile, from source written the obvious way (the designer template, RFC 1321, the md5wrapper
layout, the usual CBT hook). In the third, the libusb and SetupAPI functions did too; `Form1` took two
fixes to the designer translation (whitespace and code page of string literals) and one to
`method_361` (below). A negative test with deliberately wrong pairs shows the tool reports even a single
changed constant. The two differences the second round showed were outside the bodies, and both were
facts about the original source (below).

What the pilot established:

- **Build settings.** `cl /c /clr /Od /MTd /Zi /EHsc /D WIN32 /D _DEBUG /D _WINDOWS /D _MBCS`. `/MTd`
  is the static multithreaded debug CRT: the release imports `TlsAlloc` and the critical-section
  functions, and calls the native `std::_Lockit`, which exists only with `_MT`. The link must keep base
  relocations (`/FIXED:NO`, or `/INCREMENTAL`, the VS2003 Debug default), as the release has a `.reloc`
  section. Headers, `/W3` and other preprocessor choices don't show in the IL.
- **Literals.** `S"..."` compiles to `ldstr`; a plain `"..."` passed as `String*` compiles to
  `new String(char*)` on a native literal. `Job_history_Load` uses both, so the source has to as well.
  Identical literals share one global, as in the release, which has one per distinct text (a single
  `"\r\n"` for all of `Form1`'s uses; `","` shared by `Form1` and `DataBaseView`).
- **Local slots.** VS2003 numbers locals by how often the function refers to them, most first (so the
  busiest get the one-byte `ldloc.0`–`3`), ties in reverse order of first reference. A struct or array
  counts once, taking an address doesn't count, and the compiler's null-initialization of a `__gc`
  pointer local at entry counts once. Names, declaration order and comma-separated declarations make
  no difference (experiments in `work/exp`: renaming every local of the CBT hook left its slots
  unchanged; using one variable three times moved it ahead of one used once). The rule predicts all 21
  slots of `method_361` and all 15 of `smethod_123`. Natural code therefore reproduces the order, and a
  wrong order means a reference too many or too few: `method_361` first had one slot fewer than the
  reference, because the original keeps `GetDriveType`'s result in an `int` local before the `switch`.
  The null-initializations at entry are in declaration order.
- **switch.** Dense cases compile to an IL `switch` (partly dense ones too: cases 1–4 plus 200 gave a
  200-entry table), sparse ones to a compare chain. A switch on a local or parameter uses it directly; on
  any other expression, the compiler stores it in a temporary of the expression's type first.
- **Source encoding.** `S"..."` literals are converted to UTF-16 from the source's ANSI code page, so
  source with non-ASCII text ("Pógó mo Thóin" in a tooltip) must be Windows-1252, not UTF-8.
- **Headers.** VS .NET 2003's Platform SDK has no `ntddscsi.h` and no `cfg.h`, which `cfgmgr32.h` needs.
  JungleFlasher uses `SCSI_PASS_THROUGH_DIRECT` and `CM_*` functions, so its author had a DDK or copies of
  the declarations; the pilot declares what it uses (`pilot/scsi.h`, `DEVINST`). A pointer to an
  incomplete type (`usb_dev_handle*`) is `void*` in signatures, as in the release.
- **Definition order.** The MD5 and md5wrapper methods come out in the same MethodDef order as in the
  release (`smethod_100` to `116`), so the original source order can be read off the reference.
- **The only bytes that differ** are VS2003's stale class tokens in finally/fault clauses (6 bodies):
  TypeRef numbers left over from the object file, which the CLR ignores. They depend on which types the
  translation unit references, so `match_il.py` masks them and counts them.
- **Field access.** `FreeKey`'s `label2` and `label3` are `public` in the release, though the designer
  writes control fields `private`: the author changed them. Field flags are compared, so the source
  has to say so.
- **Translation units.** The `__unep` pointer global behind `&function` is public and shared when the
  function is inline (`~basic_string`), public when it is defined in the same translation unit, and
  privatescope when it is defined in another one. The release's `__unep` for the hook procedures is
  privatescope, so they are defined outside the forms' translation units; their five `HHOOK` globals
  and window titles are adjacent in `.data`/`.rdata`, which suggests one file holding all five.
  JungleFlasher's 21 `__unep` globals and the layout of `.data` should give the rest of the file
  structure.
- **JungleFlasher's quirks are reproduced, not fixed:** each hook procedure unhooks its own `HHOOK`, which
  nothing sets, while the forms install the hook into another one and unhook it after `MessageBox::Show`
  returns. `method_361` `sprintf`s a drive name ("A:", 3 bytes) into a 1-byte array, calls
  `CloseHandle` on `INVALID_HANDLE_VALUE` when the open fails, and its `continue` out of the `catch` skips
  the shift of the drive mask. `smethod_25` sends the write-block command without copying the data into
  the packet (its twin `smethod_5` does).

The plan for the rest of the program, and the rules above as a playbook, are in
[DECOMPILATION.md](DECOMPILATION.md).
