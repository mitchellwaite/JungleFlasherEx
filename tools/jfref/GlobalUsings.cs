// dnlib's sources import both System.Threading and dnlib.Threading; since .NET 9 both have a `Lock`.
// An alias wins over namespace imports, so dnlib's own type is used everywhere.
global using Lock = dnlib.Threading.Lock;
