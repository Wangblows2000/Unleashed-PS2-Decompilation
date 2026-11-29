#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q_004F33B0 { f32 v[16]; Q_004F33B0() {} ~Q_004F33B0() {} };
extern "C" s8 D_00872CEC;
extern "C" char* D_00873234;
extern "C" char D_0087C600[];
extern "C" char D_00898950[];
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" s32 func_002AF780(void*, int, Q_004F33B0*, int, int);
extern "C" char* func_002D6230(void*);
extern "C" Q_004F33B0 func_001EF2E0(void*);
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_001F92E0(C_0084A2C0*, const C_0084A2C0&);
extern "C" void func_001F9D70(Q_004F33B0*, C_0084A2C0*);
extern "C" void func_004F33B0(char* self) {
    char* o = func_002D6230(*(void**)(self + 0x20));
    Q_004F33B0 a = func_001EF2E0(*(void**)(o + 0xD0));
    C_0084A2C0 b = func_0016DE60(o);
    C_0084A2C0 n = func_001F93C0(func_001835D0(o));
    func_001F92E0(&b, func_0016F6D0(n, 0.4f));
    func_001F9D70(&a, &b);
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00898950);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    func_002AF780(D_00873234, 0xF, &a, 0, 1);
}
