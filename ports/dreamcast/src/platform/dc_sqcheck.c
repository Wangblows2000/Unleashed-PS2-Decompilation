/* Diagnostic (Makefile SQCHECK=1): structural check of the original Squirrel hash tables (SQTable) around the
 * original Get (0x14B650) and NewSlot (0x14B7D0), to find when a table's node chain is corrupted.
 * Layout from the original NewSlot (src/asm/asm_func_0014B7D0.cpp): table +0x1C _firstfree, +0x20 _nodes,
 * +0x24 _numofnodes; node = 20 bytes {val.type, val.v, key.type, key.v, next}; string key: SQString +0x18 _hash. */
#ifdef DC_SQCHECK
#include <stdint.h>
#include <stdio.h>

void dc_trace_dump(void);
typedef uint32_t U;
#define SIG U a0, U a1, U a2, U a3, U t0, U t1, U t2, U t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define ARGS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
U __real_func_0014B650(SIG);
U __real_func_0014B7D0(SIG);
U __real_func_00122000(SIG);

static int ok_ptr(U p) { return p >= 0x00100000u && p < 0x02000000u && !(p & 3); }
static U rd(U p) { return *(volatile U *)p; }

static void hexdump(const char *what, U p, int n) {
    if (!ok_ptr(p)) { printf("SQCHK %s %08lx: not a heap pointer\n", what, p); return; }
    for (int i = 0; i < n; i += 16) {
        char asc[17];
        for (int j = 0; j < 16; j++) { unsigned char c = *(volatile unsigned char *)(p + i + j); asc[j] = c >= 32 && c < 127 ? c : '.'; }
        asc[16] = 0;
        printf("SQCHK %s %08lx: %08lx %08lx %08lx %08lx %s\n", what, p + i, rd(p + i), rd(p + i + 4), rd(p + i + 8), rd(p + i + 12), asc);
    }
}

/* key hash as computed by the original NewSlot (OT_INTEGER/OT_BOOL value, OT_FLOAT cvt.w.s, OT_STRING _hash, else ptr>>3) */
static U keyhash(U type, U v) {
    if (type == 0x05000002u || type == 0x01000008u) return v;
    if (type == 0x05000004u) { union { U u; float f; } x = { v }; float f = x.f;
        return f >= 2147483520.0f ? 0x7FFFFFFFu : f <= -2147483648.0f ? 0x80000000u : (U)(int32_t)f; }
    if (type == 0x08000010u) return ok_ptr(v) ? rd(v + 0x18) : 0xDEADu;
    return (U)((int32_t)v >> 3);
}
static unsigned calls, reports;
#define NT 32
static U known[NT]; static unsigned nknown;

/* 0 = consistent; otherwise prints the first problem */
static int check(U t, const char *who, int full) {
    if (!ok_ptr(t)) return 0;
    U nodes = rd(t + 0x20), n = rd(t + 0x24), ff = rd(t + 0x1C);
    if (!ok_ptr(nodes) || n == 0 || (n & (n - 1)) || n > 0x10000) {
        if (!full) return 0;   /* another table may have been freed and reused: only the current one counts */
        printf("SQCHK %s call %u table %08lx header bad: nodes %08lx n %lu firstfree %08lx\n", who, calls, t, nodes, n, ff);
        hexdump("tbl", t, 0x30); return 1;
    }
    U end = nodes + n * 20;
    if (ff < nodes || ff > end || (ff - nodes) % 20) {
        printf("SQCHK %s call %u table %08lx firstfree %08lx outside nodes [%08lx,%08lx)\n", who, calls, t, ff, nodes, end);
        hexdump("tbl", t, 0x30); return 1;
    }
    for (U i = 0; i < n; i++) {
        U nd = nodes + i * 20, nx = rd(nd + 16);
        if (nx && (nx < nodes || nx >= end || (nx - nodes) % 20)) {
            printf("SQCHK %s call %u table %08lx (n %lu nodes %08lx) node %lu next %08lx out of table\n", who, calls, t, n, nodes, i, nx);
            hexdump("tbl", t, 0x30); hexdump("node", nd - 32, 96); return 1;
        }
        /* chain from every node must terminate within n steps */
        U c = nd; unsigned k = 0;
        while (c && k <= n) { c = rd(c + 16); k++; }
        if (c) {
            printf("SQCHK %s call %u table %08lx (n %lu nodes %08lx) chain from node %lu cycles\n", who, calls, t, n, nodes, i);
            hexdump("tbl", t, 0x30); hexdump("node", nd - 32, 96); return 1;
        }
        if (rd(nd + 8) != 0x01000001u) {   /* occupied: must be reachable from its main position (NewSlot walks it) */
            U mp = nodes + (keyhash(rd(nd + 8), rd(nd + 12)) & (n - 1)) * 20, w = mp; unsigned j = 0;
            while (w && w != nd && j <= n) { w = rd(w + 16); j++; }
            if (w != nd) {
                printf("SQCHK %s call %u table %08lx (n %lu nodes %08lx) node %lu key %08lx:%08lx hash %08lx not in chain of main pos %lu\n",
                       who, calls, t, n, nodes, i, rd(nd + 8), rd(nd + 12), keyhash(rd(nd + 8), rd(nd + 12)), (mp - nodes) / 20);
                hexdump("tbl", t, 0x30); hexdump("node", nd - 32, 96);
                if (rd(nd + 8) == 0x08000010u) hexdump("str", rd(nd + 12), 0x30);
                return 1;
            }
        }
        if (rd(nd + 8) == 0x08000010u) {   /* string key: object pointer must be a heap SQString */
            U s = rd(nd + 12);
            if (!ok_ptr(s)) {
                printf("SQCHK %s call %u table %08lx node %lu string key %08lx not a heap pointer\n", who, calls, t, i, s);
                hexdump("tbl", t, 0x30); hexdump("node", nd - 32, 96); return 1;
            }
        }
    }
    return 0;
}

static void around(U t, const char *who) {
    calls++;
    if (reports >= 4) return;
    if (check(t, who, 1)) { reports++; dc_trace_dump(); return; }
    for (unsigned i = 0; i < nknown && i < NT; i++)
        if (known[i] != t && rd(known[i] + 4) == 0) known[i] = 0;   /* _uiRef 0: released (freed) table, memory reused */
        else if (known[i] != t && check(known[i], "other", 0)) {
            printf("SQCHK ^ found during %s of table %08lx\n", who, t); reports++; dc_trace_dump(); known[i] = 0; return;
        }
    for (unsigned i = 0; i < nknown && i < NT; i++) if (known[i] == t) return;
    known[nknown++ % NT] = t;
}

U __wrap_func_0014B650(SIG) {   /* SQTable::Get(key, val) */
    around(a0, "get-pre"); U r = __real_func_0014B650(ARGS); around(a0, "get-post"); return r;
}
U __wrap_func_0014B7D0(SIG) {   /* SQTable::NewSlot(key, val) */
    if (!ok_ptr(a0) && reports < 8) {
        reports++;
        printf("SQCHK newslot table %08lx not a heap pointer: caller %p key %08lx val %08lx\n", a0, __builtin_return_address(0), a1, a2);
        if (a1 >= 0x8C000000u || ok_ptr(a1)) { printf("SQCHK key %08lx:%08lx\n", rd(a1), rd(a1 + 4)); if (ok_ptr(rd(a1 + 4))) hexdump("keystr", rd(a1 + 4), 0x30); }
        hexdump("tblp", a0 & ~3u, 0x60); dc_trace_dump();
    }
    around(a0, "newslot-pre"); U r = __real_func_0014B7D0(ARGS); around(a0, "newslot-post"); return r;
}
U __wrap_func_00122000(SIG) {   /* SQClass::NewSlot(ss, key, val, bstatic) */
    static unsigned n;
    if (!ok_ptr(rd(a0 + 0x18)) && n++ < 4) {
        printf("SQCHK classnewslot self %08lx _members %08lx caller %p ss %08lx key %08lx val %08lx bstatic %08lx\n", a0, rd(a0 + 0x18), __builtin_return_address(0), a1, a2, a3, t0);
        hexdump("self", a0 - 0x20, 0x80);
        if (ok_ptr(rd(a2 + 4))) hexdump("keystr", rd(a2 + 4), 0x30);
        printf("SQCHK val %08lx:%08lx\n", rd(a3), rd(a3 + 4));
    }
    return __real_func_00122000(ARGS);
}

/* SquirrelPlus.Run (0x30A0C0) nesting: object run and the script text it compiles (0x30A2B0 -> 0x2E2150 -> 0x1F5920) */
static int run_depth;
U __real_func_0030A0C0(SIG);
U __wrap_func_0030A0C0(SIG) {
    run_depth++;
    { static int dumped; if (run_depth == 2 && !dumped++) { extern void dc_trace_dump(void); printf("SQCHK Run re-entered: caller %p\n", __builtin_return_address(0)); dc_trace_dump(); } }
    U r = __real_func_0030A0C0(ARGS); run_depth--; return r;
}
U __real_func_0030A2B0(SIG);
U __wrap_func_0030A2B0(SIG) {   /* (result, obj, name, arg) */
    static unsigned n;
    if (n++ < 6 || run_depth >= 30) {
        U o = a1, in = ok_ptr(o) ? rd(o) : 0, src = ok_ptr(in) ? (rd(in + 0x14) ? rd(in + 0x14) : rd(in + 4)) : 0;
        printf("SQCHK Run depth %d obj %08lx inner %08lx src %08lx name %08lx caller %p\n", run_depth, o, in, src, a2, __builtin_return_address(0));
        hexdump("obj", o, 0x30); if (ok_ptr(in)) hexdump("inner", in, 0x30); if (ok_ptr(src)) hexdump("src", src, 0x40);
        if (ok_ptr(a2)) hexdump("name", a2, 0x20);
        if (ok_ptr(src) && ok_ptr(rd(src + 0x14))) { printf("SQCHK buf %08lx size %lu\n", rd(src + 0x14), rd(src + 0x18)); hexdump("buf", rd(src + 0x14), 0x40); }
        if (run_depth >= 32) { printf("SQCHK Run: depth limit, halting\n"); for (;;) {} }
    }
    return __real_func_0030A2B0(ARGS);
}

/* _sqerrorhandler_ (0x308580, original body: return 0): report the script error it receives */
extern int sq_getstring(U v, int idx, U *out);
U __real_func_00308580(SIG);
U __wrap_func_00308580(SIG) {
    static unsigned n; U str = 0;
    if (n++ < 8) {
        int r = sq_getstring(a0, 2, &str);
        printf("SQCHK script error (Run depth %d): %s\n", run_depth, (r >= 0 && ok_ptr(str)) ? (const char *)str : "<not a string>");
    }
    return __real_func_00308580(ARGS);
}

/* Squirrel frees (0x13EAD0 -> 0x0D6BE0): ring of (pointer, caller); dc_bad_call_hook reports frees of a bad-call object */
static struct { U p, caller, n; } frees[512]; static unsigned free_i, free_n;
U __real_func_0013EAD0(SIG);
U __wrap_func_0013EAD0(SIG) {
    unsigned k = free_i++ & 511; frees[k].p = a0; frees[k].caller = (U)(uintptr_t)__builtin_return_address(0); frees[k].n = ++free_n;
    return __real_func_0013EAD0(ARGS);
}
void dc_bad_call_hook(uint32_t obj) {
    printf("SQCHK bad call on %08lx: Squirrel frees of it among the last %u:\n", (unsigned long)obj, free_n < 512 ? free_n : 512);
    for (unsigned k = 0; k < 512; k++)
        if (frees[k].p && frees[k].p <= obj && obj < frees[k].p + 0x40)
            printf("SQCHK   free #%lu p %08lx caller %08lx\n", (unsigned long)frees[k].n, (unsigned long)frees[k].p, (unsigned long)frees[k].caller);
}
#endif
