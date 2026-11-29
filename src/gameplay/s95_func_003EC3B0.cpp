#include "common.h"
extern "C" int D_00872F48;
extern "C" int func_001ED970(int a);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_0039F030(int a, void* o);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(C_0084A2C0* m, void* p);
class C_0084A630 { public: int a; char pad[8]; virtual ~C_0084A630() {} };
class C_00857568 : public C_0084A630 {
public:
    int s; char padm[0xC]; C_0084A2C0 m;
    C_00857568(int s_, void* p) : s(s_) { a = 0; func_001F9760(&m, p); }
};
extern "C" void func_003EC3B0(int* self) {
    int a1 = self[1];
    int v1 = self[0];
    int s;
    if (v1 != a1) {
        if (a1 == 0) {
            s = 0;
            func_002C5C30(0x1E03A9, 0, 0, 0);
        } else if (v1 == 0) {
            s = 2;
        } else {
            s = 3;
        }
    } else if (v1 != 0) {
        s = 1;
    } else {
        s = 6;
    }
    self[1] = self[0];
    self[0] = 0;
    if (s != 6) {
        if (func_001ED970(D_00872F48)) {
            C_00857568 o(s, self + 4);
            func_0039F030(func_001ED970(D_00872F48), &o);
        }
    }
}
