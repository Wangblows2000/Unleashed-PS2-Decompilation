#include "common.h"
struct S { char pad[0xC0]; char pos[0xB4]; void* h; };
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_008922D0[];
extern "C" void func_001F9D70(void* p);
extern "C" void func_002AF3C0(void* o);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void* func_002AF780(void* m, s32 k, void* p, s32 a, s32 b);
extern "C" void func_0041F0A0(S* s, void* unused, s32 flag) {
    s32 k = flag == 0 ? 0xFC : 0xFD;
    func_001F9D70(s->pos);
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_008922D0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    s->h = func_002AF780(D_00873234, k, s->pos, 0, 0);
}
