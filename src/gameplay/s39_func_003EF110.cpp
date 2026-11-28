#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct O { char p0[0x1A8]; void* f1A8; char p1AC[0x38]; u8 b1E4; };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_001F81F0(const C_0084A2C0&, f32);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_003EF370(O*);
extern "C" void func_003EFDF0(O*);
extern "C" void func_001F8130(void*, int);
class CC_003F0160 { public: char pad[0x180]; CC_003F0160(); };
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void func_003EF110(O* s) {
    if (func_001F81F0(func_001F9D00((char*)s + 0xC0), 0.5f)) {
        new CC_003F0160();
        func_003EF370(s);
        func_003EFDF0(s);
        func_001F8130(s->f1A8, 1);
        s->b1E4 = 1;
    }
}
