// near miss: 57/66, m4-null branch uses beql to merged return, not beqz
#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A710(const char** out, void* L, s32 i);
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" void func_00240BD0(void* p);
extern "C" void func_00116D20(void* L, s32 b);
struct S0023EAF0 {
    u8 active;
    char pad1[3];
    void* m4;
    char pad8[0x48 - 0x8];
    char name[4];
    bool stop(const char* s) {
        while (active) {
            if (s == 0 || func_00681890(s, name) == 0) {
                if (m4 == 0) break;
                func_00240BD0(m4);
                name[0] = 0;
                return true;
            }
            return false;
        }
        return false;
    }
};
extern "C" s32 func_0023EAF0(S0023EAF0* p, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        const char* s;
        if (func_0030A710(&s, L, 2)) {
            func_00116D20(L, p->stop(s));
            return true;
        }
    } else if (n == 1) {
        func_00116D20(L, p->stop(0));
        return 1;
    }
    return -1;
}
