#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct Btn { s32 a, b, hold; };
extern "C" void func_003EBAF0(Btn*);
extern "C" s32 func_003EBB20(Btn*, s32);
extern "C" s32 func_003EBB40(Btn*, s32);
extern "C" void func_00251C40(char*, s32, s32, char*);
extern "C" void func_00251A00(char*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, s32, s32);
extern "C" void func_003F8F70(char*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, s32, f32);
extern "C" void func_003F9020(char*);
extern "C" void func_003F9040(char*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
extern "C" void func_003F8F20(char*, f32);
#define F(o, T) (*(T*)(self + (o)))
#define OBJ (*(char**)(self + 0x574) + i * 0x10A0)
#define BTN(k, fl, m0, m1, m2)                                                            \
    if (func_003EBB20(bt, k)) {                                                           \
        f32 s = (f32)*(s32*)(row + 0x2E88) * F(0x13EC, f32);                        \
        func_00251A00(self, &a, &b, &c, &d, i, fl);                                       \
        s32 m;                                                                            \
        switch (F(0x33B4, s8)) {                                                          \
        case 0: m = m0; break;                                                            \
        case 1: m = m1; break;                                                            \
        default: m = m2; break;                                                           \
        }                                                                                 \
        func_003F8F70(OBJ, &a, &b, &c, &d, m, s);                                         \
        *(s32*)(self + i * 4 + 0x2EB8) = fl;                                                  \
    } else if (func_003EBB40(bt, k)) {                                                    \
        func_003F9020(OBJ);                                                               \
    }
extern "C" void func_002521E0(char* self, f32 dt) {
    for (s32 i = 0; i < 2; i++) func_003EBAF0((Btn*)(self + i * 12 + 0x2E80));
    func_00251C40(self, 1, 0x139, self + 0x2EA0);
    func_00251C40(self, 3, 0x132, self + 0x2E98);
    func_00251C40(self, 4, 0x13B, self + 0x2EA8);
    func_00251C40(self, 5, 0x13C, self + 0x2EB0);
    func_00251C40(self, 8, 0x133, self + 0x2E98);
    func_00251C40(self, 9, 0x13A, self + 0x2EA0);
    if (F(0x574, char*) == 0) return;
    C_0084A2C0 a, b, c, d;
    for (s32 i = 0; i < 2; i++) {
        char* row = self + i * 12;
        Btn* bt = (Btn*)(row + 0x2E80);
        BTN(0, 0, 1, 5, 7)
        BTN(2, 1, 0, 4, 6)
        BTN(6, 0, 3, 5, 7)
        BTN(7, 1, 2, 4, 6)
        func_00251A00(self, &a, &b, &c, &d, i, *(s32*)(self + i * 4 + 0x2EB8));
        func_003F9040(OBJ, &a, &b, &c, &d);
        func_003F8F20(OBJ, dt);
    }
}
