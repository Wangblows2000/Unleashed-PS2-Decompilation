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
        if (known[i] != t && check(known[i], "other", 0)) {
            printf("SQCHK ^ found during %s of table %08lx\n", who, t); reports++; dc_trace_dump(); known[i] = 0; return;
        }
    for (unsigned i = 0; i < nknown && i < NT; i++) if (known[i] == t) return;
    known[nknown++ % NT] = t;
}

U __wrap_func_0014B650(SIG) {   /* SQTable::Get(key, val) */
    around(a0, "get-pre"); U r = __real_func_0014B650(ARGS); around(a0, "get-post"); return r;
}
U __wrap_func_0014B7D0(SIG) {   /* SQTable::NewSlot(key, val) */
    around(a0, "newslot-pre"); U r = __real_func_0014B7D0(ARGS); around(a0, "newslot-post"); return r;
}
#endif
