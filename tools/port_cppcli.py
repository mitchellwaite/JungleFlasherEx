"""Port src/ from Managed Extensions for C++ (/clr:oldSyntax) to C++/CLI (/clr): the syntax only, keeping what
the program does (docs/STATUS.md, phase 2; tools/compare_builds.py is the proof).

Run on the MC++ sources (the commit before the port), it gives the ported ones: the rules below, then the
hand fixes (FIXES), each checked for how many times it applies. The rules rewrite code only (comments, string
and character literals are masked first and never changed):
  S"..."                        "..."            (a narrow literal converts to String^ with ldstr, as S"" did)
  __gc class                    ref class
  __try_cast<T*>                safe_cast<T^>
  __typeof(T)                   T::typeid
  T* name[]  /  T*[]            array<T^>^ name  /  array<T^>^    (managed arrays of handles; [,] rank 2)
  new T*[n]                     gcnew array<T^>(n)
  T*                            T^               (T a managed reference type: System::, Microsoft::, the forms)
  new T(...)                    gcnew T(...)     (T managed)
  the designer's Dispose(bool)  ~Form()          (C++/CLI reserves Dispose; the compiler writes Dispose(bool))
  x->Item[i]                    x->default[i]    (the default indexed property)
  DialogResult::, MouseButtons::  System::Windows::Forms::...   (a form's properties of those names hide the enums)
  answer = MessageBox::Show     answer = (int)MessageBox::Show  (a managed enum doesn't convert to int)
  ->GetValue(...) == 0, ->SetToolTip(c, 0)   nullptr           (a null handle is nullptr in C++/CLI)
  s == "x", s != "x"            (Object^)s == (Object^)"x"      (MC++ compared String* by reference; C++/CLI's
                                                                 == on String^ compares the text)
The rest the compiler finds, and FIXES has: WndProc's override (virtual, override, Message%), the finalizer
(!T), the other nulls written 0. VS 2010 rejects a 0 for a typed handle (C2440, C2446) and boxes one passed as
an Object^ (C4965, which the project makes an error).

The files are Windows-1252 with mixed CRLF and LF line endings: they are read and written as bytes
(latin-1, which maps every byte to itself), and nothing outside the rewritten tokens changes.

Usage: port_cppcli.py <file>...     (rewrites in place; prints a count per rule)
"""
import collections
import re
import sys

# Managed reference types the sources name without a namespace (with `using namespace`), and the source's own.
SHORT_MANAGED = {
    'String', 'Object', 'Exception', 'RegistryKey', 'SaveFileDialog', 'OpenFileDialog', 'FolderBrowserDialog',
    'IConvertible', 'DataGridColumnStyle', 'DataGridTableStyle', 'DataGridTextBoxColumn', 'DataRow', 'Form',
    'Form1', 'Common_Barcode', 'DataBaseView', 'DumpFile', 'FixSerial', 'FreeKey', 'Job_history', 'KeyCR',
    'ProjectName', 'Welcome', 'WorkingFolder', 'SingleInstanceMutex',
}
# Managed value types: a pointer to one is a tracking reference (T%), written by hand.
VALUE_TYPES = {'Message'}

QUAL = r'(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*'

# The hand fixes, per file, in the text as the rules leave it: (old, new, how many times old occurs).
FIXES = {
    'Form1.h': [
        # WndProc overrides Control::WndProc(Message%): in C++/CLI an override says so (without `override` a method
        # with a base's signature is a new slot, C4485), and a pointer to a value type is a tracking reference.
        ('\t\tvoid WndProc(System::Windows::Forms::Message* m)',
         '\t\tvirtual void WndProc(System::Windows::Forms::Message% m) override', 1),
        ('switch (m->Msg)', 'switch (m.Msg)', 1),
        ('if (m->WParam == IntPtr(', 'if (m.WParam == IntPtr(', 2),
        ('ReadInt32(m->LParam, 4)', 'ReadInt32(m.LParam, 4)', 2),
        # Null handles written 0.
        ('->ToInt32(0)', '->ToInt32(nullptr)', 6),
        ('Convert::ToString(gcnew String(usbDeviceList[sel].portName)));   // a String*, as JungleFlasher passes it',
         'Convert::ToString(gcnew String(usbDeviceList[sel].portName)));   // a String^, as JungleFlasher passes it', 1),
    ],
    'FreeKey.h': [
        # In C++/CLI a narrow literal and an S"" literal are one: both are the ldstr of the text.
        ('"HL-DT-STDVD-ROM GDR3120L0058"; // a native literal, unlike the others',
         '"HL-DT-STDVD-ROM GDR3120L0058"; // in MC++ a native literal, unlike the others', 1),
    ],
    'Form1.cpp': [
        # MC++'s destructor compiled to Finalize; in C++/CLI ~T is Dispose and !T the finalizer.
        ('\t// A named mutex: ResolveEmbeddedAssembly is true when another instance holds it. The destructor compiles to '
         'Finalize,\n\t// and the compiler adds __dtor (the reference\'s ConfirmExit: GC::SuppressFinalize, then Finalize).\n',
         '\t// A named mutex: ResolveEmbeddedAssembly is true when another instance holds it. Its finalizer releases it (the\n'
         '\t// reference\'s Finalize: in MC++ it was the destructor, which compiled to Finalize, and the compiler added __dtor,\n'
         '\t// the reference\'s ConfirmExit: GC::SuppressFinalize, then Finalize).\n', 1),
        ('\t\t~SingleInstanceMutex()', '\t\t!SingleInstanceMutex()', 1),
        ('\t\t\tcatch (Exception^ e)\n\t\t\t{\n\t\t\t\te = 0;', '\t\t\tcatch (Exception^ e)\n\t\t\t{\n\t\t\t\te = nullptr;', 1),
    ],
}


def rank(n):
    return '' if n == 1 else ', %d' % n


def top_commas(s):
    depth, n = 0, 0
    for c in s:
        depth += c in '(['
        depth -= c in ')]'
        n += c == ',' and depth == 0
    return n


def is_managed(name):
    last = name.split('::')[-1]
    if last in VALUE_TYPES:
        return False
    if name.startswith(('System::', 'Microsoft::', 'JungleFlasher::')):
        return True
    return name in SHORT_MANAGED


def mask(text):
    """The text with comments and the contents of string and character literals replaced by spaces
    (the quotes kept), the same length, so that a match's offsets are the original's."""
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            for k in range(i, j):
                if out[k] not in '\r\n':
                    out[k] = ' '
            i = j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] not in '\r\n':
                    out[k] = ' '
            i = j
        elif c == '"' or c == "'":
            j = i + 1
            while j < n and text[j] != c:
                if text[j] == '\\':
                    j += 1
                j += 1
            for k in range(i + 1, min(j, n)):
                out[k] = ' '
            i = j + 1
        else:
            i += 1
    return ''.join(out)


DISPOSE = re.compile(
    r'void Dispose\(Boolean disposing\)(\r?\n)(\s*)\{\r?\n'
    r'\s*if \(disposing && components\)\r?\n\s*\{\r?\n'
    r'\s*components->Dispose\(\);\r?\n\s*\}\r?\n'
    r'\s*__super::Dispose\(disposing\);\r?\n(\s*)\}')


def class_name_before(text, pos):
    m = None
    for m in re.finditer(r'\b(?:__gc|ref) class (\w+)', text[:pos]):
        pass
    return m.group(1)


def port(text, counts):
    # The designer's Dispose(bool), as the VS 2010 designer writes it for C++/CLI: a destructor. The compiler
    # makes it Dispose(bool), which calls it and then Form::Dispose(true) in a finally.
    def dispose(m):
        counts['Dispose -> ~Form'] += 1
        nl, ind, ind2 = m.group(1), m.group(2), m.group(3)
        name = class_name_before(text, m.start())
        return ('~%s()%s%s{%s%s\tif (components)%s%s\t{%s%s\t\tdelete components;%s%s\t}%s%s}'
                % (name, nl, ind, nl, ind, nl, ind, nl, ind, nl, ind, nl, ind2))
    text = DISPOSE.sub(dispose, text)

    rules = [
        ('S"" -> ""', re.compile(r'(?<![\w"\'])S(?=")'), lambda m: ''),
        ('__gc class -> ref class', re.compile(r'\b__gc(\s+)class\b'), lambda m: 'ref' + m.group(1) + 'class'),
        ('__try_cast -> safe_cast', re.compile(r'\b__try_cast\b'), lambda m: 'safe_cast'),
        ('__typeof(T) -> T::typeid', re.compile(r'\b__typeof\s*\(\s*(' + QUAL + r')\s*\)'),
         lambda m: m.group(1) + '::typeid'),
        # Managed arrays: a declaration T* name[] (T* name[,]: rank 2), a type T*[], an allocation new T*[n].
        ('T* x[] -> array<T^>^ x', re.compile(r'\b(' + QUAL + r')\s*\*\s*(\w+)\s*\[((?:\s*,)*)\s*\]'),
         lambda m: 'array<%s^%s>^ %s' % (m.group(1), rank(m.group(3).count(',') + 1), m.group(2))
         if is_managed(m.group(1)) else None),
        ('new T*[n] -> gcnew array<T^>(n)', re.compile(r'\bnew\s+(' + QUAL + r')\s*\*\s*\[([^\]]+)\]'),
         lambda m: 'gcnew array<%s^%s>(%s)' % (m.group(1), rank(top_commas(m.group(2)) + 1), m.group(2))
         if is_managed(m.group(1)) else None),
        ('T*[] -> array<T^>^', re.compile(r'\b(' + QUAL + r')\s*\*\s*\[\s*\]'),
         lambda m: 'array<%s^>^' % m.group(1) if is_managed(m.group(1)) else None),
        # Handles. The designer's spacing (`Label *  label1;`) keeps its blanks after the ^.
        ('T* -> T^', re.compile(r'\b(' + QUAL + r')(\s*)\*(?![*=/])'),
         lambda m: m.group(1) + '^' if is_managed(m.group(1)) else None),
        # A default indexed property is `default` in C++/CLI (`row->Item[0]` was MC++'s spelling).
        ('->Item[ -> ->default[', re.compile(r'->(\s*)Item(?=\s*\[)'), lambda m: '->' + m.group(1) + 'default'),
        # In a form, DialogResult and MouseButtons name the form's own properties before the enums.
        ('enum -> System::Windows::Forms::enum', re.compile(r'(?<![\w:])(DialogResult|MouseButtons)(?=::)'),
         lambda m: 'System::Windows::Forms::' + m.group(1)),
        # A managed enum doesn't convert to int implicitly in C++/CLI. The sources keep MessageBox::Show's result
        # in a local `answer`, an int (unsigned in two methods): the cast keeps it an int.
        ('answer = (int)MessageBox::Show', re.compile(r'\banswer(\s*)=(\s*)MessageBox::Show\('),
         lambda m: 'answer%s=%s(int)MessageBox::Show(' % (m.group(1), m.group(2))),
        ('answer == (int)DialogResult', re.compile(r'\banswer(\s*)([=!]=)(\s*)System::Windows::Forms::DialogResult::'),
         lambda m: 'answer%s%s%s(int)System::Windows::Forms::DialogResult::' % m.groups()),
        # Null handles written 0 where the parameter or operand is an Object^ (C4965 boxes the 0) or a String^.
        ('GetValue(...) == nullptr', re.compile(r'(->GetValue\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\s*[=!]=\s*)0\b'),
         lambda m: m.group(1) + 'nullptr'),
        ('SetToolTip(c, nullptr)', re.compile(r'(->SetToolTip\([^,()]+,\s*)0(?=\))'), lambda m: m.group(1) + 'nullptr'),
        # MC++ compared two String* by reference; C++/CLI's == and != on String^ call String::op_Equality and
        # op_Inequality, which compare the text. The sources' 17 comparisons of a String with a literal (a control's
        # Text, currentJobName) stay comparisons by reference, as JungleFlasher made them: through Object^, the
        # same IL (ldstr, beq/bne.un). Whether the author meant the text is a question for a modification.
        ('a == "x" -> (Object^)a == (Object^)"x"',
         re.compile(r'(?<![\w>])((?:\w+->)*\w+)(\s*)(==|!=)(\s*)("(?:[^"\\]|\\.)*")'),
         lambda m: '(Object^)%s%s%s%s(Object^)%s' % m.groups()),
        ('new T( -> gcnew T(', re.compile(r'\bnew(\s+)(' + QUAL + r')(?=\s*\()'),
         lambda m: 'gcnew' + m.group(1) + m.group(2) if is_managed(m.group(2)) else None),
    ]
    for label, rx, fn in rules:
        masked = mask(text)
        edits = []
        for m in rx.finditer(masked):
            # Apply the function to the original text's span (same offsets), so literals inside it keep their bytes.
            orig = rx.match(text, m.start()) if label != 'S"" -> ""' else m
            if orig is None or orig.end() != m.end():
                orig = m
            r = fn(orig)
            if r is not None:
                edits.append((m.start(), m.end(), r))
        for s, e, r in reversed(edits):
            text = text[:s] + r + text[e:]
        counts[label] += len(edits)
    return text


def apply_fixes(name, text, counts):
    """The hand fixes of one file (FIXES), after the rules. A '\\n' in a fix matches either line ending and keeps
    the one found. Each fix must match exactly as many times as it says."""
    for old, new, count in FIXES.get(name, []):
        parts = old.split('\n')
        rx = re.compile('(\r?\n)'.join(re.escape(p) for p in parts))
        found = len(rx.findall(text))
        if found != count:
            sys.exit('%s: fix %r matches %d times, not %d' % (name, old[:70], found, count))
        text = rx.sub(lambda m: new.replace('\n', m.group(1) if len(parts) > 1 else '\r\n'), text)
        counts['hand fixes'] += count
    return text


def main():
    total = collections.Counter()
    for path in sys.argv[1:]:
        data = open(path, 'rb').read()
        text = data.decode('latin-1')
        counts = collections.Counter()
        new = port(text, counts)
        new = apply_fixes(path.replace('\\', '/').split('/')[-1], new, counts)
        if new != text:
            open(path, 'wb').write(new.encode('latin-1'))
        print('%-24s %s' % (path.replace('\\', '/').split('/')[-1],
                            ', '.join('%s: %d' % kv for kv in sorted(counts.items()) if kv[1])))
        total.update(counts)
    print('total: ' + ', '.join('%s: %d' % kv for kv in sorted(total.items())))


if __name__ == '__main__':
    main()
