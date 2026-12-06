#include "common.h"
struct M10 { char b[16]; } __attribute__((aligned(16)));
extern "C" char D_007CCAE0[];
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_00232C20(void* d, void* s);
extern "C" void func_000D2760(void* d, s32 f);
extern "C" s32 func_002E2AC0(void* a, void* b);
extern "C" void BasicString_AssignCStr(void* a, void* b);
extern "C" void func_000DBA30(void* a, void* b, u8 c, u8 d, f32 f);
extern "C" s32 func_0029EF00(char* self, void* name, s32 a, s32 b, f32 f) {
    if (!*(u8*)(self + 6)) return 0;
    M10 s;
    func_000DCC90(&s, name);
    func_00232C20(&s, D_007CCAE0);
    M10 t;
    func_000DCC90(&t, (*(u32*)&s & 1) ? *(void**)(s.b + 8) : (void*)(s.b + 1));
    s32 r = func_002E2AC0(self + 0x14, &t);
    func_000D2760(&t, -1);
    if (r < 0) {
        func_000D2760(&s, -1);
        return 0;
    }
    BasicString_AssignCStr(self + 0x1F4, name);
    func_000DBA30(self + 0x20, (*(void***)(self + 0x1E4))[r], a, b, f);
    func_000D2760(&s, -1);
    return 1;
}
