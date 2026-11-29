#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); } virtual ~C_0084A2C0(); };
extern "C" s8 D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_0087C600[];
extern "C" char D_00885E10[];
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" s32 func_002AF780(void*, void*, int, int, int);
class Unk_002E9A30 {
public:
    C_0084A2C0 a, b, c;
    f32 f30, f34;
    u8 b38;
    s32 p3C;
    Unk_002E9A30(void* n, const C_0084A2C0& pa, const C_0084A2C0& pb, const C_0084A2C0& pc);
};
Unk_002E9A30::Unk_002E9A30(void* n, const C_0084A2C0& pa, const C_0084A2C0& pb, const C_0084A2C0& pc) : a(pa), b(pb), c(pc) {
    f30 = 1.0f;
    f34 = 1.0f;
    b38 = 1;
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00885E10);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    p3C = func_002AF780(D_00873234, n, 0, 0, 1);
}
