#!/usr/bin/env python3
"""Ahead-of-time translation of a PS2 IOP module (IRX: relocatable MIPS-I ELF) into C for the Dreamcast SH-4.
usage: irx2c.py IN.IRX OUT.c PREFIX [--check]

The original IOP code is retained instruction for instruction; only its environment is native (see iop_rt.h):
  * The module image (text+data+bss, original bytes) is a C array `PREFIX_img`; B (its address minus PREFIX_lo, the
    leading code bytes that are only translated, never read, and not stored) replaces the IOP load address. HI16 relocations become `(imm << 16) + B` (valid for any B, also when one lui feeds several
    LO16 users); R_MIPS_32 words are rebased once by PREFIX_relocate(). Pointers are host pointers.
  * Each function becomes `u32 F(a0, a1, a2, a3, sp)`; GPRs are C locals, the MIPS stack is real memory
    (per IOP thread), stack arguments are read at the caller's sp + 0x10 as on the IOP (o32).
    v1 travels in the global iop_v1. Callee-saved registers need no preservation (C locals).
  * Branch delay slots run after the condition is evaluated and before the jump, as on MIPS.
  * MIPS-I load delay slots: a use of a load's target in the next instruction is reported (none expected).
  * Calls to import stubs (`module_ordinal`) call IMP_module_ordinal() in the platform layer.
  * gcache: image data words whose every access is an exact lw/sw (no index, no sub-word access) and that no
    writable object can contain are also C variables G_<addr>: loads read the variable, stores write it and the
    image (so reads through pointers, e.g. an RPC reply buffer, stay exact). The compiler can keep them in registers
    across the module's byte stores through heap pointers (which may alias the image array, not the variable).
    `irx2c.py IN OUT PREFIX --check` compares the variable with the image word at every load (IRX2C-GMISS lines).
  * jr through a jump table becomes a switch over the table's targets; code pointers handed to imports
    (thread entries, RPC handlers, timer handler) are dispatched by PREFIX_call(addr, ...).
Only code reachable from the entry point, jal targets and relocated code pointers is translated (data embedded
in .text is left alone).
  * Store log (STATUS below; the module is SNDFI.IRX, checked by hash): every store of translated code that may reach
    the status block or the channel table is followed by a mark of its 32-byte group in iop_dm[] (iop_rt.h). The 100 Hz
    status update then visits the marked groups only: the module's loop over 512 channel entries and the copy of the
    block to the EE read 26 KiB (more than the operand cache) for the one or two groups a tick changes. `--check`
    compares both with the full loop / the full block on every copy (IRX2C-DMISS lines). The loops over the 48 notes and
    the 48 voices visit the records in use only, found through the same marks (n_used)."""
import hashlib, struct, sys

# SNDFI.IRX v2.28: the image offsets of the status block (*0x130c8) and the driver state (*0x130c0; both pointers are
# written once, by the module entry), the state reset (`quiet`: hundreds of stores, no blocking import: it logs
# everything once at its return) and the three byte-clear loops / the channel loop of the sound thread 0xa8c8.
STATUS = dict(img='0d50362e4181e029d6ad53ccf6877b8166192f624143191df24945fae2aaa841', s=0x1318C, n=0x3080, g=0x179E0, chan=6024, nchan=512, end=0x179E0 + 20380 + 48 * 48,
              quiet={0xC8F4}, native={0xA900: (0xAB14, 'n_status_clear();'), 0xB61C: (0xB834, 'n_chan_status();'),
                                      0xAB1C: (0xABA0, 'n_notes();'), 0xABA8: (0xAD04, 'n_voices(R29);')},
              # the sequencer's loop over the 48 notes (0xffdc): a free one goes to the loop's end without being read
              skip={0x10024: 'if (!n_any_note()) goto L_106ac;', 0x1004C: 'if (!NOTE_USED(R21)) goto L_10698;'})
# 0x698 (key on) with the tone pointer 0: the game plays ids of the class 0x..a9 (sequences) as tones too; no bank has them, the
# lookup 0x268 returns -1 and leaves the slot as it was, and the key on of a slot that no sound used yet reads the attributes
# of tone 0 (low IOP RAM on the PS2, a TLB miss here: night 0x4E, id 0x41ca9 in slot 4) before it returns -3 for the unset slot.
# The guard returns -1: the caller turns either into -2.
KEYON = 0x698
NATIVE_C = '''
/* Marks of the 32 groups from g (a multiple of 32) on: 0 = none of them stored to. */
static inline u32 dm_line(u32 g) {
    const u32a *m = (const u32a *)(iop_dm + g);
    return m[0] | m[1] | m[2] | m[3] | m[4] | m[5] | m[6] | m[7];
}
/* The sound thread's three clear loops: flag bytes of 256 channels (+11277, 4 apart), 48 and 48 state bytes (+12300..12363: one
 * run). Only the groups stored to since the last clear are read (n_flag[]: marks kept over a copy, n_used()), and only what
 * is set is cleared and marked. The byte beside a flag is another state: byte stores. */
#define FLAG_G (11276u >> 5)
static u8 n_flag[36] __attribute__((aligned(4)));
static __attribute__((noinline)) void n_status_clear(void) {
    for (u32 g = 0; g < sizeof n_flag; g += 4) {
        if (!(*(u32a *)(n_flag + g) | *(u32a *)(iop_dm + FLAG_G + g))) continue;
        for (u32 j = g; j < g + 4; j++) if (n_flag[j] | iop_dm[FLAG_G + j]) {
            u32 o = (FLAG_G + j) * 32u, c = 0;
            n_flag[j] = 0;                      /* before the group is read */
            for (u32 e = o + 32u; o < e; o += 4) {
                u32a *q = (u32a *)(uintptr_t)(DLO + o);
                if (o >= 12300u) { if (o < 12364u && *q) { *q = 0; c = 1; } }
                else if (o >= 11276u && o < 12300u && ((u8 *)q)[1]) { ((u8 *)q)[1] = 0; c = 1; }
            }
            if (c) iop_dm[FLAG_G + j] = 1;
        }
    }
@CHK3@}
/* The sound thread's channel loop: status bytes +6924 / +6925 + 4 k = bytes +2 / +4 of the 28-byte channel entry k, for
 * the entries in marked groups of the channel table and of the status bytes themselves (cleared by an init call). */
static inline void n_chan(u32 k) {
    const u8 *c = (const u8 *)(uintptr_t)(DCHAN + 28u * k); u8 *s = (u8 *)(uintptr_t)(DLO + 6924u + 4u * k);
    u32 a = c[2], b = c[4];
    if (s[0] != a || s[1] != b) { s[0] = (u8)a; s[1] = (u8)b; iop_dm[(6924u + 4u * k) >> 5] = 1; }
}
/* The sound thread's two loops over the 48 notes (44 bytes each, status block +8972) and the 48 voices (48 bytes each, state
 * +20380): both skip a record that is free, and nearly all are. n_note[] / n_voice[] = 1: the record may be in use. Set from
 * the store marks (every store goes through them), cleared by the loops when they find the record free. n_used() runs before
 * the loops and before the marks are cleared (n_chan_status, with the copy right after it, interrupts off). */
#define NOTE(i)  (DLO + 8972u + 44u * (i))          /* +0 state (0 free) */
#define VOICE(i) (DVOICE + 48u * (i))               /* +0 state (0xff free), +40 channel flag */
static u8 n_note[48] __attribute__((aligned(32))), n_voice[48] __attribute__((aligned(16)));
#define NOTE_USED(i) (n_note[i] | iop_dm[(8972u + 44u * (i)) >> 5])      /* or stored to since n_used() */
static inline u32 n_any_note(void) {      /* 0: all 48 free */
    u32 o = 0;
    for (u32 g = 0; g < 48; g += 4) o |= *(u32a *)(n_note + g);
    for (u32 g = 8972u >> 5 & ~3u; g <= (8972u + 47u * 44u) >> 5; g += 4) o |= *(u32a *)(iop_dm + g);
    return o;
}
static __attribute__((noinline)) void n_used(void) {
    for (u32 g = 0; g < sizeof n_flag; g += 4) *(u32a *)(n_flag + g) |= *(u32a *)(iop_dm + FLAG_G + g);
    for (u32 g = 8972u >> 5 & ~3u; g <= (8972u + 47u * 44u) >> 5; g += 4) {
        if (!*(u32a *)(iop_dm + g)) continue;
        for (u32 j = g; j < g + 4; j++) if (iop_dm[j]) {
            u32 i = j * 32u < 8972u ? 0 : (j * 32u - 8972u + 43u) / 44u;
            if (i < 48u && MB(NOTE(i))) n_note[i] = 1;
        }
    }
    const u32 vo = DVOICE - DLO;
    for (u32 g = vo >> 5 & ~3u; g < IOP_DM_N; g += 4) {
        if (!*(u32a *)(iop_dm + g)) continue;
        for (u32 j = g; j < g + 4; j++) if (iop_dm[j]) {
            if (j > (DCHAN + 512u * 28u - 1u - DLO) >> 5) iop_dm[j] = 0;      /* no channel entry in it: nobody else reads it */
            s32 o = (s32)(j * 32u - vo), e = o + 31;
            if (e < 0) continue;
            for (u32 i = o < 0 ? 0 : (u32)o / 48u; i <= (u32)e / 48u && i < 48u; i++) if (MB(VOICE(i)) != 0xFF || MB(VOICE(i) + 40)) n_voice[i] = 1;
        }
    }
@CHK2@}
static __attribute__((noinline)) void n_notes(void) {
    n_used();
    for (u32 g = 0; g < 48; g += 4) {
        if (!*(u32a *)(n_note + g)) continue;
        for (u32 i = g; i < g + 4; i++) if (n_note[i]) {
            const u32 p = NOTE(i), st = MB(p);
            if (!st) { n_note[i] = 0; continue; }
            if (!(st & 1)) SW(p + 12, MW(p + 12) - MW(p + 4));
            const u32 f = DLO + 11277u + 4u * MB(p + 42);
            SB(f, MB(f) | 2);
        }
    }
}
static u8 n_freed;                                          /* a voice ended in this pass: it is still in the pass's counts */
static __attribute__((noinline)) void n_voices(u32 sp) {
    n_used();
    for (u32 g = 0; g < 48; g += 4) {
        if (!*(u32a *)(n_voice + g)) continue;
        for (u32 i = g; i < g + 4; i++) if (n_voice[i]) {
            const u32 p = VOICE(i); u32 c;
            if (MB(p) != 0xFF) {
                if ((c = MB(p + 1)) == 1) SB(p + 1, 2);
                else if (c >= 2 && !IMP_libsd_6(0x500u | i % 24u << 1 | i / 24u, 0, 0, 0, sp)) {
                    F_03688(i, 0, 0, 0, sp); n_freed = 1; n_used();            /* it frees the voice; should it ever take one, the rest of the loop sees it */
                }
                c = DLO + 12316u + MB(p + 44); SB(c, MB(c) + 1);
            } else if (!MB(p + 40)) { n_voice[i] = 0; continue; }
            if ((c = MB(p + 40))) { c = DLO + 11277u + 4u * c; SB(c, MB(c) | 1); }
            if (MB(p) == 3) SB(DLO + 12300u + MB(p + 10), 1);
        }
    }
}
static __attribute__((noinline)) void n_chan_status(void) {
    n_used();
    const u32 co = DCHAN - DLO, g1 = (co + 512u * 28u - 1u) >> 5;
    for (u32 g = co >> 5 & ~31u; g <= g1; g += 32) {
        if (!dm_line(g)) continue;
        for (u32 j = g; j < g + 32; j++) if (iop_dm[j]) {
            iop_dm[j] = 0;
            s32 o = (s32)(j * 32u - co), e = o + 31;
            if (e < 0) continue;
            for (u32 k = o < 0 ? 0 : (u32)o / 28u; k <= (u32)e / 28u && k < 512u; k++) n_chan(k);
        }
    }
    for (u32 j = 6924u >> 5; j <= (6924u + 2047u) >> 5; j++) {
        if (!(j & 3) && !*(u32a *)(iop_dm + j)) { j += 3; continue; }
        if (!iop_dm[j]) continue;
        s32 k0 = ((s32)(j * 32u) - 6924) / 4;
        for (s32 k = k0 < 0 ? 0 : k0; k < k0 + 8 && k < 512; k++) n_chan((u32)k);
    }
@CHK@}
/* Ticks without work (iop_env.c leaves them out). Every state the sound thread's pass F_0a8c8 acts on: queues, key masks, the
 * volume countdown, notes, voices. After a tick: 1 = the next one repeats it (the same flags, no libsd call) as long as the voices in
 * ask[] sound; no request, key, note or new voice is waiting. */
int sndfi_idle(u32 ask[2]) {
    const u32 G = G_130c0;
    if (MB(G + 20) == 0 || MB(G + 5962) != 1 || (s32)MW(G) <= 0) return 0;
    if (MW(B + 0x16c0c) | MH(G + 5934) | MH(G + 5932) | MW(G + 6008) | MW(G + 5976) | MW(G + 5980) | MW(G + 5984) | MW(G + 5988)) return 0;
    if (n_freed) { n_freed = 0; return 0; }
    if (n_any_note()) return 0;
    n_used();
    ask[0] = ask[1] = 0;
    for (u32 g = 0; g < 48; g += 4) {
        if (!*(u32a *)(n_voice + g)) continue;
        for (u32 i = g; i < g + 4; i++) if (n_voice[i]) {
            const u32 p = VOICE(i), c = MB(p + 1);
            if (MB(p) == 0xFF) continue;
            if (c == 1) return 0;                       /* becomes 2 in the next tick */
            if (c >= 2) ask[i / 24u] |= 1u << i % 24u;
        }
    }
    return 1;
}
/* k ticks left out: the timer handler's and the pass's counters. 1 = one of them would have sent the status block (every second one). */
int sndfi_skip(u32 k) {
    const u32 c = MW(G_130c0 + 5996);
    SW(B + 0x1769c, MW(B + 0x1769c) + k);
    SW(G_130c0 + 5996, c + k);
    return k > 1 || (c & 1);
}
/* The SFSV batch of an update (F_0c7e4) without a request in it, none waiting and no event to report: what is left of the call. Returns
 * the reply block, NULL = make the call. */
const void *sndfi_batch0(const void *send) {
    const u32 G = G_130c0;
    if (MW((u32)(uintptr_t)send + 0xA00u) | MW(B + 0x16c0c) | MB(G + 5969) | MB(G + 5970)) return 0;
    SW(B + 0x176a0, 0); SW(B + 0x176a4, 0); SW(B + 0x176a8, 0);
    return (const void *)(uintptr_t)(B + 0x176a0);
}
'''

REG = ['0', 'R1', 'R2', 'R3', 'R4', 'R5', 'R6', 'R7', 'R8', 'R9', 'R10', 'R11', 'R12', 'R13', 'R14', 'R15', 'R16',
       'R17', 'R18', 'R19', 'R20', 'R21', 'R22', 'R23', 'R24', 'R25', 'R26', 'R27', 'R28', 'R29', 'R30', 'R31']

def rd_elf(path):
    b = open(path, 'rb').read()
    shoff, = struct.unpack_from('<I', b, 0x20)
    shnum, shstrndx = struct.unpack_from('<HH', b, 0x30)
    sh = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * 40) for i in range(shnum)]
    st = sh[shstrndx][4]
    nm = lambda o: b[st + o:b.index(0, st + o)].decode()
    secs = {nm(s[0]): s for s in sh}
    phoff, = struct.unpack_from('<I', b, 0x1C)
    phnum, = struct.unpack_from('<H', b, 0x2C)
    memsz = 0
    for i in range(phnum):
        p = struct.unpack_from('<IIIIIIII', b, phoff + i * 32)
        if p[0] == 1: memsz = max(memsz, p[2] + p[5])
    t, d = secs['.text'], secs['.data']
    img = bytearray(max(memsz, d[3] + d[5]))
    img[t[3]:t[3] + t[5]] = b[t[4]:t[4] + t[5]]
    img[d[3]:d[3] + d[5]] = b[d[4]:d[4] + d[5]]
    rel = []
    for rs in ('.rel.text', '.rel.data'):
        if rs in secs:
            s = secs[rs]
            rel += [struct.unpack_from('<II', b, s[4] + i * 8) for i in range(s[5] // 8)]
    entry, = struct.unpack_from('<I', b, 0x18)
    return img, t[3], t[3] + t[5], rel, entry, d[3], d[3] + d[5]

def imports(img, lo, hi):
    names, i = {}, lo
    while i < hi:
        if struct.unpack_from('<I', img, i)[0] == 0x41E00000:
            mod = img[i + 12:i + 20].split(b'\0')[0].decode()
            j = i + 20
            while struct.unpack_from('<I', img, j)[0] == 0x03E00008:
                names[j] = f'IMP_{mod}_{struct.unpack_from("<I", img, j + 4)[0] & 0xFFFF}'
                j += 8
            i = j
        else: i += 4
    return names

def sx16(x): return x - 0x10000 if x & 0x8000 else x

class Ins:
    __slots__ = ('a', 'w', 'op', 'rs', 'rt', 'rd', 'sa', 'fn', 'imm', 'simm', 'tgt')
    def __init__(s, a, w):
        s.a, s.w = a, w
        s.op, s.rs, s.rt, s.rd, s.sa, s.fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
        s.imm = w & 0xFFFF; s.simm = sx16(s.imm); s.tgt = (w & 0x3FFFFFF) << 2

def kind(i):
    """'br' conditional/unconditional branch, 'j', 'jal', 'jr', 'jalr', None"""
    if i.op == 0 and i.fn == 8: return 'jr'
    if i.op == 0 and i.fn == 9: return 'jalr'
    if i.op == 1 and i.rt in (0, 1): return 'br'
    if i.op == 1 and i.rt in (16, 17): return 'bal'
    if i.op in (4, 5, 6, 7): return 'br'
    if i.op == 2: return 'j'
    if i.op == 3: return 'jal'
    return None

def btarget(i): return i.a + 4 + (i.simm << 2)

def srcs(i):
    """registers read by an instruction (for the load-delay check)"""
    op, fn = i.op, i.fn
    if op == 0:
        if fn in (0, 2, 3): return {i.rt}
        if fn in (16, 18): return set()
        if fn in (8, 9, 17, 19): return {i.rs}
        return {i.rs, i.rt}
    if op == 1: return {i.rs}
    if op in (4, 5): return {i.rs, i.rt}
    if op in (6, 7): return {i.rs}
    if op in (2, 3, 15): return set()
    if op >= 40: return {i.rs, i.rt}
    if op in (34, 38): return {i.rs, i.rt}
    return {i.rs}

def is_load(i): return i.op in (32, 33, 34, 35, 36, 37, 38)
def is_store(i): return i.op in (40, 41, 42, 43, 46)
SIZE = {32: 1, 36: 1, 40: 1, 33: 2, 37: 2, 41: 2, 35: 4, 43: 4, 34: 4, 38: 4, 42: 4, 46: 4}

def dst(i):
    """GPR written by a non-control instruction (None: none)"""
    if kind(i) is not None: return None
    if i.op == 0:
        if i.fn in (8, 9, 12, 13, 17, 19, 24, 25, 26, 27) or 0x30 <= i.fn <= 0x36: return None
        return i.rd or None
    if 8 <= i.op <= 15 or is_load(i): return i.rt or None
    return None

class Tr:
    def __init__(s, path, prefix):
        s.img, s.tlo, s.thi, rel, s.entry, s.dlo, s.blo = rd_elf(path)
        s.prefix = prefix
        s.imp = imports(s.img, s.tlo, s.thi)
        s.hi16 = set(); s.r32 = []; s.lo_hi = {}
        pend = []
        s.ptrs = set()            # code addresses formed by HI16/LO16 pairs (function pointers)
        s.drefs = set()           # every address formed by a HI16/LO16 pair (data references, function pointers)
        for off, info in rel:
            t = info & 0xFF
            if t == 5: pend.append(off)
            elif t == 6:
                s.lo_hi[off] = list(pend)
                lo = sx16(struct.unpack_from('<I', s.img, off)[0] & 0xFFFF)
                for h in pend:
                    s.hi16.add(h)
                    v = ((struct.unpack_from('<I', s.img, h)[0] & 0xFFFF) << 16) + lo
                    s.drefs.add(v)
                    if s.tlo <= v < s.thi and v not in s.imp: s.ptrs.add(v)
                pend = []
            elif t == 2: s.r32.append(off)
            elif t in (4, 0): pass
            else: raise SystemExit(f'reloc type {t}')
        s.r32set = set(s.r32)
        s.word = lambda a: struct.unpack_from('<I', s.img, a)[0]
        s.ptrs = {a for a in s.ptrs if s.word(a) != 0x41C00000}     # export table (no IOP importers on DC)
        s.funcs = {}              # entry -> sorted list of instruction addresses
        s.tables = {}             # jr address -> list of targets
        s.warn = []
        s.gvar, s.gsite, s.check = {}, {}, False

    def jtable(s, a, fstart):
        """find `lui r,hi; addiu r,r,lo` and `sltiu at, x, N` before a jr through a table"""
        base = n = None
        for k in range(a - 4, max(fstart, a - 64) - 4, -4):
            i = Ins(k, s.word(k))
            if n is None and i.op == 11: n = i.imm
            if base is None and i.op == 9 and k - 4 >= fstart:
                for m in range(k - 4, max(fstart, k - 32) - 4, -4):     # the lui feeding this addiu
                    q = Ins(m, s.word(m))
                    if q.op == 15 and q.rt == i.rs and m in s.hi16:
                        base = (q.imm << 16) + i.simm; break
            if base is not None and n is not None: break
        if base is None or n is None: raise SystemExit(f'jump table at {a:#x} not understood')
        tg = []
        for e in range(n):
            if base + 4 * e not in s.r32set: raise SystemExit(f'jump table {base:#x} entry {e} not relocated')
            tg.append(s.word(base + 4 * e))
        return tg

    def discover(s):
        work = [s.entry] + sorted(s.ptrs)
        seen_f = set()
        while work:
            f = work.pop()
            if f in seen_f or f in s.imp: continue
            seen_f.add(f)
            body, todo = set(), [f]
            while todo:
                a = todo.pop()
                while a not in body:
                    if not (s.tlo <= a < s.thi): raise SystemExit(f'flow leaves text at {a:#x} (func {f:#x})')
                    body.add(a)
                    i = Ins(a, s.word(a))
                    k = kind(i)
                    if k == 'br':
                        body.add(a + 4); todo.append(btarget(i))
                        if i.op == 4 and i.rs == 0 and i.rt == 0: break        # b: unconditional
                        if i.op == 1 and i.rt == 1 and i.rs == 0: break        # bgez zero (bal-less) = b
                        a += 8; continue
                    if k == 'jal':
                        body.add(a + 4); work.append(i.tgt); a += 8; continue
                    if k == 'j':
                        body.add(a + 4)
                        if i.tgt in seen_f or i.tgt in s.ptrs or i.tgt == s.entry: work.append(i.tgt)
                        else: todo.append(i.tgt)
                        break
                    if k == 'jr':
                        body.add(a + 4)
                        if i.rs != 31:
                            tg = s.jtable(a, f); s.tables[a] = tg; todo += tg
                        break
                    if k in ('jalr', 'bal'): raise SystemExit(f'{k} at {a:#x} unsupported')
                    a += 4
            s.funcs[f] = sorted(body)
        # a `j` to an address that later turned out to be a function entry is a tail call: fine either way

    def labels(s, body):
        L = set(); body = set(body)
        for a in body:
            i = Ins(a, s.word(a))
            k = kind(i)
            if k == 'br': L.add(btarget(i))
            if k == 'j' and i.tgt in body: L.add(i.tgt)
            if a in s.tables: L.update(s.tables[a])
        # fall-through gaps: every instruction whose predecessor is not in the body needs no label unless targeted
        return L

    # ---- image globals kept in C variables -------------------------------------------------------------------
    def exact(s, f, site):
        """the LO16 load/store at `site` (function f) addresses exactly its symbol: its base register holds the paired
        lui on the only path into it (no label, jump or redefinition between the lui and the access)"""
        i = Ins(site, s.word(site)); body = s.fset[f]; L = s.lab[f]
        for h in s.lo_hi.get(site, ()):
            q = Ins(h, s.word(h))
            if q.op != 15 or q.rt != i.rs or h not in body or h >= site: continue
            ok = True
            for a in range(h + 4, site + 4, 4):
                if a not in body or a in L: ok = False; break
                if a == site: break
                j = Ins(a, s.word(a)); k = kind(j)
                if k is not None and a + 4 == site: continue        # site is this transfer's delay slot: runs first
                if k in ('j', 'jr', 'jal') or dst(j) == i.rs: ok = False; break
            if ok: return True
        return False

    def succ(s, f, a):
        """(next addresses, effect) after the instruction at a in f; effect of the control transfer whose delay slot
        is at a: ('call', None) jal, ('tail', None) j out of the body, ('ret', None) jr ra"""
        body = s.fset[f]; p = a - 4
        if p in body and kind(Ins(p, s.word(p))) is not None and p != a:
            pi = Ins(p, s.word(p)); k = kind(pi)
            if k == 'br':
                t = btarget(pi)
                if (pi.op == 4 and pi.rs == 0 and pi.rt == 0) or (pi.op == 1 and pi.rt == 1 and pi.rs == 0): return [t], None
                return [t, p + 8], None
            if k == 'jal': return [p + 8], 'call'
            if k == 'j': return ([pi.tgt], None) if pi.tgt in body else ([], 'tail')
            if k == 'jr': return ([], 'ret') if pi.rs == 31 else (sorted(set(s.tables[p])), None)
        return [a + 4], None

    def taken_rw(s, f, site, regs):
        """may the image address formed at `site` into `regs` be written through? Follows the value (and everything
        computed from it) along every path of f: stores through it, storing it, or passing it to a call count as
        writes; loads and comparisons do not; returning it from a function the platform alone calls (thread entry,
        RPC server, timer handler: the platform only reads what they return) does not."""
        body = s.fset[f]
        work = [(n, frozenset(regs)) for n in s.succ(f, site)[0]]
        e = s.succ(f, site)[1]
        if e: return True                                         # formed in a delay slot of a call/return: be safe
        seen = set()
        while work:
            a, T = work.pop()
            if (a, T) in seen or not T: continue
            seen.add((a, T))
            if a not in body: return True
            i = Ins(a, s.word(a)); T = set(T)
            if kind(i) is None:
                rd = dst(i); src = srcs(i) & T
                if is_store(i) and (i.rs in T or i.rt in T): return True
                if i.op == 0 and i.fn in (17, 19) and src: return True        # mthi/mtlo
                if i.op in (34, 38) and i.rt in T: return True
                if rd is not None:
                    comp = (i.op == 0 and i.fn in (42, 43)) or i.op in (10, 11)
                    if src and not is_load(i) and not comp: T.add(rd)
                    else: T.discard(rd)
            nx, eff = s.succ(f, a)
            if eff in ('call', 'tail'):
                if T & {4, 5, 6, 7}: return True
                if eff == 'tail': continue
                T -= {2, 3}
            if eff == 'ret':
                if T & {2, 3} and f not in s.platform_only: return True
                continue
            for n in nx: work.append((n, frozenset(T)))
        return False

    def gcache(s):
        """Choose image data words to keep in C variables G_<addr> (loads read the variable, stores write the variable
        and the image). The SH-4 compiler cannot keep a global loaded through MW() in a register across the module's
        many byte stores through heap pointers (they may alias the image); a variable whose address is never taken
        is not aliased. A word qualifies when every access to it is an exact lw/sw of the whole word (lui + LO16 with
        no index), it holds no relocated pointer, and no image address that may be written through (formed by
        addiu, used with an index, or stored in data) lies in its section at or below it, i.e. no object that
        could be written through a pointer can contain it. Reads through pointers stay exact (stores write the
        image too)."""
        s.fset = {f: set(b) for f, b in s.funcs.items()}
        s.lab = {f: s.labels(b) | {f} for f, b in s.funcs.items()}
        internal = set()
        for f, body in s.funcs.items():
            for a in body:
                i = Ins(a, s.word(a)); k = kind(i)
                if k == 'jal' or (k == 'j' and i.tgt not in s.fset[f]): internal.add(i.tgt)
        s.platform_only = {f for f in s.funcs if (f in s.ptrs or f == s.entry) and f not in internal}
        direct = {}; wbase = set(); sites = {}
        for site, his in s.lo_hi.items():
            owners = [f for f in s.funcs if site in s.fset[f]]
            if not owners: continue
            v = {((s.word(h) & 0xFFFF) << 16) + sx16(s.word(site) & 0xFFFF) for h in his}
            if len(v) != 1: raise SystemExit(f'LO16 at {site:#x} pairs with different HI16 values')
            v = v.pop()
            if v < s.dlo: continue                                  # code address
            i = Ins(site, s.word(site))
            if is_load(i) or is_store(i):
                if all(s.exact(f, site) for f in owners):
                    direct.setdefault(v, []).append((i.op, site)); sites[site] = v
                elif is_store(i) or i.op in (34, 38): wbase.add(v)  # indexed store into the object at v
            elif i.op in (8, 9):
                if any(s.taken_rw(f, site, {i.rt}) for f in owners): wbase.add(v)
            else: raise SystemExit(f'LO16 user op {i.op} at {site:#x}')
        for off in s.r32:
            if s.dlo <= s.word(off) < len(s.img): wbase.add(s.word(off))
        s.gvar = {}
        for v, acc in direct.items():
            sec = s.blo if v >= s.blo else s.dlo
            if v & 3 or any(o not in (35, 43) for o, _ in acc) or v in s.r32set: continue
            if any(u != v and u < v + 4 and v < u + max(SIZE[o] for o, _ in a2) for u, a2 in direct.items()): continue
            if any(sec <= w < v + 4 for w in wbase): continue
            s.gvar[v] = struct.unpack_from('<I', s.img, v)[0] if v + 4 <= len(s.img) else 0
        s.gsite = {a: v for a, v in sites.items() if v in s.gvar}
        for v in (0x130c0, 0x130c8):                             # STATUS: both state pointers are set once
            if [o for o, _ in direct[v]].count(43) != 1 or v not in s.gvar: raise SystemExit(f'state pointer {v:#x}')

    def logged(s, i):
        """may this store reach the logged part of the image (STATUS)? Not if it goes to the MIPS stack or to a word of
        the image named by its own HI16/LO16 pair outside that part (an index stays inside the named object)."""
        if i.rs == 29 or s.cur in STATUS['quiet']: return False
        his = s.lo_hi.get(i.a)
        if not his: return True
        v = ((s.word(his[0]) & 0xFFFF) << 16) + i.simm
        return STATUS['s'] - 0x1000 <= v < STATUS['end']

    def ins(s, i):
        """C for one non-control instruction"""
        r = lambda n: REG[n]
        op, fn = i.op, i.fn
        def setr(d, e): return '' if d == 0 else f'{r(d)} = {e};'
        if op == 0:
            if fn == 0: return setr(i.rd, f'{r(i.rt)} << {i.sa}') if i.w else ''
            if fn == 2: return setr(i.rd, f'{r(i.rt)} >> {i.sa}')
            if fn == 3: return setr(i.rd, f'(u32)((s32){r(i.rt)} >> {i.sa})')
            if fn == 4: return setr(i.rd, f'{r(i.rt)} << ({r(i.rs)} & 31)')
            if fn == 6: return setr(i.rd, f'{r(i.rt)} >> ({r(i.rs)} & 31)')
            if fn == 7: return setr(i.rd, f'(u32)((s32){r(i.rt)} >> ({r(i.rs)} & 31))')
            if fn == 12: return f'iop_syscall({i.a:#x});'
            if fn == 13: return f'iop_break({i.a:#x});'
            if fn == 16: return setr(i.rd, 'HI')
            if fn == 17: return f'HI = {r(i.rs)};'
            if fn == 18: return setr(i.rd, 'LO')
            if fn == 19: return f'LO = {r(i.rs)};'
            if fn == 24: return f'{{ s64 p = (s64)(s32){r(i.rs)} * (s32){r(i.rt)}; LO = (u32)p; HI = (u32)((u64)p >> 32); }}'
            if fn == 25: return f'{{ u64 p = (u64){r(i.rs)} * {r(i.rt)}; LO = (u32)p; HI = (u32)(p >> 32); }}'
            if fn == 26: return f'IOP_DIV({r(i.rs)}, {r(i.rt)});'
            if fn == 27: return f'IOP_DIVU({r(i.rs)}, {r(i.rt)});'
            if fn in (32, 33): return setr(i.rd, f'{r(i.rs)} + {r(i.rt)}')
            if fn in (34, 35): return setr(i.rd, f'{r(i.rs)} - {r(i.rt)}')
            if fn == 36: return setr(i.rd, f'{r(i.rs)} & {r(i.rt)}')
            if fn == 37: return setr(i.rd, f'{r(i.rs)} | {r(i.rt)}')
            if fn == 38: return setr(i.rd, f'{r(i.rs)} ^ {r(i.rt)}')
            if fn == 39: return setr(i.rd, f'~({r(i.rs)} | {r(i.rt)})')
            if fn == 42: return setr(i.rd, f'(s32){r(i.rs)} < (s32){r(i.rt)}')
            if fn == 43: return setr(i.rd, f'{r(i.rs)} < {r(i.rt)}')
            if 0x30 <= fn <= 0x36:
                c = {0x30: '(s32)a >= (s32)b', 0x31: 'a >= b', 0x32: '(s32)a < (s32)b', 0x33: 'a < b', 0x34: 'a == b', 0x36: 'a != b'}[fn]
                c = c.replace('a', r(i.rs)).replace('b', r(i.rt))
                return f'if ({c}) iop_trap({i.a:#x}, {(i.w >> 6) & 0x3FF});'
            raise SystemExit(f'special fn {fn} at {i.a:#x}')
        if op in (8, 9):
            if i.rs == 0: return setr(i.rt, f'{i.simm & 0xFFFFFFFF:#x}u')
            return setr(i.rt, f'{r(i.rs)} + {i.simm}')
        if op == 10: return setr(i.rt, f'(s32){r(i.rs)} < {i.simm}')
        if op == 11: return setr(i.rt, f'{r(i.rs)} < {i.simm & 0xFFFFFFFF:#x}u')
        if op == 12: return setr(i.rt, f'{r(i.rs)} & {i.imm:#x}')
        if op == 13: return setr(i.rt, f'{r(i.rs)} | {i.imm:#x}' if i.rs else f'{i.imm:#x}')
        if op == 14: return setr(i.rt, f'{r(i.rs)} ^ {i.imm:#x}')
        if op == 15:
            if i.a in s.hi16: return setr(i.rt, f'{i.imm << 16:#x}u + B')
            return setr(i.rt, f'{i.imm << 16:#x}u')
        ea = f'{r(i.rs)} + {i.simm}' if i.rs else f'{i.simm & 0xFFFFFFFF:#x}u'
        if i.a in s.gsite:                        # image global kept in a variable (gcache)
            g = f'G_{s.gsite[i.a]:05x}'
            if op == 43: return f'{g} = {r(i.rt)}; MW({ea}) = {g};'
            chk = f'if ({g} != MW({ea})) gmiss({i.a:#x}, {g}, MW({ea})); ' if s.check else ''
            return chk + setr(i.rt, g)
        if op == 32: return setr(i.rt, f'(u32)(s32)(s8)MB({ea})')
        if op == 33: return setr(i.rt, f'(u32)(s32)(s16)MH({ea})')
        if op == 35: return setr(i.rt, f'MW({ea})')
        if op == 36: return setr(i.rt, f'MB({ea})')
        if op == 37: return setr(i.rt, f'MH({ea})')
        if op == 34: return f'{r(i.rt)} = iop_lwl({r(i.rt)}, {ea});' if i.rt else ''
        if op == 38: return f'{r(i.rt)} = iop_lwr({r(i.rt)}, {ea});' if i.rt else ''
        log = s.logged(i)
        if op == 40: return f'SB({ea}, {r(i.rt)});' if log else f'MB({ea}) = (u8){r(i.rt)};'
        if op == 41: return f'SH({ea}, {r(i.rt)});' if log else f'MH({ea}) = (u16){r(i.rt)};'
        if op == 43: return f'SW({ea}, {r(i.rt)});' if log else f'MW({ea}) = {r(i.rt)};'
        if op == 42: return f'iop_swl({r(i.rt)}, {ea});' + (f' DLOG({ea});' if log else '')
        if op == 46: return f'iop_swr({r(i.rt)}, {ea});' + (f' DLOG({ea});' if log else '')
        raise SystemExit(f'opcode {op} at {i.a:#x}')

    def call(s, t):
        if t in s.imp: return f'R2 = {s.imp[t]}(R4, R5, R6, R7, R29); R3 = iop_v1;' + (' gchk();' if s.check and s.gvar else '')
        if t == KEYON:   # a slot without a tone: the return for a slot that is not set, see KEYON
            return f'if (R4) {{ R2 = F_{t:05x}(R4, R5, R6, R7, R29); R3 = iop_v1; }} else R2 = 0xffffffffu;'
        return f'R2 = F_{t:05x}(R4, R5, R6, R7, R29); R3 = iop_v1;'

    def cond(s, i):
        r = lambda n: REG[n]
        if i.op == 4: return f'{r(i.rs)} == {r(i.rt)}'
        if i.op == 5: return f'{r(i.rs)} != {r(i.rt)}'
        if i.op == 6: return f'(s32){r(i.rs)} <= 0'
        if i.op == 7: return f'(s32){r(i.rs)} > 0'
        if i.op == 1 and i.rt == 0: return f'(s32){r(i.rs)} < 0'
        if i.op == 1 and i.rt == 1: return f'(s32){r(i.rs)} >= 0'
        raise SystemExit(f'branch at {i.a:#x}')

    def func(s, f):
        body = s.funcs[f]; s.cur = f
        bset = set(body)
        L = s.labels(body)
        out = [f'static u32 F_{f:05x}(u32 R4, u32 R5, u32 R6, u32 R7, u32 R29) {{',
               '    u32 R1 = 0, R2 = 0, R3 = 0, R8 = 0, R9 = 0, R10 = 0, R11 = 0, R12 = 0, R13 = 0, R14 = 0, R15 = 0;',
               '    u32 R16 = 0, R17 = 0, R18 = 0, R19 = 0, R20 = 0, R21 = 0, R22 = 0, R23 = 0, R24 = 0, R25 = 0;',
               '    u32 R26 = 0, R27 = 0, R28 = 0, R30 = 0, R31 = 0, HI = 0, LO = 0, T = 0;',
               '    (void)R1; (void)R8; (void)R9; (void)R10; (void)R11; (void)R12; (void)R13; (void)R14; (void)R15; (void)R16;',
               '    (void)R17; (void)R18; (void)R19; (void)R20; (void)R21; (void)R22; (void)R23; (void)R24; (void)R25; (void)R26;',
               '    (void)R27; (void)R28; (void)R30; (void)R31; (void)HI; (void)LO; (void)T;']
        if f not in L: pass
        idx = 0
        prev_fall = True
        skip = set()
        for n, a in enumerate(body):
            if a in skip: continue
            if a in STATUS['native']:                   # native loop: entered at its top only, left at its end only
                end, c = STATUS['native'][a]
                run = range(a, end, 4); q = Ins(end - 8, s.word(end - 8))
                if kind(q) != 'br' or not a <= btarget(q) < end: raise SystemExit(f'native loop {a:#x}: no loop end at {end:#x}')
                for x in body:
                    if a < x < end or not bset.issuperset(run): continue
                    q = Ins(x, s.word(x))
                    if kind(q) in ('br', 'j') and a < (btarget(q) if kind(q) == 'br' else q.tgt) < end: raise SystemExit(f'jump into the native loop at {x:#x}')
                skip.update(run); out.append(f'L_{a:05x}:;\n    {c}'); continue
            if a in L:
                out.append(f'L_{a:05x}:;')
                if a in STATUS['skip']: out.append('    ' + STATUS['skip'][a])
            elif n and body[n - 1] != a - 4 and a != f:
                # unreachable-by-fallthrough start that is not a branch target cannot happen
                raise SystemExit(f'orphan block at {a:#x} in {f:#x}')
            i = Ins(a, s.word(a))
            k = kind(i)
            if is_load(i) and i.rt and a + 4 in bset:
                nx = Ins(a + 4, s.word(a + 4))
                if i.rt in srcs(nx) and kind(nx) is None: s.warn.append(f'load-delay use at {a:#x}')
            if k is None:
                c = s.ins(i)
                if c: out.append('    ' + c)
                continue
            ds = Ins(a + 4, s.word(a + 4))
            if kind(ds) is not None: raise SystemExit(f'branch in delay slot at {a:#x}')
            dsc = s.ins(ds); skip.add(a + 4)
            if a + 4 in L: raise SystemExit(f'label on delay slot at {a + 4:#x}')
            if k == 'br':
                t = btarget(i)
                if (i.op == 4 and i.rs == 0 and i.rt == 0) or (i.op == 1 and i.rt == 1 and i.rs == 0):
                    out.append(f'    {dsc} goto L_{t:05x};')
                else:
                    out.append(f'    T = {s.cond(i)}; {dsc} if (T) goto L_{t:05x};')
            elif k == 'jal':
                out.append(f'    {dsc} {s.call(i.tgt)}')
            elif k == 'j':
                if i.tgt in bset: out.append(f'    {dsc} goto L_{i.tgt:05x};')
                else: out.append(f'    {dsc} {s.call(i.tgt)} goto ret;')
            elif k == 'jr':
                if i.rs == 31: out.append(f'    {dsc} goto ret;')
                else:
                    out.append(f'    T = {REG[i.rs]}; {dsc} switch (T - B) {{')
                    for t in sorted(set(s.tables[a])): out.append(f'    case {t:#x}: goto L_{t:05x};')
                    out.append(f'    default: iop_badjump({a:#x}, T); }}')
        out.append(f'ret:\n{"    dlog_all();" + chr(10) if f in STATUS["quiet"] else ""}    iop_v1 = R3; return R2;\n}}\n')
        return '\n'.join(out)

    def kept_lo(s):
        """Start of the image bytes the translated module can read: the leading MIPS code is never executed (every
        function is translated) and never read as data, so the stored image starts at the lowest data reference into
        the text (an address formed by HI16/LO16 that is no function entry), R_MIPS_32 location in the text, or the
        end of the text, rounded down to 64 bytes (B keeps its 64-byte alignment). The bytes below are not stored."""
        lo = min([v for v in s.drefs if s.tlo <= v < s.thi and v not in s.funcs] + [o for o in s.r32 if o < s.thi] + [s.thi])
        return max(0, lo & ~63)
    def emit(s, path):
        p = s.prefix
        lo = s.kept_lo()
        assert all(o >= lo for o in s.r32) and all(v >= lo or v in s.funcs or v in s.imp for v in s.drefs if v < s.thi)
        o = [f'/* Generated by src/aica/tools/irx2c.py from the original IOP module. Do not edit; do not commit. */',
             '#include "iop_rt.h"',
             f'/* module image [{lo:#x}, {len(s.img):#x}); [0, {lo:#x}) is translated code only and is not stored */',
             f'u8 {p}_img[{len(s.img) - lo:#x}] __attribute__((aligned(64))) = {{']
        data = bytes(s.img[lo:]).rstrip(b'\0')
        for k in range(0, len(data), 32):
            o.append(''.join(f'{x},' for x in data[k:k + 32]))
        o.append('};')
        o.append(f'#define B ((u32)(uintptr_t){p}_img - {lo:#x}u)')
        o.append(f'const u32 {p}_size = {len(s.img):#x}, {p}_lo = {lo:#x};')
        for v, x in sorted(s.gvar.items()): o.append(f'static u32 G_{v:05x} = {x:#x}u;    /* image word {v:#x} (gcache) */')
        if s.check:
            o.append('int printf(const char *, ...);\nstatic unsigned gmiss_n;')
            o.append('/* pc = the load (MIPS address), or 0x80000000 | word address for the check after an import call */')
            o.append('static void gmiss(u32 pc, u32 g, u32 m) { if (gmiss_n++ < 16) printf("IRX2C-GMISS pc %#lx var %#lx image %#lx\\n", '
                     '(unsigned long)pc, (unsigned long)g, (unsigned long)m); }')
            o.append('static void gchk(void) {' + ''.join(f' if (G_{v:05x} != MW(B + {v:#x}u)) gmiss({v | 0x80000000:#x}u, G_{v:05x}, MW(B + {v:#x}u));'
                                                         for v in sorted(s.gvar)) + ' }')
        o.append(f'#define DLO (B + {STATUS["s"]:#x}u)\n#define DCHAN (B + {STATUS["g"] + STATUS["chan"]:#x}u)\n#define DVOICE (B + {STATUS["g"] + 20380:#x}u)')
        o.append(f'u8 iop_dm[IOP_DM_N] __attribute__((aligned(32)));\nconst u32 {p}_dm_lo = {STATUS["s"]:#x};')
        o.append(f'_Static_assert(IOP_DM_N * 32u >= {STATUS["end"] - STATUS["s"]:#x}u && IOP_DM_S == {STATUS["n"]:#x}u, "iop_dm size");')
        o.append('typedef u32 __attribute__((may_alias)) u32a;')
        o.append('static inline void DLOG(u32 a) { a -= DLO; if (a < IOP_DM_N * 32u) iop_dm[a >> 5] = 1; }')
        o.append('static __attribute__((noinline)) void dlog_all(void) { for (u32 i = 0; i < IOP_DM_N; i += 4) *(u32a *)(iop_dm + i) = 0x01010101u; }')
        for n, m, t in (('SB', 'MB', 'u8'), ('SH', 'MH', 'u16'), ('SW', 'MW', 'u32')):
            o.append(f'static __attribute__((noinline)) void {n}(u32 a, u32 v) {{ {m}(a) = ({t})v; DLOG(a); }}')
        chk = ('    for (u32 k = 0; k < 512u; k++) {\n'
               '        const u8 *c = (const u8 *)(uintptr_t)(DCHAN + 28u * k), *t = (const u8 *)(uintptr_t)(DLO + 6924u + 4u * k);\n'
               '        static unsigned n; if ((t[0] != c[2] || t[1] != c[4]) && n++ < 16) printf("IRX2C-DMISS channel %lu\\n", (unsigned long)k);\n'
               '    }\n')
        if s.check: o.append('void iop_dm_check(u32 off) { static unsigned n; if (n++ < 16) printf("IRX2C-DMISS block +%#lx\\n", (unsigned long)off); }')
        chk2 = ('    for (u32 i = 0; i < 48u; i++) {\n'
                '        static unsigned n;\n'
                '        if (((MB(NOTE(i)) && !n_note[i]) || ((MB(VOICE(i)) != 0xFF || MB(VOICE(i) + 40)) && !n_voice[i])) && n++ < 16) printf("IRX2C-DMISS record %lu\\n", (unsigned long)i);\n'
                '    }\n')
        chk3 = ('    for (u32 o = 11276u; o < 12364u; o += 4) {\n'
                '        static unsigned n; const u8 *q = (const u8 *)(uintptr_t)(DLO + o);\n'
                '        if ((o < 12300u ? q[1] : *(const u32a *)q) && n++ < 16) printf("IRX2C-DMISS flag +%lu\\n", (unsigned long)o);\n'
                '    }\n')
        for f in sorted(s.funcs): o.append(f'static u32 F_{f:05x}(u32, u32, u32, u32, u32);')
        o.append(NATIVE_C.replace('@CHK@', chk if s.check else '').replace('@CHK2@', chk2 if s.check else '').replace('@CHK3@', chk3 if s.check else ''))
        for f in sorted(s.funcs): o.append(s.func(f))
        o.append(f'u32 {p}_call(u32 addr, u32 a0, u32 a1, u32 a2, u32 a3, u32 sp) {{\n    switch (addr - B) {{')
        for f in sorted(s.funcs): o.append(f'    case {f:#x}: return F_{f:05x}(a0, a1, a2, a3, sp);')
        o.append('    default: iop_badjump(0, addr); return 0;\n    }\n}')
        o.append(f'static const u32 {p}_r32[] = {{' + ','.join(f'{x:#x}' for x in s.r32) + '};')
        o.append(f'void {p}_relocate(void) {{ for (unsigned i = 0; i < sizeof {p}_r32 / 4; i++) MW(B + {p}_r32[i]) += B; dlog_all(); }}')
        o.append(f'u32 {p}_entry(void) {{ return B + {s.entry:#x}; }}')
        open(path, 'w').write('\n'.join(o) + '\n')

def main():
    t = Tr(sys.argv[1], sys.argv[3])
    if hashlib.sha256(bytes(t.img)).hexdigest() != STATUS['img']: raise SystemExit('irx2c: not the SNDFI.IRX the store log and native loops were made for (STATUS)')
    t.discover()
    t.gcache()
    t.check = sys.argv[4:] == ['--check']
    t.emit(sys.argv[2])
    n = sum(len(v) for v in t.funcs.values())
    print(f'irx2c: {len(t.funcs)} functions, {n} instructions, {len(t.tables)} jump tables, '
          f'{len(t.hi16)} HI16, {len(t.r32)} R32, {len(t.imp)} imports; image {len(t.img)} B, '
          f'{t.kept_lo()} B of leading code not stored', file=sys.stderr)
    print(f'irx2c: gcache {len(t.gvar)} words (' + ' '.join(f'{v:#x}:{sum(1 for x in t.gsite.values() if x == v)}'
          for v in sorted(t.gvar)) + ')' + (' CHECK' if t.check else ''), file=sys.stderr)
    for w in t.warn: print('irx2c: WARNING', w, file=sys.stderr)

if __name__ == '__main__':
    main()
