/* Scripted controller input for the flycast headless frontend (tools/input/mkfrontend.py includes this file into a
 * private copy of frontend.c). Input enters the emulated Dreamcast through the libretro input callbacks, i.e. the
 * real Maple bus: KOS maple driver -> src/platform/dc_rpc_pad.c -> padman frames -> the game's own libpad.
 *
 * --input FILE: one step per line, run in order; each step starts when the previous one finished.
 *   F n                      wait n fields
 *   B mask lx ly lt rt       pad state: RetroPad bit mask (hex; B=DC A, A=DC B, Y=DC X, X=DC Y, START, D-pad,
 *                            L=DC C, R=DC Z, SELECT=DC D), left stick lx/ly in KOS units (-128..127, 0 = centre),
 *                            triggers lt/rt 0..255 (the DC controller's own values, exact with 0% deadzone)
 *   S tmo r|s TEXT           wait until a serial line (after the last matched one) contains TEXT (s) or matches
 *                            the POSIX extended regex TEXT (r); timeout tmo fields -> run stops, result "timeout"
 *   R tmo port lo hi         wait for a vibration event on port with strength in [lo, hi] (0..65535)
 *   M tmo addr[,off..] op v  wait until a 32-bit word of emulated RAM compares op (== != >= <= & !& in) with v (in:
 *                            bit `word` of v is set, i.e. the word is one of a set of small ids); addr is
 *                            a PS2 virtual address (game data, translated with the "UTLB n va X pa Y SIZE" and
 *                            "psmem: mapped N KiB at 0xVA (phys 0xPA)" lines the port prints; demand-backed (ANON)
 *                            PS2 memory through its live page table ("vmem: anon table" lines, in_anon_pa; an
 *                            untouched page is unmapped); the PS2 malloc heap
 *                            from 0xA00000 with the "psmem: heap" line, in_heap_pa; the EE uncached views
 *                            0x2xxxxxxx / 0x3xxxxxxx read as the cached address) or a DC address (0x0C/0x8C/0xAC...);
 *                            each ,off dereferences: v = word(v + off)
 *   U tmo period mask STEP   until the condition STEP (an S, R or M step; its own timeout ignored) holds, press the
 *                            RetroPad buttons mask for period/2 fields, release them for period/2, repeat
 *   V tmo period mask STEP   as U, but the timeout is soft: logged ("soft timeout") and the script goes on (long
 *                            blind play segments that end on a condition or after tmo fields)
 *   P name                   PNG of the last presented picture -> OUT/name.png
 *   O key=value              change a core option now (e.g. reicast_device_port1_slot1=None pulls the VMU)
 *   L text                   mark in input.log
 *   X                        stop the run (result "end")
 *   W addr[,off..] v         poke: write the 32-bit word v (hex) to emulated RAM (same addressing as M; each ,off
 *                            dereferences first: target = word(target) + off). Unmapped -> run stops, "poke_failed"
 *   T addr[,off..] name      trace: from now on log the word to OUT/memtrace.csv (field,name,value) whenever it changes
 *   D name                   dump the whole emulated main RAM (0x0C000000.., g_ram_n bytes) -> OUT/name.ram
 * OUT/serial_fields.txt: one line per serial line, "field<TAB>line" (the field the frontend read it in).
 * Log: OUT/input.log (every step with its field, vibration events, timeouts); harness.txt gets input_* keys. */
#include <regex.h>
#include <zlib.h>

typedef struct in_step { char op; long a, b; long c, d, e; char *txt; regex_t re; int is_re; char cmp[3]; uint32_t chain[8]; int nchain; struct in_step *sub; char *raw; long done; } in_step;
static in_step *g_in; static int g_nin, g_in_i, g_have_input;
static long g_in_t0;                                   /* field the current step started */
static uint16_t g_in_mask; static int g_in_lx, g_in_ly, g_in_lt, g_in_rt;
static char **g_lines; static int g_nlines, g_cap_lines, g_line_cur;
typedef struct { long field; unsigned port, effect, strength; } in_rumble;
static in_rumble g_rum[8192]; static int g_nrum, g_rum_cur; static unsigned g_rum_last[4][2];
static FILE *g_inlog;
static const char *g_in_result = "none";
static long g_in_fail_step = -1;
typedef struct { uint32_t va, pa, size; int key; } in_map;      /* key: UTLB entry number, -1 for psmem lines */
static in_map g_map[128]; static int g_nmap;
static uint8_t *g_ram; static size_t g_ram_n;
typedef struct { uint32_t chain[8]; int nchain; char name[32]; uint32_t last; int have; } in_trace;
static in_trace g_tr[16]; static int g_ntr; static FILE *g_trlog, *g_sflog;
static uint32_t g_heap_va, g_heap_len;   /* PS2 heap from the psmem line (W/T addressing) */
/* ANON (src/mem/dc_vmem.c): "vmem: anon table va V size S shift K apt A" -- the region's page table (one physical
 * frame address per 1 << K bytes, 0 = not backed yet) at DC address A, read from the RAM snapshot at lookup time */
typedef struct { uint32_t va, size, shift, apt; } in_anon;
static in_anon g_anon[8]; static int g_nanon;

static void inlogf(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    if (g_inlog) { vfprintf(g_inlog, fmt, ap); fflush(g_inlog); }
    va_end(ap);
}

/* ---- PNG (zlib; this machine has no libpng headers) ---- */
static void png_be32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void png_chunk(FILE *f, const char *t, const uint8_t *d, uint32_t n) {
    uint8_t b[4]; uint32_t c;
    png_be32(b, n); fwrite(b, 1, 4, f); fwrite(t, 1, 4, f); if (n) fwrite(d, 1, n, f);
    c = crc32(0, (const Bytef *)t, 4); if (n) c = crc32(c, d, n);
    png_be32(b, c); fwrite(b, 1, 4, f);
}
static int write_png(const char *path, const uint8_t *rgba, unsigned w, unsigned h) {
    size_t rn = (size_t)w * 3 + 1, n = rn * h;
    uLongf zn = compressBound(n);
    uint8_t *raw = malloc(n), *z = malloc(zn), ih[13];
    FILE *f = fopen(path, "wb");
    if (!raw || !z || !f) { free(raw); free(z); if (f) fclose(f); return -1; }
    for (unsigned y = 0; y < h; y++) {
        uint8_t *o = raw + y * rn; const uint8_t *s = rgba + (size_t)y * w * 4;
        *o++ = 0;
        for (unsigned x = 0; x < w; x++, s += 4) { *o++ = s[0]; *o++ = s[1]; *o++ = s[2]; }
    }
    compress2(z, &zn, raw, n, 6);
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    png_be32(ih, w); png_be32(ih + 4, h); ih[8] = 8; ih[9] = 2; ih[10] = ih[11] = ih[12] = 0;
    png_chunk(f, "IHDR", ih, 13); png_chunk(f, "IDAT", z, (uint32_t)zn); png_chunk(f, "IEND", NULL, 0);
    fclose(f); free(raw); free(z);
    return 0;
}

/* ---- serial lines (kept for S steps) and address map ---- */
static void in_map_add(int key, uint32_t va, uint32_t pa, uint32_t size) {
    int i;
    for (i = 0; i < g_nmap; i++) if ((key >= 0 && g_map[i].key == key) || (key < 0 && g_map[i].key < 0 && g_map[i].va == va)) break;
    if (i == g_nmap) { if (g_nmap == 128) return; g_nmap++; }
    g_map[i].va = va; g_map[i].pa = pa & 0x1FFFFFFFu; g_map[i].size = size; g_map[i].key = key;
}
static void in_serial_line(const char *s) {
    unsigned n, va, pa, kb; char unit[8];
    if (g_nlines == g_cap_lines) { g_cap_lines = g_cap_lines ? g_cap_lines * 2 : 4096; g_lines = realloc(g_lines, sizeof *g_lines * g_cap_lines); }
    g_lines[g_nlines++] = strdup(s);
    if (!g_sflog) { char p[1024]; snprintf(p, sizeof p, "%s/serial_fields.txt", g_out); g_sflog = fopen(p, "w"); }
    if (g_sflog) fprintf(g_sflog, "%ld\t%s\n", g_field, s);
    if (!strncmp(s, "FAULT:", 6)) {                         /* the first CPU fault: the whole RAM as it stands -> OUT/fault.ram */
        static int done; char p[1024]; FILE *f; snprintf(p, sizeof p, "%s/fault.ram", g_out);
        if (!done++ && g_ram && (f = fopen(p, "wb"))) { fwrite(g_ram, 1, g_ram_n, f); fclose(f); }
    }
    if (sscanf(s, "UTLB %u va %x pa %x %7s", &n, &va, &pa, unit) == 4) {
        uint32_t sz = !strcmp(unit, "1M") ? 1u << 20 : !strcmp(unit, "64K") ? 1u << 16 : !strcmp(unit, "4K") ? 1u << 12 : 1u << 10;
        in_map_add((int)n, va, pa, sz);
    } else if (sscanf(s, "psmem: mapped %u KiB at %x (phys %x)", &kb, &va, &pa) == 3) in_map_add(-1, va, pa, kb << 10);
    else if (sscanf(s, "vmem: anon table va %x size %x shift %u apt %x", &va, &kb, &n, &pa) == 4 && n >= 10 && n <= 20) {
        int i;
        for (i = 0; i < g_nanon && g_anon[i].va != va; i++) ;
        if (i < 8) { g_anon[i].va = va; g_anon[i].size = kb; g_anon[i].shift = n; g_anon[i].apt = pa & 0x1FFFFFFFu; if (i == g_nanon) g_nanon++; }
    }
    else if (sscanf(s, "psmem: heap %u MiB (1 reclaimed from the text page) + %u x 64 KiB at PS2 %x", &n, &kb, &va) == 3) {
        g_heap_va = va; g_heap_len = (n << 20) + (kb << 16);
    }
}
/* M/W/T: the PS2 heap (src/platform/dc_psmem.c layout, not in the UTLB dump): "psmem: heap N MiB ... + T x 64 KiB at
 * PS2 HI" + "psmem: mapped S KiB at LO (phys P)": heap page 0 [HI, HI+1M) = the window's reclaimed text page (P), heap
 * pages 1.. [HI+1M, HI + N MiB + T x 64 KiB) = P + S onwards. */
static int in_heap_pa(uint32_t a, uint32_t *pa) {
    uint32_t wpa = 0, wsz = 0;
    for (int i = 0; i < g_nmap; i++) if (g_map[i].key < 0) { wpa = g_map[i].pa; wsz = g_map[i].size; }
    if (!g_heap_len || !wsz || a < g_heap_va || a - g_heap_va >= g_heap_len) return 0;
    *pa = a - g_heap_va < 0x100000u ? wpa + (a - g_heap_va) : wpa + wsz + (a - g_heap_va - 0x100000u);
    return 1;
}
static int in_anon_pa(uint32_t a, uint32_t *pa) {   /* -1: not ANON, 0: ANON page not backed, 1: *pa */
    for (int i = 0; i < g_nanon; i++) {
        const in_anon *r = &g_anon[i];
        if (a < r->va || a - r->va >= r->size) continue;
        uint32_t e = r->apt + ((a - r->va) >> r->shift) * 4, w;
        if (!g_ram || e < 0x0C000000u || (size_t)(e - 0x0C000000u) + 4 > g_ram_n) return 0;
        memcpy(&w, g_ram + (e - 0x0C000000u), 4);
        if (!w) return 0;
        *pa = (w & 0x1FFFFFFFu) + ((a - r->va) & ((1u << r->shift) - 1));
        return 1;
    }
    return -1;
}
static int in_ram_off(uint32_t a, uint32_t *off) {   /* emulated address -> offset into g_ram; 0 = unmapped */
    uint32_t pa = 0; int ok = 0;
    if ((a >> 28) == 2 || (a >> 28) == 3) a &= 0x0FFFFFFFu;   /* EE uncached / uncached-accelerated views */
    int an = (a >> 28) ? -1 : in_anon_pa(a, &pa);   /* ANON: the live page table, before the startup UTLB dump */
    if (an == 0) return 0;
    if (an > 0) ok = 1;
    else if (a >= 0x0C000000u && (a & 0x1FFFFFFFu) >= 0x0C000000u && (a & 0x1FFFFFFFu) < 0x10000000u) { pa = a & 0x1FFFFFFFu; ok = 1; }
    else for (int i = g_nmap - 1; i >= 0; i--)   /* UTLB entries first (newest dump), then psmem lines */
        if (a >= g_map[i].va && a - g_map[i].va < g_map[i].size) { pa = g_map[i].pa + (a - g_map[i].va); ok = 1; break; }
    if (!ok) ok = in_heap_pa(a, &pa);
    if (!ok || pa < 0x0C000000u || !g_ram || (size_t)(pa - 0x0C000000u) + 4 > g_ram_n) return 0;
    *off = pa - 0x0C000000u;
    return 1;
}
static int in_read32x(uint32_t a, uint32_t *v) {   /* M/W/T reads: window, UTLB dump, heap (e.g. MTitle) */
    uint32_t off;
    if (!in_ram_off(a, &off)) return 0;
    memcpy(v, g_ram + off, 4); return 1;
}
static int in_chain_target(const uint32_t *ch, int n, uint32_t *t) {   /* W/T: follow ,off pointers */
    uint32_t v = ch[0];
    for (int k = 1; k < n; k++) { uint32_t w; if (!in_read32x(v, &w)) return 0; v = w + ch[k]; }
    *t = v; return 1;
}
static void in_trace_tick(void) {
    for (int i = 0; i < g_ntr; i++) {
        uint32_t t, v; in_trace *r = &g_tr[i];
        if (!in_chain_target(r->chain, r->nchain, &t) || !in_read32x(t, &v)) continue;
        if (r->have && v == r->last) continue;
        r->last = v; r->have = 1;
        if (g_trlog) { fprintf(g_trlog, "%ld,%s,%u\n", g_field, r->name, (unsigned)v); }
    }
}

/* ---- vibration (libretro rumble interface: flycast sends strength = 65535 * power on every SetCondition) ---- */
static bool in_rumble_cb(unsigned port, enum retro_rumble_effect effect, uint16_t strength) {
    if (port < 4 && effect < 2 && g_rum_last[port][effect] != strength) {
        g_rum_last[port][effect] = strength;
        if (g_nrum < 8192) { g_rum[g_nrum].field = g_field; g_rum[g_nrum].port = port; g_rum[g_nrum].effect = effect; g_rum[g_nrum].strength = strength; g_nrum++; }
        inlogf("field %ld rumble port %u %s %u\n", g_field, port, effect ? "weak" : "strong", strength);
    }
    return true;
}

/* ---- script ---- */
static int in_parse(char *s, in_step *st) {   /* 0 ok */
    int n = 0;
    while (*s == ' ') s++;
    memset(st, 0, sizeof *st); st->op = *s++;
    switch (st->op) {
    case 'F': st->a = strtol(s, NULL, 0); return 0;
    case 'B': { unsigned m; int lx, ly, lt, rt;
        if (sscanf(s, "%x %d %d %d %d", &m, &lx, &ly, &lt, &rt) != 5) return -1;
        st->a = m; st->b = lx; st->c = ly; st->d = lt; st->e = rt; return 0; }
    case 'S': { char mode; if (sscanf(s, "%ld %c %n", &st->a, &mode, &n) < 2 || !n) return -1;
        st->txt = strdup(s + n); st->is_re = mode == 'r';
        return st->is_re && regcomp(&st->re, st->txt, REG_EXTENDED | REG_NOSUB) ? -1 : 0; }
    case 'R': return sscanf(s, "%ld %ld %ld %ld", &st->a, &st->b, &st->c, &st->d) == 4 ? 0 : -1;
    case 'M': { char ch[256], op[3]; unsigned long v;
        if (sscanf(s, "%ld %255s %2s %lx", &st->a, ch, op, &v) != 4) return -1;
        for (char *t = strtok(ch, ","); t && st->nchain < 8; t = strtok(NULL, ",")) st->chain[st->nchain++] = (uint32_t)strtoul(t, NULL, 0);
        memcpy(st->cmp, op, 3); st->b = (long)v; return 0; }
    case 'U': case 'V': { unsigned m;
        if (sscanf(s, "%ld %ld %x %n", &st->a, &st->b, &m, &n) < 3 || !n || st->b < 2) return -1;
        st->c = m; st->sub = calloc(1, sizeof *st->sub);
        if (in_parse(s + n, st->sub) || !strchr("SRM", st->sub->op)) return -1;
        return 0; }
    case 'P': case 'O': case 'L': case 'D': while (*s == ' ') s++; st->txt = strdup(s); return *st->txt ? 0 : -1;
    case 'X': return 0;
    case 'W': case 'T': { char ch[256], nm[64]; unsigned long v = 0;
        if (st->op == 'W' ? sscanf(s, "%255s %lx", ch, &v) != 2 : sscanf(s, "%255s %63s", ch, nm) != 2) return -1;
        for (char *t = strtok(ch, ","); t && st->nchain < 8; t = strtok(NULL, ",")) st->chain[st->nchain++] = (uint32_t)strtoul(t, NULL, 0);
        st->b = (long)v; if (st->op == 'T') st->txt = strdup(nm);
        return st->nchain ? 0 : -1; }
    }
    return -1;
}
static int in_load(const char *path) {
    FILE *f = fopen(path, "r"); char line[1024]; int ln = 0;
    if (!f) { perror(path); return -1; }
    while (fgets(line, sizeof line, f)) {
        char *s = line, *e; in_step st;
        ln++;
        e = s + strlen(s); while (e > s && (e[-1] == '\n' || e[-1] == '\r')) *--e = 0;
        while (*s == ' ') s++;
        if (!*s || *s == '#') continue;
        char *raw = strdup(s);
        if (in_parse(s, &st)) { fprintf(stderr, "%s:%d: bad step: %s\n", path, ln, line); fclose(f); return -1; }
        g_in = realloc(g_in, sizeof *g_in * (g_nin + 1)); st.raw = raw; g_in[g_nin++] = st;
    }
    fclose(f);
    g_have_input = 1;
    return 0;
}
static int in_cmp(uint32_t v, const char *op, uint32_t w) {
    if (!strcmp(op, "==")) return v == w;
    if (!strcmp(op, "!=")) return v != w;
    if (!strcmp(op, ">=")) return v >= w;
    if (!strcmp(op, "<=")) return v <= w;
    if (!strcmp(op, "&")) return (v & w) != 0;
    if (!strcmp(op, "!&")) return (v & w) == 0;
    if (!strcmp(op, "in")) return v < 32 && ((w >> v) & 1);
    return 0;
}
static void set_opt_kv(const char *kv0, const char *why);
static void in_timeout(in_step *s, const char *what) {
    inlogf("field %ld step %d TIMEOUT after %ld fields waiting for %s\n", g_field, g_in_i + 1, g_field - g_in_t0, what);
    logf_("[input] field %ld: step %d timed out waiting for %s\n", g_field, g_in_i + 1, what);
    g_in_result = "timeout"; g_in_fail_step = g_in_i + 1; g_stop = 1; g_stop_reason = "input_timeout";
    (void)s;
}
/* S/R/M condition: 1 = holds (cursor advanced), 0 = not yet; what = description for a timeout */
static int in_cond(in_step *s, char *what, size_t wn) {
    if (s->op == 'S') {
        for (int k = g_line_cur; k < g_nlines; k++)
            if (s->is_re ? !regexec(&s->re, g_lines[k], 0, NULL, 0) : strstr(g_lines[k], s->txt) != NULL) {
                inlogf("field %ld serial match: %s\n", g_field, g_lines[k]);
                g_line_cur = k + 1;
                return 1;
            }
        snprintf(what, wn, "serial '%s'", s->txt);
        return 0;
    }
    if (s->op == 'R') {
        for (int k = g_rum_cur; k < g_nrum; k++)
            if (g_rum[k].port == (unsigned)s->b && (long)g_rum[k].strength >= s->c && (long)g_rum[k].strength <= s->d) { g_rum_cur = k + 1; return 1; }
        snprintf(what, wn, "vibration port %ld in [%ld,%ld]", s->b, s->c, s->d);
        return 0;
    }
    {   /* M */
        uint32_t v = s->chain[0]; int ok = in_read32x(v, &v);
        for (int k = 1; ok && k < s->nchain; k++) ok = in_read32x(v + s->chain[k], &v);
        if (ok && in_cmp(v, s->cmp, (uint32_t)s->b)) { inlogf("field %ld memory 0x%08x %s 0x%lx\n", g_field, (unsigned)v, s->cmp, (unsigned long)(uint32_t)s->b); return 1; }
        snprintf(what, wn, "memory 0x%08x %s 0x%lx (last %s 0x%08x)", (unsigned)s->chain[0], s->cmp, (unsigned long)(uint32_t)s->b, ok ? "value" : "unmapped", (unsigned)v);
        return 0;
    }
}
static uint16_t g_in_base;                             /* pad mask set by the last B step (U pulses on top of it) */
static void st_step(const in_step *s); static void st_field(void);   /* state.c */
/* run steps due at this field (called before retro_run, after the previous field's serial lines were read) */
static void in_tick(void) {
    if (g_ntr) in_trace_tick();
    if ((g_field & 63) == 0) { if (g_trlog) fflush(g_trlog); if (g_sflog) fflush(g_sflog); }
    st_field();
    while (g_have_input && g_in_i < g_nin && !g_stop) {
        in_step *s = &g_in[g_in_i];
        st_step(s); if (g_stop) break;
        long el = g_field - g_in_t0;
        char what[300];
        switch (s->op) {
        case 'F': if (el < s->a) return; break;
        case 'B': g_in_base = g_in_mask = (uint16_t)s->a; g_in_lx = (int)s->b; g_in_ly = (int)s->c; g_in_lt = (int)s->d; g_in_rt = (int)s->e; break;
        case 'S': case 'R': case 'M':
            if (!in_cond(s, what, sizeof what)) { if (el >= s->a) in_timeout(s, what); return; }
            break;
        case 'U': case 'V':
            if (!in_cond(s->sub, what, sizeof what)) {
                if (el >= s->a && s->op == 'V') {
                    g_in_mask = g_in_base;
                    inlogf("field %ld press-until soft timeout after %ld fields (%s)\n", g_field, el, what);
                    break;
                }
                if (el >= s->a) { in_timeout(s, what); return; }
                g_in_mask = (uint16_t)(g_in_base | ((el % s->b) < s->b / 2 ? (uint16_t)s->c : 0));
                return;
            }
            g_in_mask = g_in_base;
            inlogf("field %ld press-until done after %ld fields (%ld presses)\n", g_field, el, el / s->b + 1);
            break;
        case 'P': save_png(s->txt); break;
        case 'O': set_opt_kv(s->txt, "input"); break;
        case 'L': inlogf("field %ld mark %s\n", g_field, s->txt); break;
        case 'D': { char p[1024]; FILE *f; snprintf(p, sizeof p, "%s/%s.ram", g_out, s->txt);
            size_t n = (g_ram && (f = fopen(p, "wb"))) ? fwrite(g_ram, 1, g_ram_n, f) : 0;
            if (n) fclose(f);
            inlogf("field %ld dump %s.ram %zu bytes\n", g_field, s->txt, n); break; }
        case 'X': g_stop = 1; g_stop_reason = "input_end"; g_in_result = "end"; break;
        case 'W': { uint32_t t, off, v = (uint32_t)s->b;
            if (!in_chain_target(s->chain, s->nchain, &t) || !in_ram_off(t, &off)) {
                inlogf("field %ld step %d POKE FAILED 0x%08x (unmapped)\n", g_field, g_in_i + 1, (unsigned)s->chain[0]);
                logf_("[input] field %ld: step %d poke of unmapped 0x%08x\n", g_field, g_in_i + 1, (unsigned)s->chain[0]);
                g_in_result = "poke_failed"; g_in_fail_step = g_in_i + 1; g_stop = 1; g_stop_reason = "input_poke"; return;
            }
            memcpy(g_ram + off, &v, 4);
            inlogf("field %ld poke 0x%08x = 0x%08x\n", g_field, (unsigned)t, (unsigned)v);
            break; }
        case 'T':
            if (g_ntr < 16) {
                in_trace *r = &g_tr[g_ntr++];
                memcpy(r->chain, s->chain, sizeof r->chain); r->nchain = s->nchain;
                snprintf(r->name, sizeof r->name, "%s", s->txt); r->have = 0;
                if (!g_trlog) { char p[1024]; snprintf(p, sizeof p, "%s/memtrace.csv", g_out); g_trlog = fopen(p, "w"); if (g_trlog) fprintf(g_trlog, "field,name,value\n"); }
            }
            break;
        }
        if (s->op != 'L') inlogf("field %ld step %d %c done\n", g_field, g_in_i + 1, s->op);
        s->done = g_field; g_in_i++; g_in_t0 = g_field;
    }
    if (g_have_input && g_in_i == g_nin && !strcmp(g_in_result, "none")) g_in_result = "done";
}
static int16_t in_state(unsigned port, unsigned device, unsigned index, unsigned id) {
    if (port != 0) return 0;
    if (device == RETRO_DEVICE_JOYPAD) return id == RETRO_DEVICE_ID_JOYPAD_MASK ? (int16_t)g_in_mask : (int16_t)((g_in_mask >> id) & 1);
    if (device == RETRO_DEVICE_ANALOG) {
        if (index == RETRO_DEVICE_INDEX_ANALOG_LEFT) return (int16_t)((id == RETRO_DEVICE_ID_ANALOG_X ? g_in_lx : g_in_ly) * 256);
        if (index == RETRO_DEVICE_INDEX_ANALOG_BUTTON) {   /* core: byte = (2 * value) >> 8 */
            int t = id == RETRO_DEVICE_ID_JOYPAD_L2 ? g_in_lt : id == RETRO_DEVICE_ID_JOYPAD_R2 ? g_in_rt : 0;
            return (int16_t)(t ? t * 128 + 64 : 0);
        }
    }
    return 0;
}
