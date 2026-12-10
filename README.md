# JungleFlasher

JungleFlasher 0.1.96 is the Xbox 360 tool for reading, flashing and spoofing the firmware of the
console's DVD drives (Hitachi, Samsung, BenQ and Lite-On). It's what repairers use to pair a drive with
a console. It was released without source and is no longer maintained.

This repository is its source, reconstructed from the released binary. On `master` it's Managed
Extensions for C++ (MC++) with Windows Forms, built with Visual Studio .NET 2003 for .NET Framework 1.1,
the same toolchain as the original. On this branch, `vs2010`, it's C++/CLI, built with Visual Studio
2010 for .NET Framework 4.0, a step toward a modern .NET. The port changed the syntax only: compared
method by method with the MC++ build, the compiled code does the same, and docs/STATUS.md lists the few
places where it is written differently.

## Status

The source in `src/` is the whole program. As of the tag `0.1.96b-reference` it compiled back to the release
(the changes since are listed below). Every method compiled to the same IL as the original. The only
exception was the forms' designer code, which spells out the controls' new names. Compared as a whole
executable, the build differed from the release only in:

- the obfuscation and the author's signature;
- the build machine's paths and times;
- those names;
- two linker details: the order of zero-initialized globals, and the count of object files recorded in
  the executable's header.

Methods, fields, form controls, types, parameters, local variables and native structure members have
descriptive names.

### Functionality changes from the release

- Removes browser controls for the ad banner and the tab for the IRC client
- Remove all dead donation links
- Redirect guide links to the ConsoleMods wiki (https://consolemods.org/wiki/Xbox_360:Drive_Flashing)

[docs/WORKBENCH.md](docs/WORKBENCH.md) covers the tools that check the source against the release.
[docs/DECOMPILATION.md](docs/DECOMPILATION.md) covers how the source was written.

## Building

This branch builds with Visual Studio 2010 (`master` has the Visual Studio .NET 2003 build). Prerequisites:

- Visual Studio 2010 with Visual C++, which installs the .NET Framework 4.0. The build here used the RTM
  compiler, `cl` 16.00.30319.01.

Everything the build needs is in `src/`. There is only a `Debug` configuration, because the release
was a Debug build.

From the command line, open the Visual Studio 2010 Command Prompt. Alternatively, run
`vcvarsall.bat x86` from Visual Studio's `VC` folder. Then, from the repository root:

```
msbuild src\JungleFlasher.sln /t:Rebuild /p:Configuration=Debug /p:Platform=Win32
```

In Visual Studio, open `src\JungleFlasher.sln` and choose Build > Rebuild Solution.

Either way the output is `src\Debug\JungleFlasher.exe`, with its `.pdb` and `.map`. To run it, a PC
needs the .NET Framework 4.0 or later and Visual Studio 2010's debug runtime, `msvcr100d.dll` and
`msvcp100d.dll` (in Visual Studio's `VC\redist\Debug_NonRedist\x86`, for test machines only), next to
the exe. [docs/WORKBENCH.md](docs/WORKBENCH.md), "The VS 2010 build", lists how the project differs
from the 2003 one.

If you save a form in the designer, it rewrites the form's `.resx`. Restore the file with git unless
you meant to change a resource.

## Running

When JungleFlasher starts, it installs and starts a kernel driver for direct port I/O, `portio32.sys`
or `portio64.sys`. It removes the driver again when it closes. Neither driver is signed, so 64-bit
Windows won't load it. JungleFlasher then reports that it can't install the driver and carries on.

To keep the driver from loading on any version of Windows, put empty files with its names next to
`JungleFlasher.exe`. JungleFlasher uses those instead of its own copies, and they fail to load:

```
type nul > portio32.sys
type nul > portio64.sys
```
