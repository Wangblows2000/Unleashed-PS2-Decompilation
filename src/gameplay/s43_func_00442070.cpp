#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct P { f32 x, y, z, w; char pad[0x30]; };
extern "C" void func_001FA490(void*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" int func_00442070(char* t, char* s) {
    P buf;
    func_001FA490(&buf, t + 0xC0);
    { C_0084A2C0 v = func_001F9D00(t + 0x250);
    func_001F9D70(&buf, &v); }
    func_001FA490(*(void**)(s + 0x10), &buf);
    return 1;
}
