#!/usr/bin/env python3
"""Rewrite a decomp C++ file so GCC (SH-4) reproduces the Metrowerks (mwccps2) polymorphic-class ABI.
usage: mwabi.py IN.cpp OUT.cpp [-DNAME=V ...]

MWCC ABI (verified against SLUS vtables, e.g. 0x0084A130: word0 RTTI, word1 0, slots from +8):
  * a polymorphic root class stores its vptr at the position of its first virtual declaration;
  * vptr points at the vtable start; slot N is at vptr + 8 + 4*N (declaration order; overrides keep the base slot);
  * with several polymorphic bases the further bases' vtables are embedded after the primary base's slots and before
    the class's new slots (info(): words / size).
GCC puts the vptr at offset 0 and slot N at vptr + 4*N, so the file is rewritten:
  1. `virtual` (and `= 0`) removed -> classes are non-polymorphic for GCC;
  2. `void* __mwvp;` inserted at the first virtual declaration of each root polymorphic class;
  3. per virtual method a non-virtual dispatcher `__mw_<name>` calling slot 2+N with `this` first;
  4. unqualified virtual call sites `p->f(...)` renamed to `p->__mw_f(...)` (one token; nesting-safe).
Constructions of rewritten classes whose MWCC constructor would have stored a vtable are reported
(`NEEDS_VTABLE`) because GCC no longer emits that store."""
import os, struct, sys, re
import clang.cindex as ci
ci.Config.set_library_file('/usr/lib/llvm-19/lib/libclang-19.so')
K = ci.CursorKind

# MWCC pointer-to-member-function ABI: 12 bytes {s32 this delta, s32 vtable offset (<0: non-virtual), u32 function or
# vptr offset}, called through __ptmf_scall (0x0053A030). GCC's is 8 bytes {pfn, delta}, which changes the layout of
# every class holding a pmf and makes pmf values written by GCC code unreadable by retained MIPS code (and vice
# versa). Every declarator written as `R (C::*x)(A...)` becomes `__mwpmf<R (C::*)(A...)> x`: same 12-byte layout,
# converted from GCC pmf constants (`&C::f`, non-virtual after rewrite 1 -> {delta, -1, f}), called via `o->*p`
# with the original __ptmf_scall semantics (delta added to this, then direct or vtable call).
PMF_PRELUDE = r'''extern "C" void *mips_resolve(unsigned int);
template<class S> struct __mwpmf;
template<class R, class... A> struct __mwpmf_bound {
    void *s; unsigned t;
    R operator()(A... a) const { return ((R (*)(void *, A...))mips_resolve(t))(s, a...); }
};
#define __MWPMF_BODY(Q) \
    int d, v; unsigned f; \
    __mwpmf() = default; \
    __mwpmf(R (C::*p)(A...) Q) { struct G { unsigned p; int a; } g; __builtin_memcpy(&g, &p, sizeof g); \
        if (!g.p) { d = 0; v = 0; f = 0; } else { d = g.a; v = -1; f = g.p; } } \
    explicit operator bool() const { return (d | v | f) != 0; } \
    friend bool operator==(const __mwpmf &x, const __mwpmf &y) { return x.d == y.d && x.v == y.v && x.f == y.f; } \
    friend bool operator!=(const __mwpmf &x, const __mwpmf &y) { return !(x == y); } \
    template<class O> friend __mwpmf_bound<R, A...> operator->*(O *o, const __mwpmf &p) { \
        char *s = (char *)(void *)(C *)o + p.d; \
        return {s, p.v < 0 ? p.f : *(unsigned *)(*(unsigned *)(s + p.f) + p.v)}; }
template<class R, class C, class... A> struct __mwpmf<R (C::*)(A...)> { __MWPMF_BODY() };
template<class R, class C, class... A> struct __mwpmf<R (C::*)(A...) const> { __MWPMF_BODY(const) };
#undef __MWPMF_BODY
'''
QUALS = {'static', 'extern', 'const', 'volatile', 'typedef', 'inline', 'mutable', 'register'}

# `delete p` with a template-dependent operand: MWCC dispatches through the destructor slot (flag 1) when T is
# polymorphic. Expression SFINAE picks the class's __mw_dtor (emitted with the slot dispatchers) when present.
DEL_PRELUDE = r'''template<class T> inline auto __mw_del_i(T *p, int) -> decltype(p->__mw_dtor(1), void()) { if (p) p->__mw_dtor(1); }
template<class T> inline void __mw_del_i(T *p, long) { delete p; }
template<class T> inline void __mw_delete(T *p) { __mw_del_i(p, 0); }
'''

def pmf_pass(tu, raw, in_file, edits, src):
    TK = ci.TypeKind
    def elem(t):
        dims = ''
        while t.kind in (TK.CONSTANTARRAY, TK.INCOMPLETEARRAY, TK.DEPENDENTSIZEDARRAY):
            dims += f'[{t.element_count}]' if t.kind == TK.CONSTANTARRAY else '[]'; t = t.element_type
        return t, dims
    def is_pmf(t):
        c = t.get_canonical()
        return c.kind == TK.MEMBERPOINTER and c.get_pointee().get_canonical().kind in (TK.FUNCTIONPROTO, TK.FUNCTIONNOPROTO)
    for c in tu.cursor.walk_preorder():
        if not in_file(c): continue
        if c.kind in (K.VAR_DECL, K.FIELD_DECL, K.PARM_DECL, K.TYPEDEF_DECL):
            t = c.underlying_typedef_type if c.kind == K.TYPEDEF_DECL else c.type
            et, dims = elem(t)
            toks = list(c.get_tokens())
            sp = [x.spelling for x in toks]
            # only declarators written here (`R (C::*x)(...)`), not uses of a pmf typedef
            star = next((i for i in range(len(sp) - 1) if sp[i] == '::' and sp[i + 1] == '*'), None)
            if star is None or not is_pmf(et): continue
            j = star
            while j > 0 and sp[j] != '(': j -= 1
            if j == 0: continue
            k = j; depth = 0                     # end of the declarator parens
            while k < len(sp):
                depth += sp[k] == '('; depth -= sp[k] == ')'
                if depth == 0: break
                k += 1
            k += 1                               # parameter list
            if k >= len(sp) or sp[k] != '(': continue
            depth = 0
            while k < len(sp):
                depth += sp[k] == '('; depth -= sp[k] == ')'
                if depth == 0: break
                k += 1
            while k + 1 < len(sp) and sp[k + 1] in ('const', 'volatile'): k += 1
            b = 0
            while b < j and sp[b] in QUALS: b += 1
            keep = ' '.join(sp[:b])
            name = c.spelling if c.kind != K.PARM_DECL or c.spelling else ''
            rep = f'__mwpmf<{et.spelling}> {name}{dims}'
            if keep: edits.append((toks[0].extent.start.offset, toks[b].extent.start.offset, keep + ' '))
            edits.append((toks[b].extent.start.offset, toks[k].extent.end.offset, rep))
            if c.kind == K.VAR_DECL and c.storage_class == ci.StorageClass.STATIC or (c.kind == K.VAR_DECL and c.semantic_parent.kind == K.TRANSLATION_UNIT):
                if any(ch.kind != K.TYPE_REF for ch in c.get_children()):
                    print(f'mwabi: STATIC_PMF_INIT {c.spelling} at {src}:{c.location.line} (dynamic init: GCC .ctors are stripped)', file=sys.stderr)
        elif c.kind == K.UNARY_OPERATOR:     # &C::vf of a (formerly) virtual method -> its slot dispatcher
            ch = list(c.get_children())
            if len(ch) == 1 and ch[0].kind == K.DECL_REF_EXPR and ch[0].referenced is not None \
                    and ch[0].referenced.kind == K.CXX_METHOD and ch[0].referenced.is_virtual_method():
                nt = [x for x in ch[0].get_tokens() if x.spelling == ch[0].referenced.spelling]
                if nt: edits.append((nt[-1].extent.start.offset, nt[-1].extent.end.offset, '__mw_' + nt[-1].spelling))
        elif c.kind == K.BINARY_OPERATOR:    # `x.*p` -> `(&(x))->*p` (.* cannot be overloaded)
            ch = list(c.get_children())
            if len(ch) != 2: continue
            op = [x for x in c.get_tokens() if x.extent.start.offset >= ch[0].extent.end.offset and x.extent.end.offset <= ch[1].extent.start.offset]
            if op and op[0].spelling == '.*':
                edits.append((ch[0].extent.start.offset, ch[0].extent.start.offset, '(&('))
                edits.append((op[0].extent.start.offset, op[0].extent.end.offset, '))->*'))

def rtti_name(va):
    """class name in the MW RTTI record of the original vtable at va (word 0 -> {name string, ...}), non-alphanumeric
    runs as `_` (`boost::detail::sp_counted_impl_p<Message::MsgHitGrindPath>` -> the decomp spelling), or None"""
    r = slus_word(va); p = slus_word(r) if r is not None else None
    if p is None or not 0x00600000 <= p < 0x009A6980: return None
    o = p - 0x000D0000 + 0x200; b = _SLUS[0][o:o + 256].split(b'\0')[0]
    if not b or any(x < 0x20 or x > 0x7E for x in b): return None
    return re.sub(r'[^0-9A-Za-z]+', '_', b.decode()).strip('_')

_SLUS = []
def slus_word(a):
    """word at original address a of SLUS_218.46 (main ELF image), None outside it / without the file"""
    if not _SLUS:
        p = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'orig', 'SLUS_218.46')
        _SLUS.append(open(p, 'rb').read() if os.path.exists(p) else b'')
    o = a - 0x000D0000 + 0x200
    return struct.unpack_from('<I', _SLUS[0], o)[0] if a >= 0x000D0000 and o + 4 <= len(_SLUS[0]) else None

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
    def vt_of(c):
        """original vtable of the class this declaration stands for, or None. The mw_vtables row of its name (or of a
        `CC_` stand-in's name) counts only when the original's RTTI names that class: the name of a decomp class is
        per unit (`V` is CVector in one unit and another class elsewhere: 18 false layout reports without this)."""
        n = c.spelling
        for nm in (n, n[3:] if n.startswith('CC_') else None):
            if not nm or f'__vt__{len(nm)}{nm}' not in vt: continue
            va = vt[f'__vt__{len(nm)}{nm}']
            if re.fullmatch(r'C_([0-9A-F]{8})', nm) and int(nm[2:], 16) == va: return va
            if rtti_name(va) == re.sub(r'[^0-9A-Za-z]+', '_', nm).strip('_'): return va
        return None
    real_cache = {}; vt_addrs = sorted(set(vt.values()))
    def vt_real(va):
        """original vtable at va -> (words through the last non-zero slot, words incl. trailing zero slots, embedded
        header words) or None. Slots: code pointers (main text, overlay regions) or 0 (pure virtual); an embedded
        header is {the same RTTI, negative offset}."""
        if va in real_cache: return real_cache[va]
        r0 = slus_word(va); out = None
        nxt = min((x for x in vt_addrs if x > va), default=1 << 32)   # the next known vtable starts there at the latest
        if r0 is not None and 0x006FF200 <= r0 < 0x009A6980:
            i = 2; last = 2; heads = set()
            while va + 4 * i < nxt:
                w = slus_word(va + 4 * i)
                if w is None: break
                a = slus_word(va + 4 * i + 4)
                if w == r0 and a is not None and a >= 0xFFFFF000 and not a & 3: heads.add(i); i += 2; last = i; continue
                if w == 0: i += 1; continue
                if (0x000D0000 <= w < 0x006FF200 or 0x0077C000 <= w < 0x0077D600 or 0x0083A000 <= w < 0x00849AF0   # code + islands
                        or 0x008CEA00 <= w < 0x009A6980): i += 1; last = i; continue                                # overlays
                break
            out = (last, i, heads)
        real_cache[va] = out
        return out
    def info(c):
        c = c.get_definition() or c
        u = c.get_usr()
        if u in classes: return classes[u]
        poly_base = None
        for b in bases(c):
            bi = info(b)
            if bi['slots'] is not None: poly_base = bi; break
        slots = list(poly_base['slots']) if poly_base else []
        # words[i] = vtable word of slot i; size = vtable words. MWCC lays a vtable out as: the primary base's whole
        # vtable (or {rtti, 0}), then one embedded vtable {rtti, -offset, slots...} per further polymorphic base, then
        # the class's new virtuals. So new slots of (and below) a multiple-inheritance class sit after the embedded
        # vtables, not at 2+N (SLUS 0x00850DE0 CGameObject3D: 10 slots, {rtti, -0x20, thunk}, 4 new slots; 0x0084A2D0).
        words = list(poly_base['words']) if poly_base else []
        size = poly_base['size'] if poly_base else 2
        # emb: every embedded vtable of this class's vtable = (base path from this class to the subobject whose vptr
        # MWCC's constructors / destructors store, word index of {rtti, -offset, slots...}). The primary base's
        # embedded vtables stay at their words (its whole vtable is the prefix); a further polymorphic base B adds its
        # own at the current size, followed by B's embedded ones (TResult: CMessageActor at word 12 = 0x8546D0+0x30).
        pb = None; emb = []; blocks = []   # blocks: (base, first word, declared words) of each polymorphic base
        for b in bases(c):
            if info(b)['slots'] is None: continue
            if pb is None: pb = b; emb += [([b] + ch, k) for ch, k in info(b)['emb']]; blocks.append((b, 0, info(b)['size']))
            else:
                emb += [([b], size)] + [([b] + ch, size + k) for ch, k in info(b)['emb']]
                blocks.append((b, size, info(b)['size']))
                size += info(b)['size']
        own = methods(c)
        for m in own:
            if sig(m) not in slots: slots.append(sig(m)); words.append(size); size += 1
        d = {'cursor': c, 'slots': slots if (own or poly_base) else None, 'root': bool(own) and not poly_base,
             'vproot': None, 'words': words, 'size': size, 'emb': emb, 'blocks': blocks}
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
                chk = (f'void *__f = ((void**){d["vp"]})[{d["words"][n]}]; '
                       f'if (!__f) dc_mw_null_slot(this, (const void*){d["vp"]}, {n}, "{m.spelling}"); ')
                disp.append(f'{rt} __mw_{m.spelling}({params}) {{ {chk}return {call}; }} ')
            if ('~', '') in d['slots']:   # slot call for `delete` / explicit dtor in templates (__mw_delete below)
                n = d['slots'].index(('~', ''))
                disp.append(f'void __mw_dtor(int __fl) {{ void *__f = ((void**){d["vp"]})[{d["words"][n]}]; '
                            f'if (!__f) dc_mw_null_slot(this, (const void*){d["vp"]}, {n}, "~"); '
                            f'((void *(*)(void *, int))__f)((void *)this, __fl); }} ')
            end = c.extent.end.offset - 1  # before '}'
            while raw[end:end + 1] != b'}': end -= 1
            edits.append((end, end, ' ' + ''.join(disp)))
    # MWCC constructors/destructors store the class's own vtable (after base construction / at destructor
    # entry): the primary vptr and, under multiple inheritance, the vptr of every further polymorphic base subobject
    # (its embedded vtable at VT + 4k: TResult 0x33AF70 `sw 0x854700,0x48(s1)`; MAutoSave 0x481CB8 0x85A740 @+0x34).
    # GCC no longer does, so emit the stores with the original addresses (tools/mw_vtables.py). Each embedded vtable is
    # checked in the original image: word k = the class's RTTI word, word k+1 = -(subobject offset) < 0. A stand-in
    # base declaring fewer virtuals than the real class shifts k: that store is not emitted and reported.
    # Redeclared classes: every decomp unit declares its own copy of each class (stand-ins such as CC_CMessageActor for
    # CMessageActor, often with fewer virtuals than the original: TResult / MAutoSave declare 1, CMessageActor 0x84AF40
    # has dtor + 4). A matched unit still computes the original offsets for every use it makes (MW compiled the same
    # declarations to the original code, and mwabi reproduces MW's layout rules), so a short declaration is harmless
    # where the unit does not use the shifted words; a non-matching unit or a layout-rule error is not. Check every use
    # (call, delete, explicit destructor) against the original vtable of the class it stands for (identity: mw_vtables
    # row of its name or of a `CC_` stand-in's name, confirmed by the original's RTTI name): the word must be a slot of
    # that vtable (not past its end, not on an embedded {rtti, -offset} header) and must not lie after a declared block
    # whose size differs from the original's (a short base shifts every later word: TResult::w0 is word 15 as declared,
    # 19 in 0x8546D0). Otherwise VTABLE_LAYOUT_MISMATCH: gamelink fails the unit -> bin2asm (the original code). Layouts
    # that differ from the original are listed (VTABLE_LAYOUT_DECL, audit only).
    trust_cache = {}
    def layout_decl(c):
        """-> (first declared word that departs from the original, reason) of class c, or (inf, '') (audit listing)"""
        c = c.get_definition() or c
        u = c.get_usr()
        if u in trust_cache: return trust_cache[u]
        trust_cache[u] = (1 << 30, '')   # recursion guard
        d = info(c); T = (1 << 30, '')
        if d['slots'] is None: return T
        va = vt_of(c); rc = vt_real(va) if va is not None else None
        for i, (b, k, sz) in enumerate(d['blocks']):
            tb = layout_decl(b)
            if tb[0] < sz: T = min(T, (k + tb[0], tb[1]))
            if rc is not None and i > 0 and k not in rc[2]:
                T = min(T, (k, f'no embedded vtable of {b.spelling} at word {k} of 0x{va:08X}'))
            vb = vt_of(b); rb = vt_real(vb) if vb is not None else None
            if rb is not None and not rb[0] <= sz <= rb[1]:
                T = min(T, (k + min(sz, rb[0]), f'base {b.spelling} declares {sz} vtable words, original 0x{vb:08X} has {rb[0]}'
                                                   + (f'-{rb[1]}' if rb[1] != rb[0] else '')))
        if rc is not None and d['size'] > rc[1]:
            T = min(T, (rc[1], f'{c.spelling} declares {d["size"]} vtable words, original 0x{va:08X} has {rc[1]}'))
        trust_cache[u] = T
        return T
    def check_word(cls, w, use, where):
        va = vt_of(cls); rc = vt_real(va) if va is not None else None
        t = layout_decl(cls)
        if rc is not None and (w >= rc[1] or w in rc[2] or w - 1 in rc[2]):
            what = (f'past the end of the original 0x{va:08X} ({rc[0]}{"" if rc[0] == rc[1] else "-" + str(rc[1])} words)'
                    if w >= rc[1] else f'an embedded vtable header of the original 0x{va:08X}')
        elif w >= t[0]: what = f'shifted (words {t[0]}+ untrusted: {t[1]})'
        else: return
        print(f'mwabi: VTABLE_LAYOUT_MISMATCH {cls.spelling} word {w} ({use}) at {where}: {what}', file=sys.stderr)
    for c in tu.cursor.walk_preorder():   # audit listing: every declared layout that departs from the original
        if c.kind in (K.CLASS_DECL, K.STRUCT_DECL) and c.is_definition() and in_file(c) and info(c)['slots'] is not None:
            t = layout_decl(c)
            if t[0] < info(c)['size']:
                print(f'mwabi: VTABLE_LAYOUT_DECL {c.spelling} words {t[0]}-{info(c)["size"]} untrusted at {src}:{c.location.line}: {t[1]}', file=sys.stderr)
    def vt_stores(cls, d, va, where, what):
        out = [f'{d["vp"]} = (void*)0x{va:08X}u; ']
        for ch, k in d['emb']:
            e = 'this'
            for b in ch: e = f'(({b.type.spelling}*){e})'
            vp = info(ch[-1])['vp']
            out_vp = vp.replace('this->', f'{e}->', 1)
            r0, adj = slus_word(va), slus_word(va + 4 * k + 4)
            if slus_word(va + 4 * k) != r0 or r0 is None or not (adj is not None and adj >= 0xFFFFF000 and not adj & 3):
                print(f'mwabi: MI_VTABLE_MISMATCH {cls.spelling} base {ch[-1].type.spelling} word {k} of 0x{va:08X} '
                      f'({what}) at {where}: original words {slus_word(va + 4 * k)} {adj} are no embedded vtable', file=sys.stderr)
                continue
            out.append(f'{out_vp} = (void*)0x{va + 4 * k:08X}u; ')
            print(f'mwabi: MI_VPTR {cls.spelling} base {ch[-1].type.spelling} 0x{va + 4 * k:08X} adj -0x{(-adj) & 0xFFFFFFFF:X} ({what}) at {where}', file=sys.stderr)
        return ''.join(out)
    for c in tu.cursor.walk_preorder():
        if c.kind in (K.CONSTRUCTOR, K.DESTRUCTOR) and c.is_definition() and in_file(c):
            cls = c.semantic_parent; d = info(cls)
            if d['slots'] is None: continue
            name = cls.spelling; key = f'__vt__{len(name)}{name}'
            what = 'constructor' if c.kind == K.CONSTRUCTOR else 'destructor'
            if key not in vt:
                print(f'mwabi: NO_VTABLE_ADDR {key} ({what}) at {src}:{c.location.line}', file=sys.stderr); continue
            body = [ch for ch in c.get_children() if ch.kind == K.COMPOUND_STMT]
            if not body: continue
            b = body[0].extent.start.offset + 1
            edits.append((b, b, ' ' + vt_stores(cls, d, vt[key], f'{src}:{c.location.line}', what)))
    for c in tu.cursor.walk_preorder():
        if not in_file(c): continue
        if c.kind == K.CALL_EXPR and c.referenced is not None and c.referenced.kind == K.CXX_METHOD and c.referenced.is_virtual_method():
            ch = list(c.get_children())
            if not ch or ch[0].kind != K.MEMBER_REF_EXPR: continue
            toks = list(ch[0].get_tokens())
            if any(t.spelling == '::' for t in toks): continue   # qualified: non-virtual call in MWCC too
            name = [t for t in toks if t.spelling == c.referenced.spelling][-1]
            edits.append((name.extent.start.offset, name.extent.end.offset, '__mw_' + name.spelling))
            dc = c.referenced.semantic_parent; dd = info(dc)
            if dd['slots'] is not None and sig(c.referenced) in dd['slots']:
                check_word(dc, dd['words'][dd['slots'].index(sig(c.referenced))], f'call {c.referenced.spelling}', f'{src}:{c.location.line}')
    # Implicit constructors: a (formerly) polymorphic class without a user-declared constructor, default-constructed here
    # (`new X()`, `X x;`, `new X[n]`, or as a base / member of such a construction or of a constructor defined here).
    # MWCC's implicit constructor stores the class's vtable; after rewrite 1 the class is a plain struct, so GCC left
    # __mwvp unset (`new X()` value-initialises it to 0). Give each such class a default constructor with the store
    # (CSoundSq in t107_func_0035FAF0: vptr 0 at its Squirrel release hook -> null+8 call; build-ovl integration11).
    implicit = {}   # usr -> class cursor
    complete = set()   # usrs also default-constructed as a complete object (not only as a base subobject)
    def user_ctor(cls): return any(ch.kind == K.CONSTRUCTOR for ch in cls.get_children())
    def sub_records(cls, tagged=False):   # bases and member objects (arrays included) default-constructed by cls's constructors
        for b in bases(cls): yield (b, True) if tagged else b
        for f in cls.get_children():
            if f.kind != K.FIELD_DECL: continue
            t = f.type.get_canonical()
            while t.kind == ci.TypeKind.CONSTANTARRAY: t = t.element_type.get_canonical()
            if t.kind == ci.TypeKind.RECORD: yield (t.get_declaration(), False) if tagged else t.get_declaration()
    def default_ok(cls):    # cls() is definable: no reference member, every base/member has a default constructor
        cls = cls.get_definition() or cls
        if any(f.kind == K.FIELD_DECL and f.type.get_canonical().kind in
               (ci.TypeKind.LVALUEREFERENCE, ci.TypeKind.RVALUEREFERENCE) for f in cls.get_children()): return False
        for r in sub_records(cls):
            r = r.get_definition() or r
            if user_ctor(r):
                if not any(ch.kind == K.CONSTRUCTOR and ch.is_default_constructor() for ch in r.get_children()): return False
            elif not default_ok(r): return False
        return True
    def want(cls, whole=True):   # whole: constructed as a complete object here (else only as a base subobject)
        if cls is None: return
        cls = cls.get_definition() or cls
        if not cls.is_definition() or not in_file(cls) or user_ctor(cls): return
        if whole: complete.add(cls.get_usr())
        if cls.get_usr() in implicit: return
        if info(cls)['slots'] is None:
            for r, isb in sub_records(cls, True): want(r, not isb)   # a plain struct can still hold polymorphic members
            return
        if not default_ok(cls): return   # no default construction possible (only copied: __mwvp comes with the copy)
        implicit[cls.get_usr()] = cls
        for r, isb in sub_records(cls, True): want(r, not isb)
    for c in tu.cursor.walk_preorder():
        if not in_file(c): continue
        if c.kind == K.CALL_EXPR and c.referenced is not None and c.referenced.kind == K.CONSTRUCTOR \
                and c.referenced.is_default_constructor():
            want(c.referenced.semantic_parent)
        if c.kind == K.CONSTRUCTOR and c.is_definition():
            for r, isb in sub_records(c.semantic_parent, True): want(r, not isb)
    for u, cls in sorted(implicit.items()):
        d = info(cls); name = cls.spelling; key = f'__vt__{len(name)}{name}'
        if not name or key not in vt:   # only ever a base subobject here: the derived constructor stores its own vptr
            what = 'implicit constructor' if u in complete else 'implicit base constructor'
            print(f'mwabi: NO_VTABLE_ADDR {key} ({what}) at {src}:{cls.location.line}', file=sys.stderr); continue
        end = cls.extent.end.offset - 1
        while raw[end:end + 1] != b'}': end -= 1
        edits.append((end, end, f' public: {name}() {{ {vt_stores(cls, d, vt[key], f"{src}:{cls.location.line}", "implicit constructor")}}} '))
        print(f'mwabi: IMPLICIT_CTOR {name} 0x{vt[key]:08X} at {src}:{cls.location.line}', file=sys.stderr)
    # `delete p` where p's class has a (formerly) virtual destructor: MWCC calls the destructor's vtable slot with
    # flag 1 (deleting: destroys the DYNAMIC type and frees through the game operator delete). GCC would call the
    # static type's D1 non-virtually after rewrite 1, so the expression becomes that slot call.
    for c in tu.cursor.walk_preorder():
        if not in_file(c) or c.kind != K.CXX_DELETE_EXPR: continue
        toks = [t.spelling for t in c.get_tokens()]
        if len(toks) > 1 and toks[1] == '[': continue          # delete[]: not polymorphic in MWCC either
        ch = list(c.get_children())
        if not ch: continue
        pt = ch[0].type.get_canonical().get_pointee()
        decl = pt.get_declaration()
        if decl is None or decl.kind not in (K.CLASS_DECL, K.STRUCT_DECL):
            # dependent operand (delete inside a template): resolved per instantiation by __mw_delete, which uses the
            # class's __mw_dtor slot call when it has one and a plain delete otherwise
            if pt.kind == ci.TypeKind.UNEXPOSED or (decl is not None and decl.kind == K.TEMPLATE_TYPE_PARAMETER):
                e = raw[ch[0].extent.start.offset:ch[0].extent.end.offset].decode()
                edits.append((c.extent.start.offset, c.extent.end.offset, f'__mw_delete({e})'))
            continue
        d = info(decl)
        if not d['slots'] or ('~', '') not in d['slots']: continue
        n = d['slots'].index(('~', ''))
        check_word(decl, d['words'][n], 'delete', f'{src}:{c.location.line}')
        e = raw[ch[0].extent.start.offset:ch[0].extent.end.offset].decode()
        edits.append((c.extent.start.offset, c.extent.end.offset,
                      f'({{ auto __dp = ({e}); if (__dp) {{ void *__f = ((void **)__dp->__mwvp)[{d["words"][n]}]; '
                      f'if (!__f) dc_mw_null_slot(__dp, __dp->__mwvp, {n}, "~"); '
                      f'((void *(*)(void *, int))__f)((void *)__dp, 1); }} }})'))
    # explicit `p->~T()` / `o.~T()` of a (formerly) virtual destructor: MWCC calls the slot with flag -1 (destroy only;
    # verified at 0x0050A108 `addiu $a1, $zero, -1` before the slot jalr)
    for c in tu.cursor.walk_preorder():
        if not in_file(c) or c.kind != K.CALL_EXPR or c.referenced is None or c.referenced.kind != K.DESTRUCTOR: continue
        ch = list(c.get_children())
        if not ch or ch[0].kind != K.MEMBER_REF_EXPR: continue
        mtoks = [t.spelling for t in ch[0].get_tokens()]
        if any(t == '::' for t in mtoks): continue                  # qualified: non-virtual in MWCC too
        d = info(c.referenced.semantic_parent)
        if not d['slots'] or ('~', '') not in d['slots']: continue
        n = d['slots'].index(('~', ''))
        check_word(c.referenced.semantic_parent, d['words'][n], 'explicit destructor', f'{src}:{c.location.line}')
        base = list(ch[0].get_children())
        if not base: continue
        bt = raw[base[0].extent.start.offset:base[0].extent.end.offset].decode()
        arrow = '->' in mtoks
        obj = f'({bt})' if arrow else f'(&({bt}))'
        edits.append((c.extent.start.offset, c.extent.end.offset,
                      f'({{ auto __dp = {obj}; void *__f = ((void **)__dp->__mwvp)[{d["words"][n]}]; '
                      f'if (!__f) dc_mw_null_slot(__dp, __dp->__mwvp, {n}, "~"); '
                      f'((void *(*)(void *, int))__f)((void *)__dp, -1); }})'))
    pmf_pass(tu, raw, in_file, edits, src)
    out = bytearray(raw)
    for s, e, r in sorted(set(edits), key=lambda x: (x[0], x[1]), reverse=True):
        out[s:e] = r.encode()
    if any(r.startswith('__mwpmf<') for _, _, r in edits): out[0:0] = PMF_PRELUDE.encode()   # after offset edits
    if any(r.startswith('__mw_delete(') for _, _, r in edits): out[0:0] = DEL_PRELUDE.encode()
    if b'dc_mw_null_slot(' in out and b'void dc_mw_null_slot' not in out:   # slot dispatchers report empty slots (dc_mips_rt.c)
        out[0:0] = b'extern "C" void dc_mw_null_slot(const void *, const void *, int, const char *);\n'
    open(dst, 'wb').write(bytes(out))

main()
