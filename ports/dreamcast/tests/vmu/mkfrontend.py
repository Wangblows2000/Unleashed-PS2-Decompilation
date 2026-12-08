#!/usr/bin/env python3
"""Build a private copy of the flycast headless frontend for the VMU tests (the shared harness binary is untouched).
The stock frontend only sets controller port 0, so flycast's libretro core never configures expansion slots
(update_variables(false) waits until all four ports are set): no VMU is ever attached. This copy
  1. sets ports 1-3 to RETRO_DEVICE_NONE after port 0 (env FC_JOYPADS=N: controllers in the first N ports, e.g. 2 for
     a VMU in B1), so the reicast_device_portN_slotM options take effect
     (default A1 = VMU, A2 = vibration pack), and
  2. adds --opt-at FIELD:key=value (repeatable): change a core option at an emulated field and report
     RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE, e.g. reicast_device_port1_slot1=None to pull the VMU, =VMU to plug it in;
  3. adds --opt-on-serial 'TEXT|key=value' (repeatable, each fires once): the same, when a serial-console line
     contains TEXT (exact synchronisation with the test program).
This machine has no EGL/libpng development packages: the Khronos headers come from flycast's bundled SDL copy,
libEGL.so.1 is linked by path, and write_png() is replaced by a zlib one (compress2 + crc32) writing the same PNG as
the stock libpng one (8-bit RGBA, non-interlaced); save_png() and its callers (--png-every, --png-at, --png-ram,
last.png at exit) are the stock code, untouched. The binary is replaced atomically (concurrent builds/runs are safe).
usage: mkfrontend.py <flycast source dir> <frontend.c> <out binary>"""
import os, re, subprocess, sys
fc, src, out = sys.argv[1:4]
s = open(src).read()
def rep(old, new):
    global s
    assert s.count(old) == 1, old
    s = s.replace(old, new)
rep('#include <png.h>\n', '#include <zlib.h>\n')
PNG = r"""static void png_be32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; }
static void png_chunk(FILE *f, const char *t, const uint8_t *d, uint32_t n)
{
    uint8_t b[4]; uLong c = crc32(0, (const Bytef *)t, 4);
    if (n) c = crc32(c, d, n);
    png_be32(b, n); fwrite(b, 1, 4, f); fwrite(t, 1, 4, f); if (n) fwrite(d, 1, n, f);
    png_be32(b, (uint32_t)c); fwrite(b, 1, 4, f);
}
static int write_png(const char *path, const uint8_t *rgba, unsigned w, unsigned h)   /* zlib: 8-bit RGBA like libpng's */
{
    size_t rn = (size_t)w * 4 + 1, n = rn * h; uLongf zn = compressBound(n);
    uint8_t *raw = malloc(n), *z = malloc(zn), ih[13]; FILE *f; int rc = -1;
    if (raw && z) {
        for (unsigned y = 0; y < h; y++) { raw[y * rn] = 0; memcpy(raw + y * rn + 1, rgba + (size_t)y * w * 4, (size_t)w * 4); }
        if (compress2(z, &zn, raw, n, Z_DEFAULT_COMPRESSION) == Z_OK && (f = fopen(path, "wb"))) {
            fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
            png_be32(ih, w); png_be32(ih + 4, h); ih[8] = 8; ih[9] = 6; ih[10] = ih[11] = ih[12] = 0;
            png_chunk(f, "IHDR", ih, 13); png_chunk(f, "IDAT", z, (uint32_t)zn); png_chunk(f, "IEND", NULL, 0);
            rc = ferror(f) ? -1 : 0;
            if (fclose(f)) rc = -1;
        }
    }
    free(raw); free(z);
    return rc;
}
"""
s, n = re.subn(r'static int write_png\(const char \*path, const uint8_t \*rgba, unsigned w, unsigned h\)\n\{.*?\n\}\n',
              lambda m: PNG, s, flags=re.S)
assert n == 1
rep('static const char *g_defk[256];',
    'static long g_optat_f[32]; static char *g_optat_kv[32]; static int g_noptat, g_var_updated;   /* --opt-at */\n'
    'static char *g_oos_txt[32], *g_oos_kv[32]; static int g_noos, g_oos_done[32];   /* --opt-on-serial */\n'
    'static const char *g_defk[256];')
rep('static uintptr_t get_fb(void)',
    'static void set_opt_kv(const char *kv0, const char *why)\n'
    '{\n'
    '    char *kv = strdup(kv0), *e = strchr(kv, \'=\'); int j; *e = 0;\n'
    '    for (j = 0; j < g_nopt && strcmp(g_optk[j], kv); j++) ;\n'
    '    if (j < MAX_OPTS) { g_optk[j] = kv; g_optv[j] = e + 1; if (j == g_nopt) g_nopt++; g_var_updated = 1; }\n'
    '    logf_("[harness] field %ld (%s): option %s = %s\\n", g_field, why, kv, e + 1);\n'
    '}\n'
    'static uintptr_t get_fb(void)')
rep('case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: *(bool *)data = false; return true;',
    'case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: *(bool *)data = g_var_updated; g_var_updated = 0; return true;')
rep('        else if (ARG("--pad")) g_pad_path = argv[++i];',
    '        else if (ARG("--opt-at")) { char *a = strdup(argv[++i]), *c = strchr(a, \':\'); if (!c || !strchr(c, \'=\') || g_noptat >= 32) usage();\n'
    '            *c = 0; g_optat_f[g_noptat] = strtol(a, NULL, 0); g_optat_kv[g_noptat++] = c + 1; }\n'
    '        else if (ARG("--opt-on-serial")) { char *a = strdup(argv[++i]), *c = strchr(a, \'|\'); if (!c || !strchr(c, \'=\') || g_noos >= 32) usage();\n'
    '            *c = 0; g_oos_txt[g_noos] = a; g_oos_kv[g_noos++] = c + 1; }\n'
    '        else if (ARG("--pad")) g_pad_path = argv[++i];')
rep('if (g_until_serial && strstr(g_serial_tail, g_until_serial)) {',
    'for (int k = 0; k < g_noos; k++) if (!g_oos_done[k] && strstr(g_serial_tail, g_oos_txt[k])) { g_oos_done[k] = 1; set_opt_kv(g_oos_kv[k], "serial"); }\n'
    '                if (g_until_serial && strstr(g_serial_tail, g_until_serial)) {')
rep('    p_retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);',
    '    p_retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);\n'
    '    { const char *jp = getenv("FC_JOYPADS"); unsigned nj = jp ? (unsigned)atoi(jp) : 1;   /* controllers in A..D */\n'
    '      for (unsigned p = 1; p < 4; p++) p_retro_set_controller_port_device(p, p < nj ? RETRO_DEVICE_JOYPAD : RETRO_DEVICE_NONE); }')
rep('        p_retro_run();\n',
    '        for (int k = 0; k < g_noptat; k++) if (g_optat_f[k] == g_field) set_opt_kv(g_optat_kv[k], "field");\n'
    '        p_retro_run();\n')
tmp = '%s.tmp%d' % (out, os.getpid())
open(tmp + '.c', 'w').write(s)
subprocess.check_call(['cc', '-O2', '-Wall', '-Wno-unused-parameter', '-std=gnu11',
                       '-I' + fc + '/core/deps/libretro-common/include', '-I' + fc + '/core/deps/SDL/src/video/khronos',
                       '-o', tmp, tmp + '.c', '-ldl', '/usr/lib/x86_64-linux-gnu/libEGL.so.1', '-lz', '-lm'])
os.replace(tmp + '.c', out + '.c'); os.replace(tmp, out)
