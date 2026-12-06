#include "common.h"
struct L;
extern "C" s32 sq_getstring(L*, s32, const char**);
extern "C" s32 func_00119400(L*, s32);
extern "C" char* func_0011B900(L*, s32);
extern "C" s32 func_00119AD0(L*);
extern "C" s32 sq_throwerror(L*, const char*);
extern "C" s32 sqstd_validate_format(L*, char*, const char*, s32, s32*);
extern "C" s32 sq_getinteger(L*, s32, s32*);
extern "C" s32 func_001191F0(L*, s32, f32*);
extern "C" s32 func_00681230(char*, const char*, ...);
extern "C" void sq_pushstring(L*, char*, s32);
extern "C" double func_00688688(f32);
extern "C" char D_007ACFA0[];
extern "C" char D_007ACFE0[];
extern "C" char D_007AD010[];
extern "C" char D_007AD040[];
extern "C" char D_007AD068[];
extern "C" s32 sqstd_string_format(L* l) {
    const char* fmt;
    s32 w;
    const char* str;
    s32 n;
    f32 d;
    char spec[0x1C];
    sq_getstring(l, 2, &fmt);
    s32 size = func_00119400(l, 2) + 1;
    char* buf = func_0011B900(l, size);
    w = 0;
    s32 i = 0;
    s32 out = 0;
    s32 arg = 3;
    while (fmt[i] != 0) {
        if (fmt[i] != '%') {
            buf[out] = fmt[i];
            i++;
            out++;
        } else if (fmt[i + 1] == '%') {
            buf[out] = '%';
            i += 2;
            out++;
        } else {
            if (func_00119AD0(l) < arg) return sq_throwerror(l, D_007ACFA0);
            i = sqstd_validate_format(l, spec, fmt, i + 1, &w);
            if (i < 0) return -1;
            s32 t;
            s32 add;
            switch (fmt[i]) {
            case 's':
                if (sq_getstring(l, arg, &str) < 0) return sq_throwerror(l, D_007ACFE0);
                add = w + 1 + func_00119400(l, arg);
                t = 's';
                break;
            case 'i': case 'd': case 'c': case 'o': case 'u': case 'x': case 'X':
                if (sq_getinteger(l, arg, &n) < 0) return sq_throwerror(l, D_007AD010);
                t = 'i';
                add = w + 1 + 100u;
                break;
            case 'f': case 'g': case 'G': case 'e': case 'E':
                if (func_001191F0(l, arg, &d) < 0) return sq_throwerror(l, D_007AD040);
                t = 'f';
                add = w + 1 + 100u;
                break;
            default:
                return sq_throwerror(l, D_007AD068);
            }
            size += add;
            i++;
            buf = func_0011B900(l, size);
            switch (t) {
            case 's': out += func_00681230(buf + out, spec, str); break;
            case 'i': out += func_00681230(buf + out, spec, n); break;
            case 'f': out += func_00681230(buf + out, spec, func_00688688(d)); break;
            }
            arg++;
        }
    }
    sq_pushstring(l, buf, out);
    return 1;
}
/* sqstd_string_format was func_0015D540 (address 0x0015D540); evidence: analysis/naming/names.csv */
