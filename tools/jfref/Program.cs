// jfref: the released JungleFlasher.exe with only Spices.Net's obfuscation undone (docs/PLAN.md phase 1).
//
// usage: jfref <released.exe> <de4dot.exe> <pairs.json> <out.exe>
//
// Undone, and nothing else:
//   * String encryption: each call to one of the decryptor methods becomes `ldstr` of the string it would
//     return, decrypted here from the release's own table and public key. Both instructions are 5 bytes,
//     so no offset moves.
//   * Proxies: a method that only forwards its arguments to a method in the obfuscator's section gets that
//     body back exactly as stored there (header, locals, exception clauses).
//   * Resource-name scrambling: `new` of the ResourceManager subclass becomes `new ResourceManager(Type)`,
//     and each hashed .resources name gets its form's name back (checked against the obfuscator's hash).
//   * The obfuscator's types (string table and decryptors, proxy holders, scrambler), its markers
//     (NineRays.*, SuppressIldasmAttribute, and the custom attributes that use them) and the decoy type
//     with the corrupt name and FieldRVA rows.
//
// Every other method body is written back as read: same instructions, max stack, init-locals flag,
// locals and exception clauses. Fat headers stay fat, and VS .NET 2003's exception-section size is kept
// (tools/jfref-dnlib.patch). Names come from the de4dot build through the pairing tools/verify_reference.py
// computed (pairs.json): names only, never code. Native code, data, vtfixups and FieldRVAs stay where
// they are (dnlib's NativeModuleWriter), and every kept TypeDef/MethodDef/Field keeps its row number, as
// in the de4dot build.
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.Json;
using dnlib.DotNet;
using dnlib.DotNet.Emit;
using dnlib.DotNet.Writer;
using dnlib.PE;

sealed class Fail : Exception {
    public Fail(string message) : base(message) { }
}

static class Program {
    static readonly Code[] DecryptorOps = { Code.Ldsfld, Code.Ldsfld, Code.Ldc_I4, Code.Ldc_I4, Code.Callvirt, Code.Ret };
    static readonly Code[] CctorOps = { Code.Ldc_I4, Code.Newarr, Code.Dup, Code.Ldtoken, Code.Call, Code.Call, Code.Stsfld,
                                        Code.Call, Code.Stsfld, Code.Ret };
    // data[i] = (byte)(data[i] ^ key[(byte)(~(byte)key.Length & (byte)i)]), key = Assembly.GetExecutingAssembly().GetName().GetPublicKey()
    static readonly Code[] KeyXorOps = {
        Code.Call, Code.Callvirt, Code.Callvirt, Code.Stloc_0, Code.Ldloc_0, Code.Ldlen, Code.Conv_I4, Code.Conv_U1, Code.Stloc_1,
        Code.Ldc_I4_0, Code.Stloc_2, Code.Br_S, Code.Ldarg_0, Code.Ldloc_2, Code.Ldarg_0, Code.Ldloc_2, Code.Ldelem_U1, Code.Ldloc_0,
        Code.Ldloc_1, Code.Not, Code.Ldloc_2, Code.Conv_U1, Code.And, Code.Conv_U1, Code.Ldelem_U1, Code.Xor, Code.Conv_U1,
        Code.Stelem_I1, Code.Ldloc_2, Code.Ldc_I4_1, Code.Add, Code.Stloc_2, Code.Ldloc_2, Code.Ldarg_0, Code.Ldlen, Code.Conv_I4,
        Code.Blt_S, Code.Ldarg_0, Code.Ret };
    static readonly string[] Markers = {
        "NineRays.Obfuscator.Evaluation", "NineRays.Decompiler.NotDecompile", "System.Runtime.CompilerServices.SuppressIldasmAttribute" };

    static int Main(string[] args) {
        if (args.Length != 4) {
            Console.Error.WriteLine("usage: jfref <released.exe> <de4dot.exe> <pairs.json> <out.exe>");
            return 2;
        }
        try {
            Run(args[0], args[1], args[2], args[3]);
            return 0;
        }
        catch (Fail e) {
            Console.Error.WriteLine("jfref: " + e.Message);
            return 1;
        }
    }

    // Names here are often Cyrillic/box-drawing; keep the console output ASCII.
    static string Esc(string s) {
        var sb = new StringBuilder();
        foreach (var c in s ?? "<null>")
            sb.Append(c >= 0x20 && c < 0x7F ? c.ToString() : $"\\u{(int)c:x4}");
        return sb.ToString();
    }

    static bool Ops(IList<Instruction> ins, Code[] codes) {
        if (ins.Count != codes.Length)
            return false;
        for (int i = 0; i < codes.Length; i++)
            if (ins[i].OpCode.Code != codes[i])
                return false;
        return true;
    }

    static string SpicesHash(string s) {
        uint v = 0;
        foreach (var c in s) {
            v ^= c;
            v = (v >> 1) | ((v & 1) << 31);
        }
        return v.ToString();
    }

    static IEnumerable<TypeDef> SelfAndNested(TypeDef t) {
        yield return t;
        foreach (var n in t.NestedTypes)
            foreach (var x in SelfAndNested(n))
                yield return x;
    }

    static int ArgIndex(Instruction i) => i.OpCode.Code switch {
        Code.Ldarg_0 => 0, Code.Ldarg_1 => 1, Code.Ldarg_2 => 2, Code.Ldarg_3 => 3,
        Code.Ldarg_S or Code.Ldarg => ((Parameter)i.Operand).Index,
        _ => -1,
    };

    // What a kept body looked like before writing: compared with the written file afterwards.
    sealed record Shape(string Ops, ushort MaxStack, bool Init, byte HeaderSize, int Locals, int Clauses);

    static Shape ShapeOf(CilBody b) => new(string.Join(" ", b.Instructions.Select(i => i.OpCode.Code == Code.Ldstr ? "ldstr:" + i.Operand : i.OpCode.Name)),
        b.MaxStack, b.InitLocals, b.HeaderSize, b.Variables.Count, b.ExceptionHandlers.Count);

    static void Run(string relPath, string de4Path, string pairsPath, string outPath) {
        var copt = new ModuleCreationOptions { TryToLoadPdbFromDisk = false };
        var rel = ModuleDefMD.Load(relPath, copt);
        var de4 = ModuleDefMD.Load(de4Path, copt);
        var sections = rel.Metadata.PEImage.ImageSectionHeaders;
        var odataList = sections.Where(s => s.DisplayName.StartsWith(".odata")).ToList();
        if (odataList.Count != 1)
            throw new Fail($"expected one .odata section, found {odataList.Count}");
        var odata = odataList[0];
        bool InOdata(RVA rva) => (uint)rva >= (uint)odata.VirtualAddress && (uint)rva < (uint)odata.VirtualAddress + Math.Max(odata.VirtualSize, odata.SizeOfRawData);
        bool InImage(RVA rva) => sections.Any(s => (uint)rva >= (uint)s.VirtualAddress && (uint)rva < (uint)s.VirtualAddress + Math.Max(s.VirtualSize, s.SizeOfRawData));
        var allTypes = rel.GetTypes().ToList();
        var allMethods = allTypes.SelectMany(t => t.Methods).ToList();

        // ---- string encryption
        var groups = new Dictionary<(FieldDef, FieldDef), List<(MethodDef m, int off, int len)>>();
        foreach (var m in allMethods) {
            if (!m.HasBody || !Ops(m.Body.Instructions, DecryptorOps))
                continue;
            var ins = m.Body.Instructions;
            if (ins[4].Operand is not IMethod gs || gs.Name != "GetString" || gs.DeclaringType?.FullName != "System.Text.Encoding")
                continue;
            if (ins[0].Operand is not FieldDef enc || ins[1].Operand is not FieldDef arr)
                continue;
            if (!groups.TryGetValue((enc, arr), out var list))
                groups[(enc, arr)] = list = new();
            list.Add((m, ins[2].GetLdcI4Value(), ins[3].GetLdcI4Value()));
        }
        if (groups.Count == 0)
            throw new Fail("no string decryptors found");
        var ((encF, arrF), decryptors) = groups.MaxBy(kv => kv.Value.Count);
        var strType = arrF.DeclaringType;
        var cctor = strType.FindStaticConstructor() ?? throw new Fail("string table: no class constructor");
        var ci = cctor.Body.Instructions;
        if (!Ops(ci, CctorOps) || ci[6].Operand != arrF || ci[8].Operand != encF)
            throw new Fail("string table: unexpected class constructor");
        int size = ci[0].GetLdcI4Value();
        var dataF = ci[3].Operand as FieldDef ?? throw new Fail("string table: ldtoken is not a field");
        var keyxor = ci[5].Operand as MethodDef ?? throw new Fail("string table: key routine is not a method");
        var ki = keyxor.Body?.Instructions ?? throw new Fail("string table: key routine has no body");
        if (!Ops(ki, KeyXorOps) || !ki.Take(3).Select(i => ((IMethod)i.Operand).Name.String).SequenceEqual(new[] { "GetExecutingAssembly", "GetName", "GetPublicKey" }))
            throw new Fail("string table: unexpected key routine");
        var init = dataF.InitialValue;
        if (init is null || init.Length < size)
            throw new Fail($"string table: field data {init?.Length} bytes, want {size}");
        var data = init.Take(size).ToArray();
        var key = rel.Assembly.PublicKey.Data;
        int nk = key.Length & 0xFF;
        for (int i = 0; i < data.Length; i++)
            data[i] ^= key[~nk & i & 0xFF];
        var strings = new Dictionary<MethodDef, string>();
        foreach (var (m, off, len) in decryptors)
            strings[m] = Encoding.Unicode.GetString(data, off, len);
        Console.WriteLine($"string decryptors: {strings.Count}, table {size} bytes");

        // ---- resource-name scrambler
        var resTypes = allTypes.Where(t => t.BaseType?.FullName == "System.Resources.ResourceManager").ToList();
        if (resTypes.Count != 1)
            throw new Fail($"expected one ResourceManager subclass, found {resTypes.Count}");
        var resType = resTypes[0];
        var resCtors = resType.Methods.Where(m => m.IsInstanceConstructor).ToList();
        if (resCtors.Count != 1)
            throw new Fail("ResourceManager subclass: expected one constructor");
        var resCtor = resCtors[0];
        MemberRef rmCtor = null;   // prefer the release's own reference to ResourceManager::.ctor(Type)
        for (uint rid = 1; rid <= rel.TablesStream.MemberRefTable.Rows && rmCtor is null; rid++) {
            var mr = rel.ResolveMemberRef(rid);
            if (mr is not null && mr.Name == ".ctor" && mr.DeclaringType?.FullName == "System.Resources.ResourceManager"
                && new SigComparer().Equals(mr.MethodSig, resCtor.MethodSig))
                rmCtor = mr;
        }
        Console.WriteLine($"ResourceManager subclass {Esc(resType.FullName)}; using {(rmCtor is null ? "a new" : "the release's")} MemberRef to ResourceManager::.ctor");
        rmCtor ??= new MemberRefUser(rel, ".ctor", resCtor.MethodSig.Clone(), resType.BaseType);

        // ---- proxies
        var proxies = new List<(MethodDef m, MethodDef x)>();
        foreach (var m in allMethods) {
            if (!m.HasBody || InOdata(m.RVA))
                continue;
            var ins = m.Body.Instructions;
            if (ins.Count < 2 || ins[^1].OpCode.Code != Code.Ret || ins[^2].OpCode.Code != Code.Call)
                continue;
            if (ins[^2].Operand is not MethodDef x || !x.HasBody || !InOdata(x.RVA) || strings.ContainsKey(x))
                continue;
            int n = ins.Count - 2;
            if (n != m.Parameters.Count || x.Parameters.Count != n || Enumerable.Range(0, n).Any(k => ArgIndex(ins[k]) != k))
                throw new Fail($"{Esc(m.FullName)} calls {Esc(x.FullName)} in the obfuscator's section but doesn't forward its arguments");
            proxies.Add((m, x));
        }
        Console.WriteLine($"proxies: {proxies.Count}");

        // ---- what to remove
        var remove = new HashSet<TypeDef> { strType, keyxor.DeclaringType, dataF.DeclaringType, resType };
        foreach (var (m, _, _) in decryptors)
            remove.Add(m.DeclaringType);
        foreach (var (_, x) in proxies)
            remove.Add(x.DeclaringType);
        foreach (var t in allTypes)
            if (Markers.Contains(t.FullName))
                remove.Add(t);
        // The decoy: a FieldRVA row pointing outside the image (raw table: dnlib ignores the row because the
        // field lacks HasFieldRVA). Its field's type is an interface nested in a compiled type, whose name
        // offset lies outside #Strings.
        var tbl = rel.TablesStream;
        for (uint r = 1; r <= tbl.FieldRVATable.Rows; r++) {
            if (!tbl.TryReadFieldRVARow(r, out var fr) || InImage((RVA)fr.RVA))
                continue;
            var f = rel.ResolveField(fr.Field) ?? throw new Fail($"FieldRVA row {r}: no field #{fr.Field}");
            var t = f.DeclaringType;
            tbl.TryReadTypeDefRow(t.Rid, out var trow);
            bool badName = trow.Name >= rel.StringsStream.StreamLength;
            if (!t.IsInterface || t.HasMethods || t.DeclaringType is null || t.Fields.Count != 1 || !badName)
                throw new Fail($"field #{f.Rid} has FieldRVA {fr.RVA:X8} outside the image, but its type doesn't look like the decoy");
            Console.WriteLine($"decoy: TypeDef #{t.Rid} (interface nested in #{t.DeclaringType.Rid}, name offset {trow.Name:X} outside #Strings), " +
                              $"field #{f.Rid} {Esc(f.Name)} FieldRVA {fr.RVA:X8}");
            remove.Add(t);
        }
        var removedAll = remove.SelectMany(SelfAndNested).ToHashSet();
        foreach (var m in allMethods)
            if (m.RVA != 0 && InOdata(m.RVA) && !removedAll.Contains(m.DeclaringType))
                throw new Fail($"{Esc(m.FullName)} has its body in the obfuscator's section but isn't being removed");
        var kept = allTypes.Where(t => !removedAll.Contains(t)).ToList();
        foreach (var t in kept)
            foreach (var f in t.Fields)
                if (f.RVA != 0 && InOdata(f.RVA))
                    throw new Fail($"kept field {Esc(f.FullName)} has its data in the obfuscator's section");

        // ---- resources: which type each hashed name belongs to (original names, before renaming)
        var scramblerUsers = new HashSet<TypeDef>();
        foreach (var t in kept)
            foreach (var m in t.Methods.Where(m => m.HasBody)) {
                var ins = m.Body.Instructions;
                for (int i = 0; i + 2 < ins.Count; i++)
                    if (ins[i].OpCode.Code == Code.Ldtoken && ins[i].Operand == t && ins[i + 2].OpCode.Code == Code.Newobj && ins[i + 2].Operand == resCtor)
                        scramblerUsers.Add(t);
            }
        var resMap = new List<(EmbeddedResource r, TypeDef t)>();
        foreach (var r in rel.Resources.OfType<EmbeddedResource>()) {
            string name = r.Name;
            int dot = name.LastIndexOf('.');
            if (dot < 0 || !name[(dot + 1)..].All(char.IsAsciiDigit))
                continue;
            string ns = name[..dot], h = name[(dot + 1)..];
            var cands = kept.Where(t => t.DeclaringType is null && t.Namespace == ns && SpicesHash(t.Name + ".resources") == h).ToList();
            // The hash is weak (e.g. "P" and "2I" collide). A form's .resources belongs to a WinForms type, and
            // most forms construct the scrambler with ldtoken of themselves.
            if (cands.Count > 1)
                cands = cands.Where(t => t.BaseType?.Namespace == "System.Windows.Forms").ToList();
            if (cands.Count > 1)
                cands = cands.Where(scramblerUsers.Contains).ToList();
            if (cands.Count != 1) {
                foreach (var t in allTypes.Where(t => SpicesHash(t.Name + ".resources") == h))
                    Console.Error.WriteLine($"  hashes to it: TypeDef #{t.Rid} ns={Esc(t.Namespace)} name={Esc(t.Name)} nested={t.DeclaringType?.Rid} removed={removedAll.Contains(t)}");
                throw new Fail($"resource {Esc(name)}: {cands.Count} types hash to it");
            }
            resMap.Add((r, cands[0]));
        }

        // ---- undo: proxies, then decryptor calls and scrambler constructions everywhere
        foreach (var (m, x) in proxies) {
            var body = x.Body;
            foreach (var i in body.Instructions)
                if (i.Operand is Parameter p)
                    i.Operand = m.Parameters[p.Index];
            m.Body = body;
        }
        int nStr = 0, nRes = 0;
        foreach (var t in kept)
            foreach (var m in t.Methods.Where(m => m.HasBody))
                foreach (var i in m.Body.Instructions) {
                    if (i.OpCode.Code == Code.Call && i.Operand is MethodDef d && strings.TryGetValue(d, out var s)) {
                        i.OpCode = OpCodes.Ldstr;
                        i.Operand = s;
                        nStr++;
                    }
                    else if (i.OpCode.Code == Code.Newobj && i.Operand == resCtor) {
                        i.Operand = rmCtor;
                        nRes++;
                    }
                }
        Console.WriteLine($"decryptor calls -> ldstr: {nStr}; scrambler constructions -> ResourceManager: {nRes}");

        // ---- nothing kept may still reach what is removed
        bool Gone(object o) => o switch {
            TypeDef td => removedAll.Contains(td),
            IMemberDef md => md.DeclaringType is not null && removedAll.Contains(md.DeclaringType),
            MemberRef mr => mr.Class is TypeDef ctd && removedAll.Contains(ctd),
            _ => false,
        };
        var shapes = new Dictionary<uint, Shape>();
        foreach (var t in kept)
            foreach (var m in t.Methods.Where(m => m.HasBody)) {
                foreach (var i in m.Body.Instructions)
                    if (Gone(i.Operand))
                        throw new Fail($"{Esc(m.FullName)} still references {Esc(i.Operand.ToString())}");
                foreach (var eh in m.Body.ExceptionHandlers)
                    if (Gone(eh.CatchType))
                        throw new Fail($"{Esc(m.FullName)}: catch type is removed");
                shapes[m.Rid] = ShapeOf(m.Body);
            }
        int nCa = 0;
        void StripCAs(IHasCustomAttribute owner) {
            var cas = owner.CustomAttributes;
            for (int k = cas.Count - 1; k >= 0; k--)
                if (cas[k].Constructor?.DeclaringType is TypeDef ctd && removedAll.Contains(ctd)) {
                    Console.WriteLine($"  custom attribute removed: {Esc(ctd.FullName)} on {Esc(owner.ToString())}");
                    cas.RemoveAt(k);
                    nCa++;
                }
        }
        StripCAs(rel.Assembly);
        StripCAs(rel);
        foreach (var t in kept) {
            StripCAs(t);
            foreach (var m in t.Methods) {
                StripCAs(m);
                foreach (var p in m.ParamDefs)
                    StripCAs(p);
            }
            foreach (var f in t.Fields)
                StripCAs(f);
        }
        foreach (var t in remove) {
            Console.WriteLine($"  removed TypeDef #{t.Rid} {Esc(t.FullName)}: {t.Methods.Count} methods, {t.Fields.Count} fields");
            if (t.DeclaringType is not null)
                t.DeclaringType.NestedTypes.Remove(t);
            else
                rel.Types.Remove(t);
        }
        Console.WriteLine($"removed {remove.Count} types, {nCa} custom attributes");

        // ---- names from the de4dot build (pairs computed by verify_reference.py)
        using var doc = JsonDocument.Parse(File.ReadAllText(pairsPath));
        IEnumerable<(uint o, uint d)> Pairs(string table) =>
            doc.RootElement.GetProperty(table).EnumerateArray().Select(p => ((uint)p[0].GetInt32(), (uint)p[1].GetInt32()));
        var named = new HashSet<object>();
        int nParams = 0;
        foreach (var (o, d) in Pairs("TypeDef")) {
            var to = rel.ResolveTypeDef(o);
            if (removedAll.Contains(to))
                continue;
            var td = de4.ResolveTypeDef(d);
            to.Namespace = td.Namespace;
            to.Name = td.Name;
            named.Add(to);
        }
        foreach (var (o, d) in Pairs("MethodDef")) {
            var mo = rel.ResolveMethod(o);
            if (removedAll.Contains(mo.DeclaringType))
                continue;
            var md = de4.ResolveMethod(d);
            mo.Name = md.Name;
            named.Add(mo);
            var added = false;
            foreach (var pd in md.ParamDefs) {
                var po = mo.ParamDefs.FirstOrDefault(x => x.Sequence == pd.Sequence);
                if (po is not null) {
                    if (UTF8String.IsNullOrEmpty(po.Name))
                        po.Name = pd.Name;
                }
                else if (!UTF8String.IsNullOrEmpty(pd.Name)) {
                    if (pd.Attributes != 0)
                        throw new Fail($"{Esc(md.FullName)} parameter {pd.Sequence}: de4dot has flags {pd.Attributes} where the release has no row");
                    mo.ParamDefs.Add(new ParamDefUser(pd.Name, pd.Sequence, pd.Attributes));
                    added = true;
                    nParams++;
                }
            }
            if (added) {
                var sorted = mo.ParamDefs.OrderBy(x => x.Sequence).ToList();
                mo.ParamDefs.Clear();
                foreach (var p in sorted)
                    mo.ParamDefs.Add(p);
            }
        }
        foreach (var (o, d) in Pairs("Field")) {
            var fo = rel.ResolveField(o);
            if (removedAll.Contains(fo.DeclaringType))
                continue;
            fo.Name = de4.ResolveField(d).Name;
            named.Add(fo);
        }
        var unnamed = kept.Where(t => !named.Contains(t)).Select(t => "TypeDef " + Esc(t.FullName))
            .Concat(kept.SelectMany(t => t.Methods).Where(m => !named.Contains(m)).Select(m => "MethodDef " + Esc(m.FullName)))
            .Concat(kept.SelectMany(t => t.Fields).Where(f => !named.Contains(f)).Select(f => "Field " + Esc(f.FullName))).ToList();
        if (unnamed.Count > 0)
            throw new Fail($"{unnamed.Count} kept definitions have no de4dot partner, e.g. {unnamed[0]}");
        Console.WriteLine($"names: {named.Count} definitions from the de4dot build, {nParams} parameter names added");

        foreach (var (r, t) in resMap) {
            var newName = (UTF8String.IsNullOrEmpty(t.Namespace) ? "" : t.Namespace + ".") + t.Name + ".resources";
            Console.WriteLine($"  resource {Esc(r.Name)} -> {Esc(newName)}");
            r.Name = newName;
        }

        // ---- write: native code, data and FieldRVAs in place; bodies back at their old address when they fit
        var opts = new NativeModuleWriterOptions(rel, optimizeImageSize: true) { KeepExtraPEData = true, KeepWin32Resources = true };
        opts.MetadataOptions.Flags |= MetadataFlags.KeepOldMaxStack | MetadataFlags.PreserveTypeDefRids
                                      | MetadataFlags.PreserveFieldRids | MetadataFlags.PreserveMethodRids;
        Directory.CreateDirectory(Path.GetDirectoryName(Path.GetFullPath(outPath)));
        rel.NativeWrite(outPath, opts);

        // ---- self-check: reread and compare every kept body's shape, and the row counts
        var outMod = ModuleDefMD.Load(outPath, copt);
        var ts = outMod.TablesStream;
        if (ts.TypeDefTable.Rows != kept.Count || ts.MethodTable.Rows != kept.Sum(t => t.Methods.Count)
            || ts.FieldTable.Rows != kept.Sum(t => t.Fields.Count) || !ts.MethodPtrTable.IsEmpty || !ts.FieldPtrTable.IsEmpty)
            throw new Fail($"row counts: TypeDef {ts.TypeDefTable.Rows}, MethodDef {ts.MethodTable.Rows}, Field {ts.FieldTable.Rows}, MethodPtr {ts.MethodPtrTable.Rows}");
        int bad = 0;
        foreach (var (rid, shape) in shapes) {
            var m = outMod.ResolveMethod(rid);
            if (!m.HasBody || ShapeOf(m.Body) != shape) {
                if (bad++ < 10)
                    Console.Error.WriteLine($"  changed by writing: #{rid} {Esc(m.FullName)}");
            }
        }
        if (bad > 0)
            throw new Fail($"{bad} method bodies differ after writing");
        Console.WriteLine($"wrote {outPath}: TypeDef {ts.TypeDefTable.Rows}, MethodDef {ts.MethodTable.Rows}, Field {ts.FieldTable.Rows}, " +
                          $"Param {ts.ParamTable.Rows}; {shapes.Count} IL bodies reread unchanged");
    }
}
