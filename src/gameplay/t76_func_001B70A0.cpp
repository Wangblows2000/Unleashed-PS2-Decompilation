#include "common.h"
extern "C" void func_00169AF0(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000FAF80(void* p);
extern "C" s32 D_00872EDC;
extern "C" u8 D_00872ED8;
extern "C" u8 D_00880230[];
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M70 { char pad[0x20]; C_0084A2C0 a; char pad2[0x10]; C_0084A2C0 b; };
class C_0084BD20 {
public:
    virtual ~C_0084BD20() { func_00169AF0(this, 0); }
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0084E080 : public C_0084BD20 {
public:
    char pad4[0x68 - 0x4];
    u8 b68;
    char pad69[0x70 - 0x69];
    M70 m70;
    virtual ~C_0084E080();
};
C_0084E080::~C_0084E080() {
    if (b68 && D_00872EDC > 0) {
        if (--D_00872EDC == 0) {
            func_000FAF80(D_00880230);
            D_00872ED8 = 0;
        }
        b68 = 0;
    }
}
