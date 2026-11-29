#include "common.h"
extern "C" void* func_002D6230(s32 a);
extern "C" void func_001EF2E0(void* p, s32 a);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* p, void* f, void* g);
extern "C" void func_002AF780(void* inst, s32 a, void* buf, s32 z, s32 o);
extern "C" char D_0087C600[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
struct Loc { char b[0x40]; };
struct Q { char pad[0xD0]; s32 d0; };
extern "C" char D_00885B00[];
struct O5580 { char pad[0x20]; s32 w20; s32 w24; };
extern "C" void func_002D5580(O5580* t) {
    Loc l;
    func_001EF2E0(&l, ((Q*)func_002D6230(t->w20))->d0);
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00885B00);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AF780(D_00873234, 9, &l, 0, 1);
    t->w24 = 0;
}
