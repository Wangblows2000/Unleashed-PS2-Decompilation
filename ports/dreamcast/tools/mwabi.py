#!/usr/bin/env python3
"""Rewrite a decomp C++ file so GCC (SH-4) reproduces the Metrowerks (mwccps2) polymorphic-class ABI.
usage: mwabi.py IN.cpp OUT.cpp [-DNAME=V ...]

MWCC ABI (verified against SLUS vtables, e.g. 0x0084A130: word0 RTTI, word1 0, slots from +8):
  * a polymorphic root class stores its vptr at the position of its first virtual declaration;
  * vptr points at the vtable start; slot N is at vptr + 8 + 4*N (declaration order; overrides keep the base slot).
GCC puts the vptr at offset 0 and slot N at vptr + 4*N, so the file is rewritten:
  1. `virtual` (and `= 0`) removed -> classes are non-polymorphic for GCC;
  2. `void* __mwvp;` inserted at the first virtual declaration of each root polymorphic class;
  3. per virtual method a non-virtual dispatcher `__mw_<name>` calling slot 2+N with `this` first;
  4. unqualified virtual call sites `p->f(...)` renamed to `p->__mw_f(...)` (one token; nesting-safe).
Constructions of rewritten classes whose MWCC constructor would have stored a vtable are reported
(`NEEDS_VTABLE`) because GCC no longer emits that store."""
import sys, re
import clang.cindex as ci
ci.Config.set_library_file('/usr/lib/llvm-19/lib/libclang-19.so')
K = ci.CursorKind

def main():
    src, dst, defs = sys.argv[1], sys.argv[2], [a for a in sys.argv[3:] if not a.startswith('--vtables=')]
    vt = {}
    for a in sys.argv[3:]:
        if a.startswith('--vtables='):
            for l in open(a[10:]).read().splitlines()[1:]:
                k, v = l.split(',')
                if v != 'CONFLICT': vt[k] = int(v, 16)
    text = open(src, encoding='utf-8', errors='replace').read()
    raw = text.encode('utf-8')
    args = ['-x', 'c++', '-std=gnu++11', '--target=mipsel-unknown-elf', '-fsyntax-only', '-w', '-Wno-error=address-of-temporary',
            '-I' + __import__('os').path.join(__import__('os').path.dirname(__file__), '..', '..', '..', 'include')] + defs
    tu = ci.Index.create().parse(src, args=args, unsaved_files=[(src, text)])
    errs = [d for d in tu.diagnostics if d.severity >= ci.Diagnostic.Error]
    if errs:
        print('mwabi: parse errors:', errs[0].spelling, file=sys.stderr); sys.exit(2)
    edits = []      # (byte_start, byte_end, replacement)
    classes = {}    # usr -> info
    def in_file(c): return c.location.file and c.location.file.name == src
    def methods(c): return [m for m in c.get_children() if m.kind in (K.CXX_METHOD, K.DESTRUCTOR) and m.is_virtual_method()]
    def bases(c): return [b.type.get_declaration() for b in c.get_children() if b.kind == K.CXX_BASE_SPECIFIER]
    def sig(m): return (m.spelling, m.type.spelling) if m.kind != K.DESTRUCTOR else ('~', '')
    def info(c):
        c = c.get_definition() or c
        u = c.get_usr()
        if u in classes: return classes[u]
        poly_base = None
        for b in bases(c):
            bi = info(b)
            if bi['slots'] is not None: poly_base = bi; break
        slots = list(poly_base['slots']) if poly_base else []
        own = methods(c)
        for m in own:
            if sig(m) not in slots: slots.append(sig(m))
        pb = None
        for b in bases(c):
            if info(b)['slots'] is not None: pb = b; break
        d = {'cursor': c, 'slots': slots if (own or poly_base) else None, 'root': bool(own) and not poly_base,
             'vproot': None}
        if d['slots'] is not None:
            d['vproot'] = c.type.spelling if d['root'] else info(pb)['vproot']
        d['vp'] = 'this->__mwvp' if d['root'] or not d['vproot'] else f"this->{d['vproot']}::__mwvp"
        classes[u] = d
        return d
    tokens_cache = {}
    def tokens(c): return list(c.get_tokens())
    for c in tu.cursor.walk_preorder():
        if c.kind in (K.CLASS_DECL, K.STRUCT_DECL) and c.is_definition() and in_file(c):
            d = info(c)
            if d['slots'] is None: continue
            own = methods(c)
            if d['root']:
                first = own[0].extent.start.offset
                edits.append((first, first, 'void* __mwvp; '))
            disp = []
            for m in own:
                for t in m.get_tokens():
                    if t.spelling == 'virtual': edits.append((t.extent.start.offset, t.extent.end.offset, '')); break
                toks = list(m.get_tokens())
                for i in range(len(toks) - 1):
                    if toks[i].spelling == '=' and toks[i + 1].spelling == '0' and m.is_pure_virtual_method():
                        edits.append((toks[i].extent.start.offset, toks[i + 1].extent.end.offset, ''))
                if m.kind == K.DESTRUCTOR: continue
                n = d['slots'].index(sig(m))
                rt = m.result_type.spelling
                ps = [a.type.spelling for a in m.get_arguments()]
                params = ', '.join(f'{p} __a{i}' for i, p in enumerate(ps))
                fty = f'{rt} (*)(void*{"".join(", " + p for p in ps)})'
                call = f'(({fty})__f)((void*)this{"".join(f", __a{i}" for i in range(len(ps)))})'
                chk = (f'void *__f = ((void**){d["vp"]})[{2 + n}]; '
                       f'if (!__f) dc_mw_null_slot(this, (const void*){d["vp"]}, {n}, "{m.spelling}"); ')
                disp.append(f'{rt} __mw_{m.spelling}({params}) {{ {chk}return {call}; }} ')
            end = c.extent.end.offset - 1  # before '}'
            while raw[end:end + 1] != b'}': end -= 1
            edits.append((end, end, ' ' + ''.join(disp)))
    # MWCC constructors/destructors store the class's own vtable (after base construction / at destructor
    # entry). GCC no longer does, so emit the store with the original address (tools/mw_vtables.py).
    for c in tu.cursor.walk_preorder():
        if c.kind in (K.CONSTRUCTOR, K.DESTRUCTOR) and c.is_definition() and in_file(c):
            cls = c.semantic_parent; d = info(cls)
            if d['slots'] is None: continue
            name = cls.spelling; key = f'__vt__{len(name)}{name}'
            if key not in vt:
                print(f'mwabi: NO_VTABLE_ADDR {key} at {src}:{c.location.line}', file=sys.stderr); continue
            body = [ch for ch in c.get_children() if ch.kind == K.COMPOUND_STMT]
            if not body: continue
            b = body[0].extent.start.offset + 1
            edits.append((b, b, f' {d["vp"]} = (void*)0x{vt[key]:08X}u; '))
    for c in tu.cursor.walk_preorder():
        if not in_file(c): continue
        if c.kind == K.CALL_EXPR and c.referenced is not None and c.referenced.kind == K.CXX_METHOD and c.referenced.is_virtual_method():
            ch = list(c.get_children())
            if not ch or ch[0].kind != K.MEMBER_REF_EXPR: continue
            toks = list(ch[0].get_tokens())
            if any(t.spelling == '::' for t in toks): continue   # qualified: non-virtual call in MWCC too
            name = [t for t in toks if t.spelling == c.referenced.spelling][-1]
            edits.append((name.extent.start.offset, name.extent.end.offset, '__mw_' + name.spelling))
        if c.kind == K.CALL_EXPR and c.referenced is not None and c.referenced.kind == K.CONSTRUCTOR:
            p = c.referenced.semantic_parent
            if p is not None and info(p)['slots'] is not None:
                print(f'mwabi: NEEDS_VTABLE {p.spelling} at {src}:{c.location.line}', file=sys.stderr)
    out = bytearray(raw)
    for s, e, r in sorted(set(edits), key=lambda x: (x[0], x[1]), reverse=True):
        out[s:e] = r.encode()
    if b'dc_mw_null_slot(this' in out:   # slot dispatchers report empty slots (dc_mips_rt.c)
        out[0:0] = b'extern "C" void dc_mw_null_slot(const void *, const void *, int, const char *);\n'
    open(dst, 'wb').write(bytes(out))

main()
