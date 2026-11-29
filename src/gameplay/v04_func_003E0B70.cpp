#include "common.h"
extern "C" char D_007F4B80[];
extern "C" char D_007F4918[];
extern "C" char D_007F4B90[];
extern "C" char D_007F4BA0[];
extern "C" char D_007F4BB0[];
extern "C" char D_007F4A68[];
extern "C" char D_007F4A78[];
extern "C" char D_007F4BC0[];
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" char D_007F48C0[];
extern "C" u8 D_00873584;
extern "C" s32 func_002173B0(void* l, const char* n);
extern "C" s32 func_00217440(void* l, const char* n, const char* m);
extern "C" void func_002178B0(void* l, const char* n);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
struct Obj { char pad[0x4FC]; char list[0x430]; u32 count; };
inline void rm(Obj* o, const char* n) {
    if (func_002173B0(o->list, n)) {
        if (func_00217440(o->list, n, D_007F4BC0)) func_002178B0(o->list, n);
    }
}
extern "C" void func_003E0B70(Obj* o) {
    rm(o, D_007F4B80);
    rm(o, D_007F4918);
    rm(o, D_007F4B90);
    rm(o, D_007F4BA0);
    rm(o, D_007F4BB0);
    rm(o, D_007F4A68);
    rm(o, D_007F4A78);
    const char* tab[3] = { D_007F48A0, D_007F48C0, 0 };
    u32 n = 4;
    if (D_00873584) {
        if (o->count < 4) n = o->count;
    }
    for (u32 i = 0; i < n; i++) {
        for (s32 j = 0; tab[j]; j++) {
            char buf[0x20];
            func_00681230(buf, D_007F48F0, tab[j], i + 1);
            rm(o, buf);
        }
    }
}
