// near miss: 51/80, constant 2 register and final return -1 block layout differ
#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" s32 func_0030A710(u32*, void*);
extern "C" void func_006819D8(char*, u32);
extern "C" s32 func_00681230(char*, const char*, ...);
extern "C" void func_00240C00(void*, s32);
extern "C" void func_00240B80(void*, char*);
extern "C" void func_00116D20(void*, s32);
extern "C" char D_007C7470[];
struct S_23E9B0 {
    u8 b0;
    char pad1[3];
    void* p4;
    char dir[0x40];
    char name[0x40];
    bool open(u32 h) {
        if (b0) {
            if (h) func_006819D8(name, h);
            if (p4) {
                char buf[100];
                func_00681230(buf, D_007C7470, dir, name);
                func_00240C00(p4, 0);
                func_00240B80(p4, buf);
                return true;
            }
            return false;
        }
        return false;
    }
    bool reopen() {
        if (b0 && p4) {
            char buf[100];
            func_00681230(buf, D_007C7470, dir, name);
            func_00240C00(p4, 0);
            func_00240B80(p4, buf);
            return true;
        }
        return false;
    }
};
extern "C" s32 func_0023E9B0(S_23E9B0* s, void* x) {
    s32 t = func_00119AD0(x);
    if (t == 2) {
        u32 h;
        if (func_0030A710(&h, x)) {
            func_00116D20(x, s->open(h));
            return 1;
        }
        return -1;
    } else if (t == 1) {
        func_00116D20(x, s->reopen());
        return 1;
    } else {
        return -1;
    }
}
