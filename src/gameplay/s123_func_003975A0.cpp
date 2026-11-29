#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00890EB0[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" f32 D_008708B8;
extern "C" f32 D_008708A8;
struct V4 { f32 x, y, z, w; };
struct M64 { char b[0x40]; };
class C_0084A2C0 { public: f32 x; f32 y; f32 z; virtual ~C_0084A2C0() {} };
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" char* func_000E18A0(void*, int, int);
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" void func_001F8B90(void* o, void* a);
extern "C" M64 func_001FA1B0(void* a);
extern "C" C_0084A2C0 func_001F9CF0(const M64& a);
extern "C" void func_001FA0A0(void* a);
extern "C" void func_001FA0B0(void* a, void* b);
extern "C" void func_001F9E80(void* a, void* b);
extern "C" void func_003976F0(void* a, f32 f);
inline void* getS() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00890EB0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_003975A0(char* self, f32 dt) {
    char* o = func_000E18A0(getS(), 0, 1);
    C_0084A2C0 a = func_001F9D00(self + 0x1F0);
    V4 b;
    func_001F8B90(&b, self + 0x1F0);
    C_0084A2C0 d = func_001F9CF0(func_001FA1B0(self + 0x280));
    f32 f = *(f32*)(o + 0x98);
    if (f < D_008708B8 || D_008708A8 < f) {
        a.y = a.y + 0.5f * f;
    }
    func_001FA0A0(self + 0x1F0);
    func_001FA0B0(self + 0x1F0, &a);
    func_001F9E80(self + 0x1F0, &b);
    func_003976F0(self, dt);
}
