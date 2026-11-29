#include "common.h"
struct Entry {
    u8 used;
    void* p;
    s32 id;
    Entry() {}
    Entry(void* a, s32 b) : p(a), id(b) {}
};
extern "C" s32 D_00873BF8;
extern "C" Entry D_0089B370[];
extern "C" void func_00672BB0();
extern "C" void func_00658D40(s32 a);
extern "C" s32 func_00657F40(s32 a, void* p, s32 b);
extern "C" void func_00658DA8(s32 a);
extern "C" s32 func_00502660(void* p) {
    s32 id;
    if (D_00873BF8 == 0) {
        id = -2;
        func_00672BB0();
    } else {
        func_00658D40(2);
        id = func_00657F40(2, p, -1);
        func_00658DA8(2);
    }
    for (s32 i = 0; i < 8; i++) {
        if (!D_0089B370[i].used) {
            D_0089B370[i] = Entry(p, id);
            D_0089B370[i].used = 1;
            D_00873BF8 = D_00873BF8 + 1;
            break;
        }
    }
    return id;
}
