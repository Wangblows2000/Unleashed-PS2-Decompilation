#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" f32 D_008702B4;
struct T { char pad[0xC]; void* vp; };
extern "C" void func_000ED2F0(T*, void*);
extern "C" void Vec3_Normalize(T*);
extern "C" void func_002BE550(void*, T*, f32);
extern "C" void func_001F9760(void*, T*);
extern "C" int func_0026C890(char* self, char* o) {
    T t;
    func_000ED2F0(&t, o + 0x3A0);
    Vec3_Normalize(&t);
    func_002BE550(o + 0x220, &t, D_008702B4);
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &t);
    t.vp = D_0084A2C0;
    return 0;
}
