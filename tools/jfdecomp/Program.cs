using ICSharpCode.Decompiler;
using ICSharpCode.Decompiler.CSharp;
using ICSharpCode.Decompiler.CSharp.ProjectDecompiler;
using ICSharpCode.Decompiler.Metadata;

// usage: jfdecomp <assembly> <output directory>
// Writes a C# project (one file per type, .resx per form) the way ILSpy's "Save Code" does.
if (args.Length != 2)
{
    Console.Error.WriteLine("usage: jfdecomp <assembly> <output directory>");
    return 2;
}
var input = Path.GetFullPath(args[0]);
var outDir = Path.GetFullPath(args[1]);
Directory.CreateDirectory(outDir);

var module = new PEFile(input);
var resolver = new UniversalAssemblyResolver(input, false, module.DetectTargetFrameworkId());
var settings = new DecompilerSettings(LanguageVersion.Latest)
{
    ThrowOnAssemblyResolveErrors = false,
    UseSdkStyleProjectFormat = true,
};
var decompiler = new WholeProjectDecompiler(settings, resolver, null, null, null);
decompiler.DecompileProject(module, outDir);
Console.WriteLine("decompiled " + input + " -> " + outDir);
return 0;
