#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct P { f32 x, y, z, w; char pad[0x30]; };
extern "C" void func_001FA490(void*, void*);
extern "C" void func_00214DA0(int, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" int func_00442140(char* t, char* s) {
    P buf;
    func_001FA490(&buf, t + 0xC0);
    for (int i = 0; i < 12; i++) {
        int e = *(int*)(t + i * 4 + 0x214);
        if (e == *(int*)(s + 0x14)) {
            func_00214DA0(e, &buf);
            break;
        }
    }
    C_0084A2C0 v = func_001F9D00(&buf);
    func_000DB420(*(void**)(s + 0x10), &v);
    return 1;
}
