#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct M42A { char b[0x40]; };
extern "C" void func_001FA490(M42A* d, void* s);
extern "C" C_0084A2C0 func_0042A990(s32 a);
extern "C" void func_001FA070(M42A* m, const C_0084A2C0& v);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9CF0(M42A* m, void* p, s32 a, s32 b);
extern "C" void func_00531760(s32 a);
extern "C" void func_00531710(s32 a, f32 f);
extern "C" void func_0042AD10(char* self) {
    M42A m;
    func_001FA490(&m, self + 0xC0);
    func_001FA070(&m, func_0042A990(*(s32*)(self + 0x19C)));
    switch (*(u8*)(self + 0x226)) {
    case 0:
        return;
    case 1:
        func_000D9530(self + 0x1C0);
        func_000D9CF0(&m, self + 0x1A0, 0x103, 0);
        return;
    case 2:
        func_00531760(1);
        func_00531710(3, *(f32*)(self + 0x228));
        func_000D9530(self + 0x1C0);
        func_000D9CF0(&m, self + 0x1A0, 0x103, 0x2800000);
        return;
    }
}
