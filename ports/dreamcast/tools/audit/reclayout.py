#!/usr/bin/env python3
"""MW record-layout rules the GCC text needs besides tail padding (docs/ABI_AUDIT.md section 14; measured by
tools/audit/recdiff.py and tests/audit/recdiff/probe_classes.cpp).
reclayout(txt) -> (txt, n):
  * `#pragma pack(push, N)` / `#pragma pack(pop)` and record-level `__attribute__((packed))` are IGNORED by mwccps2: its
    layout, alignment and code are the same with and without them (PK1/PK2: natural layout; a packed record embedded in
    another one moves the following fields, PK7/PK8). The plain `#pragma pack(N)` / `#pragma pack()` form and member-level
    `__attribute__((packed))` are honoured by both compilers (PA, PB, PK4/PK5) and stay. The ignored forms are blanked
    (line numbers kept) unless the packing is invisible: every record it covers is a struct of known-size fields whose
    offsets and size are the same packed and natural, and is used only through pointers. Then only alignof differs, GCC's
    lower alignment just makes its accesses unaligned-safe (MW itself emits ldl/ldr for those, from the u8* the pointer
    comes from), and the text stays. Linked today: the 16 Squirrel glue units (H6Pk {s64}, U {int; u64 packed}) all keep it.
  * a record whose only fields are zero-length arrays (`struct Sb { char x[0x0]; };`) is 1 byte in MW, 0 in GCC; it
    gets a `char __mw_z;` (at offset 0, size 1).
  * `long double`: MW 8 bytes 8-aligned, GCC SH-4 8 bytes (same double format) 4-aligned -> f64 (the gamelink W64 typedef)
    or an 8-aligned double without common.h.
  * enums declared under `#pragma enumsalwaysint off` take MW's smallest type (1 byte for {0, 1}); GCC ignores the
    pragma -> `__attribute__((__packed__))` on those enums (smallest type, same rule). MW rejects packed on an enum, and
    wchar_t is not a type under the project's mwccps2 flags, so neither can reach GCC from a matched decomp unit.
All are no-ops for text without these constructs."""
import re

RL_STRIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
RL_PRAGMA = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+pack[ \t]*\([ \t]*(?:push|pop)\b[^\n]*', re.M)   # push / pop forms only
RL_PACKED = re.compile(r'__attribute__\s*\(\(\s*(?:__packed__|packed)\s*\)\)')
RL_BODY = re.compile(r'\b(?:struct|union|class)\b[^;{}()]*\{([^{}]*)\}')
RL_ZFIELD = re.compile(r'^\s*[A-Za-z_][\w:]*(?:\s+[A-Za-z_][\w:]*)*[\s*]*\b\w+\s*\[\s*0(?:x0*)?\s*\]\s*$')
RL_LDBL = re.compile(r'\blong\s+double\b')   # MW: 8 bytes, 8-aligned; GCC SH-4: 8 bytes, 4-aligned
RL_EAI = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+enumsalwaysint[ \t]+(on|off|reset)\b', re.M)   # MW: off = smallest-type enums
RL_ENUM = re.compile(r'\benum\b[^;{}()]*\{[^{}]*\}')
RL_REC = re.compile(r'\b(struct|class|union)\s+(\w+)\s*(:[^;{}()]*)?\{([^{}]*)\}')   # named record definitions (no parens in the head)
RL_PUSH = re.compile(r'\bpush\s*,\s*(\d+)\s*\)')
RL_FTYPES = {**dict.fromkeys(('char', 'signed char', 'unsigned char', 'u8', 's8', 'bool'), 1),
             **dict.fromkeys(('short', 'short int', 'signed short', 'unsigned short', 'unsigned short int', 'u16', 's16'), 2),
             **dict.fromkeys(('int', 'signed', 'signed int', 'unsigned', 'unsigned int', 'u32', 's32', 'f32', 'float'), 4),
             **dict.fromkeys(('u64', 's64', 'f64', 'double'), 8)}   # GCC text after W64 / long64: every 64-bit type is 8-aligned
RL_FIELD = re.compile(r'^\s*((?:const\s+|volatile\s+)*[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*?)\s*(\**)\s*\b(\w+)\s*((?:\[\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\]\s*)*)$')


def rl_layout(fields, pack):
    """[(size, align, member_packed)] -> (offsets, size) with fields aligned to min(align, pack) (pack None: natural)"""
    off = 0; al = 1; offs = []
    for sz, a, mp in fields:
        fa = 1 if mp else a
        if pack: fa = min(fa, pack)
        off = -(-off // fa) * fa; offs.append(off); off += sz; al = max(al, fa)
    return offs, -(-off // al) * al


def rl_invisible(clean, m, pack):
    """RL_REC match m: packing (pack N) leaves its offsets and size unchanged and the type is only used through pointers"""
    if m.group(1) == 'union' or m.group(3): return False
    fields = []
    for part in m.group(4).split(';')[:-1]:
        if not part.strip(): continue
        mp = bool(RL_PACKED.search(part)); f = RL_FIELD.match(RL_PACKED.sub(' ', part))
        if not f or re.search(r'\b(?:static|typedef|public|private|protected)\b', part): return False
        if f.group(2): sz = 4
        else:
            sz = RL_FTYPES.get(' '.join(re.sub(r'\b(?:const|volatile)\b', ' ', f.group(1)).split()))
            if sz is None: return False
        a = sz
        for d in re.findall(r'\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]', f.group(4)): sz *= int(d, 0)
        fields.append((sz, a, mp))
    if not fields or rl_layout(fields, None) != rl_layout(fields, pack): return False
    for u in re.finditer(r'\b' + m.group(2) + r'\b', clean):
        if m.start() <= u.start() < m.end(): continue
        if re.match(r'\s*\*', clean[u.end():]): continue   # pointer use
        if re.search(r'\b(?:struct|class)\s*$', clean[:u.start()]) and re.match(r'\s*;', clean[u.end():]): continue   # forward declaration
        return False
    return True


def reclayout(txt):
    """MW layout rules besides tail padding: ignored pack pragmas / record-level packed, 1-byte zero-size records,
    8-aligned long double, enumsalwaysint off enums."""
    clean = RL_STRIP.sub(lambda m: ' ' * len(m.group(0)), txt)
    edits = []   # (start, end, replacement)
    recs = list(RL_REC.finditer(clean))
    stack = []   # pack(push[, N]) ... pack(pop) regions: kept when the packing is invisible for every record inside
    for m in RL_PRAGMA.finditer(clean):
        if 'push' in m.group(0): stack.append(m); continue
        if not stack: edits.append((m.start(), m.end(), '')); continue
        p = stack.pop(); n = RL_PUSH.search(p.group(0))
        inside = [r for r in recs if p.end() <= r.start() < m.start()]
        if n and inside and all(rl_invisible(clean, r, int(n.group(1))) for r in inside): continue
        edits += [(p.start(), p.end(), ''), (m.start(), m.end(), '')]
    edits += [(p.start(), p.end(), '') for p in stack]
    for m in RL_PACKED.finditer(clean):
        # record level only: directly after a body's `}` or right after the struct / class / union keyword
        pre = clean[max(0, m.start() - 40):m.start()].rstrip()
        if pre.endswith('}'):
            r = [r for r in recs if r.end() == len(clean[:m.start()].rstrip())]
            if r and rl_invisible(clean, r[0], 1): continue
            edits.append((m.start(), m.end(), ''))
        elif re.search(r'\b(?:struct|class|union)$', pre): edits.append((m.start(), m.end(), ''))
    for m in RL_BODY.finditer(clean):
        parts = [p for p in m.group(1).split(';')]
        fields = [p for p in parts[:-1]]
        if fields and not parts[-1].strip() and all(RL_ZFIELD.match(p) for p in fields) and not re.search(r'\b(?:public|private|protected|static|typedef)\b', m.group(1)):
            edits.append((m.end(1), m.end(1), ' char __mw_z; '))
    for m in RL_LDBL.finditer(clean):
        w64 = re.search(r'#\s*include\s*[<"]common\.h[">]', txt)   # f64 = the 8-aligned double typedef (gamelink W64)
        edits.append((m.start(), m.end(), 'f64' if w64 else 'double __attribute__((__aligned__(8)))'))
    off = []; st = None   # `#pragma enumsalwaysint off` regions: enums get GCC's packed (smallest type), as MW does
    for m in RL_EAI.finditer(clean):
        if m.group(1) == 'off' and st is None: st = m.end()
        elif m.group(1) != 'off' and st is not None: off.append((st, m.start())); st = None
    if st is not None: off.append((st, len(clean)))
    if off:
        for m in RL_ENUM.finditer(clean):
            if any(a <= m.start() < b for a, b in off): edits.append((m.end(), m.end(), ' __attribute__((__packed__))'))
    if not edits: return txt, 0
    out = []; last = 0
    for s, e, r in sorted(edits):
        if s < last: continue
        out.append(txt[last:s]); out.append(r); last = e
    out.append(txt[last:])
    return ''.join(out), len(edits)
