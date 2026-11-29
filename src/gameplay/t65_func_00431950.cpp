#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { char b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" void func_001FA0B0(M* m, const C_0084A2C0& v);
extern "C" u8 D_0087C600[];
extern s8 D_00872CEC;
extern void* D_00873234;
extern "C" char D_00897940[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_002AF780(void* p, s32 id, M* m, s32 a, s32 b);
extern "C" void func_00431950(u8* self) {
    M m(*(M*)(self + 0x240));
    func_001FA0B0(&m, C_0084A2C0(0.0f, 0.8f, 0.0f));
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00897940);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AF780(D_00873234, 0x10C, &m, 0, 1);
}
