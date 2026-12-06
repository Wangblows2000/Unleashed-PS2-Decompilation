#include "common.h"
/* Squirrel sqstd_printcallstack shape (STRONG HYPOTHESIS: format-string table at 0x007AC700, sq type tags).
   Names are placeholders; called functions keep address names. */
typedef void (*PrintFn)(void*, const char*, ...);
struct StackInfos { const char* funcname; const char* source; s32 line; };
extern "C" PrintFn func_0011C840(void*);
extern "C" s32 func_00135A20(void*, s32, StackInfos*);
extern "C" s32 func_00119080(void*, s32);
extern "C" s32 sq_getinteger(void*, s32, s32*);
extern "C" s32 func_001191F0(void*, s32, f32*);
extern "C" s32 sq_getstring(void*, s32, const char**);
extern "C" void func_00119B60(void*, s32);
extern "C" double func_00688688(f32);
extern "C" const char* func_0011A990(void*, s32, s32);
extern "C" char D_007AC700[]; extern "C" char D_007AC710[]; extern "C" char D_007AC720[]; extern "C" char D_007AC740[];
extern "C" char D_007AC750[]; extern "C" char D_007AC760[]; extern "C" char D_007AC770[]; extern "C" char D_007AC780[];
extern "C" char D_007AC798[]; extern "C" char D_007AC7A8[]; extern "C" char D_007AC7B8[]; extern "C" char D_007AC7C8[];
extern "C" char D_007AC7E0[]; extern "C" char D_007AC7F8[]; extern "C" char D_007AC808[]; extern "C" char D_007AC818[];
extern "C" char D_007AC828[]; extern "C" char D_007AC838[]; extern "C" char D_007AC848[]; extern "C" char D_007AC858[];
extern "C" char D_007AC860[];
extern "C" void sqstd_printcallstack(void* v) {
    PrintFn pf = func_0011C840(v);
    if (pf) {
        s32 i;
        f32 f;
        const char* s;
        s32 level = 1;
        const char* name = 0;
        s32 seq = 0;
        pf(v, D_007AC700);
        StackInfos si;
        while (func_00135A20(v, level, &si) >= 0) {
            const char* fn = D_007AC710;
            const char* src = D_007AC710;
            if (si.funcname) fn = si.funcname;
            if (si.source) src = si.source;
            pf(v, D_007AC720, fn, src, si.line);
            level++;
        }
        level = 0;
        pf(v, D_007AC740);
        for (level = 0; level < 10; level++) {
            seq = 0;
            while ((name = func_0011A990(v, level, seq))) {
                seq++;
                switch (func_00119080(v, -1)) {
                case 0x01000001: pf(v, D_007AC750, name); break;
                case 0x05000002: sq_getinteger(v, -1, &i); pf(v, D_007AC760, name, i); break;
                case 0x05000004: func_001191F0(v, -1, &f); pf(v, D_007AC770, name, func_00688688(f)); break;
                case 0x00000800: pf(v, D_007AC780, name); break;
                case 0x08000010: sq_getstring(v, -1, &s); pf(v, D_007AC798, name, s); break;
                case 0x0A000020: pf(v, D_007AC7A8, name); break;
                case 0x08000040: pf(v, D_007AC7B8, name); break;
                case 0x08000100: pf(v, D_007AC7C8, name); break;
                case 0x08000200: pf(v, D_007AC7E0, name); break;
                case 0x08000400: pf(v, D_007AC7E0, name); break;
                case 0x0A000080: pf(v, D_007AC7F8, name); break;
                case 0x08001000: pf(v, D_007AC808, name); break;
                case 0x08004000: pf(v, D_007AC818, name); break;
                case 0x0A008000: pf(v, D_007AC828, name); break;
                case 0x08010000: pf(v, D_007AC838, name); break;
                case 0x01000008: sq_getinteger(v, -1, &i); pf(v, D_007AC848, name, i ? D_007AC858 : D_007AC860); break;
                default: break;
                }
                func_00119B60(v, 1);
            }
        }
    }
}
/* sqstd_printcallstack was func_001577E0 (address 0x001577E0); evidence: analysis/naming/names.csv */
