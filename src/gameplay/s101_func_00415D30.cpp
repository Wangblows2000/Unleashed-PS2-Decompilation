#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { char b[64]; } __attribute__((aligned(16)));
extern "C" void func_004169C0(void*, void*);
extern "C" void func_00416A40(void*, void*);
extern "C" C_0084A2C0 func_001F9D00(const void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D9CF0(void*, void*, int, int);
extern "C" void func_000D9F10(void*, void*, int, int, int, int);
extern "C" void func_00415E00(void*, void*, void*);
extern "C" void func_00415D30(char* self) {
    M m1;
    func_004169C0(&m1, self);
    M m2;
    func_00416A40(&m2, self);
    C_0084A2C0 ta = func_001F9D00(self + 0xC0);
    C_0084A2C0 tb = func_001F9D00(&m1);
    func_000D9530(self + 0x1F0);
    func_000D9CF0(&m1, self + 0x1B0, 0x101, 0);
    func_000D9530(self + 0x208);
    func_000D9CF0(&m2, self + 0x1D0, 0x101, 0);
    func_000D9F10(&ta, &tb, 0xFF, 0, 0, 0);
    func_00415E00(self, &ta, &tb);
}
