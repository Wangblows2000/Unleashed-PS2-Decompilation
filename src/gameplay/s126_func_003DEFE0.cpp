#include "common.h"
extern u8 D_00871F34;
extern u8 D_00873570;
extern "C" int func_003E3D00(void*);
extern "C" void func_003E44E0(void*);
extern "C" void func_00681230(void*, void*, ...);
extern "C" void func_00217340(void*, void*);
extern "C" void func_003DDB30(void*, int);
extern "C" void func_003E3DC0(void*, int);
extern "C" void func_003DE680(void*);
extern "C" u8 D_007F48A0[];
extern "C" u8 D_007F48C0[];
extern "C" u8 D_007F48F0[];
struct Fl { u8 a : 1; u8 b : 1; u8 c : 1; u8 d : 1; u8 e : 1; u8 f : 3; };
struct T { char pad0[0x4FC]; char sub[4]; char pad1[0x8D8 - 0x500]; Fl fl; };
extern "C" void func_003DEFE0(T* t) {
    char buf[0x20];
    if (func_003E3D00(t)) {
        if (t->fl.e) {
            t->fl.e = 0;
            func_003E44E0(t);
            unsigned i = 0;
            do {
                func_00681230(buf, D_007F48F0, D_007F48A0, i + 1);
                func_00217340(t->sub, buf);
                i++;
            } while (i < 4);
            i = 0;
            do {
                func_00681230(buf, D_007F48F0, D_007F48C0, i + 1);
                func_00217340(t->sub, buf);
                i++;
            } while (i < 4);
            if (D_00871F34) func_003DDB30(t, 0);
            if (D_00873570) func_003E3DC0(t, 0);
            func_003DE680(t);
        }
    }
}
