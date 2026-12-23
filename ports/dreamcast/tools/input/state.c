/* Save states of the headless frontend (tools/input/mkfrontend.py includes this file after input_engine.c).
 * --save-state FILE --save-label LABEL   at the `mark` / `png` step LABEL (or "field:N"), between two fields: write FILE
 * --save-only                            stop there (stopped_by = state_saved)
 * --load-state FILE                      start from FILE instead of the console's reset
 * --state-ident TEXT                     one line that names core, disc, program and options (run_script.py). It is
 *                                        written into the file; a file with another one is refused.
 * FILE holds the core's own state (retro_serialize, zlib) and the harness's: the field number, the pad, every step that
 * ran, serial output, traces, vibration, frames.csv, the VMU image. A pad can start from it if its first steps that act on
 * the machine (F B S R M U V W) are the same as the ones that ran. OUT then looks like that of a full run: same field
 * numbers; the skipped part of frames.csv has wall_ms 0, that of audio.wav is silence, its PNGs are missing.
 * The two fields the core runs before it takes the state (it creates its devices in the first) are not counted. */
#include <sys/stat.h>
static const char *g_st_save, *g_st_label, *g_st_load, *g_st_ident = "";
static int g_st_only, g_st_warm, g_st_saved;
static long g_start_field;
static size_t (*p_st_size)(void); static bool (*p_st_get)(void *, size_t); static bool (*p_st_set)(const void *, size_t);
#define ST_MAGIC "DCFLYST1"
typedef struct { char *p; size_t n; } st_buf;
typedef struct {
    int64_t field; uint64_t wav, presented, changed, azero, ashort, along;
    uint16_t mask, base; int32_t lx, ly, lt, rt, line_cur, nrum, rum_cur; uint32_t rum_last[4][2]; uint32_t tail_n;
} st_harn;

static st_buf st_file(const char *path) {
    st_buf b = {NULL, 0}; FILE *f = fopen(path, "rb"); struct stat s;
    if (!f) return b;
    if (!fstat(fileno(f), &s) && (b.p = malloc((size_t)s.st_size + 1))) { b.n = fread(b.p, 1, (size_t)s.st_size, f); b.p[b.n] = 0; }
    fclose(f); return b;
}
static st_buf st_out(const char *name) { char p[1024]; snprintf(p, sizeof p, "%s/%s", g_out, name); return st_file(p); }
static int st_put(FILE *f, const char *tag, const void *p, size_t n) {
    char t[8] = {0}; uint64_t l = n; memcpy(t, tag, strlen(tag));
    return fwrite(t, 1, 8, f) == 8 && fwrite(&l, 1, 8, f) == 8 && fwrite(p ? p : "", 1, n, f) == n;
}
static int st_active(const in_step *s) { return !strchr("LTPD", s->op); }

static void st_write(void) {
    char tmp[1100], line[1400]; size_t n = p_st_size(); double t0 = now_s();
    void *raw = calloc(1, n); uLongf zn = compressBound(n); Bytef *z = malloc(zn);
    fflush(NULL);                                                  /* the CSVs, and the core's VMU file */
    snprintf(tmp, sizeof tmp, "%s.tmp%d", g_st_save, (int)getpid());
    FILE *f = fopen(tmp, "wb"); int ok = f && raw && z && p_st_get(raw, n);
    if (ok) {
        st_harn h; memset(&h, 0, sizeof h);
        h.field = g_field; h.wav = g_wav_frames; h.presented = g_presented_total; h.changed = g_changed_total;
        h.azero = g_audio_zero_fields; h.ashort = g_audio_short_fields; h.along = g_audio_long_fields;
        h.mask = g_in_mask; h.base = g_in_base; h.lx = g_in_lx; h.ly = g_in_ly; h.lt = g_in_lt; h.rt = g_in_rt;
        h.line_cur = g_line_cur; h.nrum = g_nrum; h.rum_cur = g_rum_cur; memcpy(h.rum_last, g_rum_last, sizeof h.rum_last); h.tail_n = (uint32_t)g_serial_tail_n;
        ok = fprintf(f, "%s\n%s\n", ST_MAGIC, g_st_ident) > 0 && st_put(f, "HARN", &h, sizeof h) && st_put(f, "RUMB", g_rum, sizeof g_rum[0] * (size_t)g_nrum)
             && st_put(f, "TAIL", g_serial_tail, g_serial_tail_n);
        char *steps = NULL; size_t sn = 0;                         /* "field<TAB>step" of every acting step that ran */
        for (int i = 0; i < g_in_i; i++) if (st_active(&g_in[i])) {
            int k = snprintf(line, sizeof line, "%ld\t%s\n", g_in[i].done, g_in[i].raw);
            steps = realloc(steps, sn + (size_t)k); memcpy(steps + sn, line, (size_t)k); sn += (size_t)k;
        }
        ok = ok && st_put(f, "STEP", steps, sn) && st_put(f, "TRAC", g_tr, sizeof g_tr[0] * (size_t)g_ntr);
        st_buf b;
        snprintf(line, sizeof line, "%s/dc/vmu_save_A1.bin", g_sysdir); b = st_file(line); ok = ok && st_put(f, "VMU", b.p, b.n); free(b.p);
        b = st_out("serial.txt"); ok = ok && st_put(f, "SERI", b.p, b.n); free(b.p);
        b = st_out("serial_fields.txt"); ok = ok && st_put(f, "SFLD", b.p, b.n); free(b.p);
        b = st_out("memtrace.csv"); ok = ok && st_put(f, "MEMT", b.p, b.n); free(b.p);
        b = st_out("frames.csv"); ok = ok && st_put(f, "CSV", b.p, b.n); free(b.p);
        uint64_t rn = n;
        ok = ok && compress2(z, &zn, raw, n, 1) == Z_OK && st_put(f, "RAWN", &rn, 8) && st_put(f, "CORE", z, zn) && st_put(f, "END", NULL, 0);
        free(steps);
    }
    if (f && fclose(f)) ok = 0;
    if (ok && rename(tmp, g_st_save)) ok = 0;
    if (!ok) unlink(tmp);
    inlogf("field %ld state %s %s\n", g_field, ok ? "saved" : "NOT SAVED", g_st_save);
    logf_("[state] field %ld: %s %s (%.1f s)\n", g_field, ok ? "saved" : "NOT SAVED", g_st_save, now_s() - t0);
    g_st_saved = ok;
    if (ok && getenv("FLYCAST_STATE_RELOAD")) {                     /* to test the core: take the state back at once */
        ok = p_st_set(raw, n); inlogf("field %ld state taken back: %d\n", g_field, ok);
    }
    if (!ok) { g_stop = 1; g_stop_reason = "state_failed"; g_in_result = "state_failed"; g_in_fail_step = g_in_i + 1; }
    else if (g_st_only) { g_stop = 1; g_stop_reason = "state_saved"; g_in_result = "end"; }
    free(raw); free(z);
}
/* before step i runs (in_tick) */
static void st_step(const in_step *s) {
    if (g_st_save && !g_st_saved && (s->op == 'L' || s->op == 'P') && !strcmp(s->txt, g_st_label)) st_write();
}
static void st_field(void) {
    if (g_st_save && !g_st_saved && !strncmp(g_st_label, "field:", 6) && g_field == strtol(g_st_label + 6, NULL, 0)) st_write();
}

static st_buf g_st; static char *g_st_body;
static st_buf st_get(const char *tag) {
    st_buf r = {NULL, 0}; char t[8] = {0}; uint64_t l; memcpy(t, tag, strlen(tag));
    for (char *p = g_st_body, *e = g_st.p + g_st.n; p + 16 <= e; p += 16 + l) {
        memcpy(&l, p + 8, 8);
        if (l > (uint64_t)(e - p - 16)) break;
        if (!memcmp(p, t, 8)) { r.p = p + 16; r.n = l; return r; }
    }
    return r;
}
static int st_die(const char *why, const char *more) { logf_("[state] %s refused: %s%s\n", g_st_load, why, more); return 1; }
/* before the core starts: check the file, put the VMU image in place. 0 ok */
static int st_open(void) {
    char p[1200], *e;
    g_st = st_file(g_st_load);
    if (g_st.n < sizeof ST_MAGIC || memcmp(g_st.p, ST_MAGIC "\n", sizeof ST_MAGIC)) return st_die("not a state file", "");
    e = memchr(g_st.p + sizeof ST_MAGIC, '\n', g_st.n - sizeof ST_MAGIC);
    if (!e) return st_die("cut short", "");
    *e = 0; g_st_body = e + 1;
    if (strcmp(g_st.p + sizeof ST_MAGIC, g_st_ident)) return st_die("other core, disc, program or options", "");
    if (st_get("HARN").n != sizeof(st_harn) || !st_get("END").p) return st_die("cut short", "");
    snprintf(p, sizeof p, "%s/dc/vmu_save_A1.bin", g_sysdir);
    if (!access(p, F_OK)) return st_die("the system directory already holds a VMU image: ", p);
    st_buf v = st_get("VMU");
    if (v.n) {
        FILE *f = fopen(p, "wb");
        if (!f || fwrite(v.p, 1, v.n, f) != v.n || fclose(f)) return st_die("cannot write ", p);
    }
    return 0;
}
static int st_line(char **p, char *end, char **s) {                 /* next line, NUL-terminated */
    if (*p >= end) return 0;
    char *e = memchr(*p, '\n', (size_t)(end - *p)); if (!e) return 0;
    *e = 0; *s = *p; *p = e + 1; return 1;
}
/* after the two warm-up fields. 0 ok */
static int st_restore(void) {
    st_harn h; st_buf b; char *p, *s, *q; uint64_t rn = 0; double t0 = now_s();
    memcpy(&h, st_get("HARN").p, sizeof h);
    /* the pad's steps against the ones that ran; marks and traces of that part count, PNGs and dumps cannot */
    b = st_get("STEP"); p = b.p; long fld = 0; int i = 0;
    st_buf tr = st_get("TRAC"); const in_trace *old = (const in_trace *)tr.p; int nold = (int)(tr.n / sizeof *old);
    while (st_line(&p, b.p + b.n, &s)) {
        q = strchr(s, '\t'); if (!q) return st_die("bad step list", "");
        *q++ = 0;
        for (; i < g_nin && !st_active(&g_in[i]); i++) {
            in_step *t = &g_in[i];
            if (t->op == 'L') inlogf("field %ld mark %s\n", fld, t->txt);
            else if (t->op == 'T' && g_ntr < 16) {
                in_trace *r = &g_tr[g_ntr++]; memset(r, 0, sizeof *r);
                memcpy(r->chain, t->chain, sizeof r->chain); r->nchain = t->nchain; snprintf(r->name, sizeof r->name, "%s", t->txt);
                for (int k = 0; k < nold; k++) { in_trace o; memcpy(&o, (const char *)old + sizeof o * (size_t)k, sizeof o);
                    if (o.nchain == r->nchain && !strcmp(o.name, r->name) && !memcmp(o.chain, r->chain, sizeof o.chain)) { r->last = o.last; r->have = o.have; } }
            } else inlogf("field %ld step %d %c %s skipped: before the state\n", fld, i + 1, t->op, t->txt);
        }
        if (i == g_nin || strcmp(g_in[i].raw, q)) {
            char m[700]; snprintf(m, sizeof m, "pad step %d is '%.200s', the state ran '%.200s'", i + 1, i < g_nin ? g_in[i].raw : "(end)", q);
            return st_die("the pad's first steps differ: ", m);
        }
        fld = strtol(s, NULL, 0); g_in[i].done = fld;
        inlogf("field %ld step %d %c done\n", fld, i + 1, g_in[i].op); i++;
    }
    /* the core */
    b = st_get("RAWN"); if (b.n == 8) memcpy(&rn, b.p, 8);
    b = st_get("CORE"); uLongf n = rn; void *raw = malloc(rn ? rn : 1);
    if (!raw || uncompress(raw, &n, (const Bytef *)b.p, b.n) != Z_OK || n != rn) return st_die("damaged", "");
    if (!p_st_set(raw, n)) return st_die("the core does not take it", "");
    free(raw);
    /* the harness */
    b = st_get("SFLD"); p = b.p;
    while (st_line(&p, b.p + b.n, &s)) { q = strchr(s, '\t'); if (q) { g_field = strtol(s, NULL, 0); in_serial_line(q + 1); } }
    b = st_get("SERI"); if (write(1, b.p, b.n) != (ssize_t)b.n) return st_die("cannot write ", "serial.txt");
    lseek(g_serial_rd, (off_t)b.n, SEEK_SET);
    b = st_get("TAIL"); memcpy(g_serial_tail, b.p, b.n); g_serial_tail_n = b.n;
    b = st_get("RUMB"); memcpy(g_rum, b.p, b.n); g_nrum = h.nrum; g_rum_cur = h.rum_cur; memcpy(g_rum_last, h.rum_last, sizeof h.rum_last);
    b = st_get("CSV"); p = b.p; st_line(&p, b.p + b.n, &s);          /* its header is written already */
    while (st_line(&p, b.p + b.n, &s)) { q = strrchr(s, ','); if (q) fprintf(g_csv, "%.*s,0.000\n", (int)(q - s), s); }
    if (g_ntr) {
        char path[1024]; snprintf(path, sizeof path, "%s/memtrace.csv", g_out); g_trlog = fopen(path, "w");
        b = st_get("MEMT"); p = b.p; int first = 1;
        if (!b.n) fprintf(g_trlog, "field,name,value\n");
        while (st_line(&p, b.p + b.n, &s)) {
            int keep = first; char *c = strchr(s, ','); first = 0;
            for (int k = 0; c && !keep && k < g_ntr; k++) { size_t l = strlen(g_tr[k].name); keep = g_tr[k].have && !strncmp(c + 1, g_tr[k].name, l) && c[1 + l] == ','; }
            if (keep) fprintf(g_trlog, "%s\n", s);
        }
    }
    g_line_cur = h.line_cur; g_in_mask = h.mask; g_in_base = h.base; g_in_lx = h.lx; g_in_ly = h.ly; g_in_lt = h.lt; g_in_rt = h.rt;
    g_wav_frames = h.wav; if (g_wav) fseek(g_wav, 44 + (long)h.wav * 4, SEEK_SET);
    g_presented_total = h.presented; g_changed_total = h.changed;
    g_audio_zero_fields = h.azero; g_audio_short_fields = h.ashort; g_audio_long_fields = h.along;
    g_in_i = i; g_in_t0 = g_start_field = h.field;
    inlogf("field %ld state loaded %s\n", g_start_field, g_st_load);
    logf_("[state] field %ld: loaded %s (%.1f s)\n", g_start_field, g_st_load, now_s() - t0);
    free(g_st.p); g_st.p = NULL;
    return 0;
}
