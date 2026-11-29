#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; char p[0x30]; };
extern "C" f32 D_00870068;
extern "C" f32 D_008708B8;
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F9F90(W*, f32);
extern "C" C_0084A2C0 func_001F9C80(const W&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_001F9D00(const W&);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F9D70(W*, const C_0084A2C0&);
extern "C" int func_00435D70(char* self, char* a) {
    W w;
    func_001FA490(&w, *(char**)(*(char**)(self + 0x260) + 0x80) + *(int*)(self + 0x27C) * 0x70 + 0x20);
    if (*(int*)(self + 0x270) == 0) {
        func_001F9F90(&w, D_00870068);
        C_0084A2C0 r = func_0016F6D0(func_001F9C80(w), D_008708B8);
        func_001F9D70(&w, func_000ED300(func_001F9D00(w), r));
    }
    func_001FA490(*(void**)(a + 0x10), &w);
    return 1;
}
