#!/usr/bin/env python3
"""Build the input-test copy of the flycast headless frontend (the shared harness binary stays untouched).
Changes against the stock frontend.c:
  1. --input FILE: scripted controller (tools/input/input_engine.c): field- or serial-marker-timed buttons, analogue
     stick and triggers through the libretro input callbacks (= the emulated Maple bus), PNG requests, core-option
     changes, waits on serial text / vibration events / emulated-RAM words, timeouts -> OUT/input.log, harness.txt.
  2. Ports 1-3 are set to RETRO_DEVICE_NONE after port 0, so flycast configures the expansion slots
     (reicast_device_port1_slot1/2: default VMU in A1, vibration pack in A2). The stock frontend attaches none.
  3. RETRO_ENVIRONMENT_GET_RUMBLE_INTERFACE: vibration pack commands are logged (strength = 65535 * power).
  4. PNG written with zlib (this machine has no libpng headers); GET_VARIABLE_UPDATE reports option changes.
  5. --device0 N: libretro device id for port A (default RETRO_DEVICE_JOYPAD = stock controller; 0xA01 = flycast's
     "Full Controller" with C/D/Z, 0x401 arcade stick, 0x201 twin stick).
usage: mkfrontend.py <flycast source dir> <frontend.c> <out binary>"""
import os, re, subprocess, sys
fc, src, out = sys.argv[1:4]
engine = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'input_engine.c')
s = open(src).read()
def rep(old, new):
    global s
    assert s.count(old) == 1, old
    s = s.replace(old, new)
rep('#include <png.h>\n', '')
rep('static const char *g_defk[256];',
    'static const char *g_in_path;   /* --input */\n'
    'static unsigned g_dev0 = RETRO_DEVICE_JOYPAD;   /* --device0 */\n'
    'static int g_var_updated;\n'
    'static bool in_rumble_cb(unsigned port, enum retro_rumble_effect effect, uint16_t strength);\n'
    'static void inlogf(const char *fmt, ...);\n'
    'static const char *g_defk[256];')
s, n = re.subn(r'static int write_png\(const char \*path, const uint8_t \*rgba, unsigned w, unsigned h\)\n\{.*?\n\}\n',
               'static void save_png(const char *tag);\n#include "%s"\n' % engine, s, flags=re.S)
assert n == 1
rep('static uintptr_t get_fb(void)',
    'static void set_opt_kv(const char *kv0, const char *why)\n'
    '{\n'
    '    char *kv = strdup(kv0), *e = strchr(kv, \'=\'); int j;\n'
    '    if (!e) { logf_("[harness] bad option %s\\n", kv0); return; }\n'
    '    *e = 0;\n'
    '    for (j = 0; j < g_nopt && strcmp(g_optk[j], kv); j++) ;\n'
    '    if (j < MAX_OPTS) { g_optk[j] = kv; g_optv[j] = e + 1; if (j == g_nopt) g_nopt++; g_var_updated = 1; }\n'
    '    logf_("[harness] field %ld (%s): option %s = %s\\n", g_field, why, kv, e + 1);\n'
    '    inlogf("field %ld option %s = %s\\n", g_field, kv, e + 1);\n'
    '}\n'
    'static uintptr_t get_fb(void)')
rep('case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: *(bool *)data = false; return true;',
    'case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE: *(bool *)data = g_var_updated; g_var_updated = 0; return true;\n'
    '    case RETRO_ENVIRONMENT_GET_RUMBLE_INTERFACE: ((struct retro_rumble_interface *)data)->set_rumble_state = in_rumble_cb; return true;')
rep('    if (port != 0) return 0;\n    int16_t bits = map_saturn_bits(g_pad_bits);',
    '    if (g_have_input) return in_state(port, device, index, id);\n'
    '    if (port != 0) return 0;\n    int16_t bits = map_saturn_bits(g_pad_bits);')
rep('                g_serial_tail_n = 0;\n',
    '                in_serial_line(g_serial_tail);\n'
    '                g_serial_tail_n = 0;\n')
rep('        else if (ARG("--pad")) g_pad_path = argv[++i];',
    '        else if (ARG("--input")) g_in_path = argv[++i];\n'
    '        else if (ARG("--device0")) g_dev0 = (unsigned)strtoul(argv[++i], NULL, 0);\n'
    '        else if (ARG("--pad")) g_pad_path = argv[++i];')
rep('    /* serial console: the core writes it to fd 1 */',
    '    if (g_in_path) {\n'
    '        if (in_load(g_in_path)) return 1;\n'
    '        snprintf(path, sizeof path, "%s/input.log", g_out); g_inlog = fopen(path, "w");\n'
    '        inlogf("script %s: %d steps\\n", g_in_path, g_nin);\n'
    '    }\n'
    '    /* serial console: the core writes it to fd 1 */')
rep('    p_retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);',
    '    p_retro_set_controller_port_device(0, g_dev0);\n'
    '    for (unsigned p = 1; p < 4; p++) p_retro_set_controller_port_device(p, RETRO_DEVICE_NONE);')
rep('    size_t ram_n = p_retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);\n',
    '    size_t ram_n = p_retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM);\n'
    '    g_ram = ram; g_ram_n = ram_n;\n')
rep('        p_retro_run();\n',
    '        in_tick();\n'
    '        p_retro_run();\n')
rep('    for (int i = 0; i < g_nopt; i++) fprintf(s, "option.%s = %s\\n", g_optk[i], g_optv[i]);\n    fclose(s);',
    '    for (int i = 0; i < g_nopt; i++) fprintf(s, "option.%s = %s\\n", g_optk[i], g_optv[i]);\n'
    '    if (g_have_input) fprintf(s, "input_steps_done = %d\\ninput_steps = %d\\ninput_result = %s\\ninput_fail_step = %ld\\nrumble_events = %d\\n",\n'
    '                              g_in_i, g_nin, g_in_result, g_in_fail_step, g_nrum);\n'
    '    fclose(s);')
open(out + '.c', 'w').write(s)
subprocess.check_call(['cc', '-O2', '-Wall', '-Wno-unused-parameter', '-Wno-unused-function', '-std=gnu11',
                       '-I' + fc + '/core/deps/libretro-common/include', '-I' + fc + '/core/deps/SDL/src/video/khronos',
                       '-o', out, out + '.c', '-ldl', '/usr/lib/x86_64-linux-gnu/libEGL.so.1', '-lz', '-lm'])
