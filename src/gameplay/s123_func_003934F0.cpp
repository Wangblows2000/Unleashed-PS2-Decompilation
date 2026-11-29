#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890E18[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" f32 D_008701F8;
struct M64 { char b[0x40]; };
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" char* func_002D6230(void* a);
extern "C" void func_001EF2E0(void* o, void* a);
extern "C" C_0084A2C0 func_001FA620(void* a, const C_0084A2C0& w);
extern "C" C_0084A2C0 func_0016DE60(void* a);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001F9D70(void* a, const C_0084A2C0& b);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002AFA30(void* a, int b, void* c);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890E18);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_003934F0(char* self) {
    if (*(s32*)(self + 0x28) != -1) {
        char* x = func_002D6230(*(void**)(self + 0x20));
        M64 v;
        func_001EF2E0(&v, *(void**)(x + 0xD0));
        C_0084A2C0 r = func_001FA620(&v, C_0084A2C0(0.0f, D_008701F8, 0.0f));
        func_001F9D70(&v, func_000ED300(func_0016DE60(x), r));
        func_002AFA30(getS(), *(s32*)(self + 0x28), &v);
    }
}
