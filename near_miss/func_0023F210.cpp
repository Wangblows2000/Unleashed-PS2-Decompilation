// near miss: 20/64, inlined helper branch layout (bnel vs beqz) and a2 constant reg
#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" s32 func_0030A710(s32*, void*);
extern "C" s32 func_00681890(s32, void*);
extern "C" void func_00240C00(void*, s32);
extern "C" void func_00116D20(void*, s32);
struct S23F210 {
    u8 m0;
    char pad1[3];
    void* m4;
    char pad8[0x48 - 8];
    char m48[4];
    bool Play(s32 h) {
        while (m0) {
            if (h && func_00681890(h, m48)) return false;
            if (!m4) break;
            func_00240C00(m4, 0);
            return true;
        }
        return false;
    }
};
extern "C" s32 func_0023F210(S23F210* s, void* o) {
    s32 r = func_00119AD0(o);
    if (r == 2) {
        s32 h;
        if (func_0030A710(&h, o)) {
            func_00116D20(o, s->Play(h));
            return 1;
        }
        return -1;
    } else if (r == 1) {
        func_00116D20(o, s->Play(0));
        return 1;
    }
    return -1;
}
