#include "common.h"
extern "C" char D_007D51D0[];
extern "C" char D_007D51E0[];
extern "C" char D_007D5218[];
extern "C" char D_007D51B0[];
extern "C" int D_0087F7C4[];
extern "C" void func_00332790(void* out, void* self, int x);
extern "C" void func_002178B0(void* a, void* b);
extern "C" void func_00218350(void* a, void* b, int c);
extern "C" void func_000D2760(void* p, int f);
struct Str { u32 flags; u32 pad; char* heap; };
extern "C" void func_00338E10(char* self) {
    u32 i = 0;
    do {
        Str s;
        func_00332790(&s, self, i);
        func_002178B0(self + 0x1BC, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1));
        func_00218350(self + 0x1BC, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1), 0);
        func_000D2760(&s, -1);
        i++;
    } while (i < 3);
    if (D_0087F7C4[0] == 0) func_002178B0(self + 0x1BC, D_007D51D0);
    else func_002178B0(self + 0x1BC, D_007D51E0);
    func_002178B0(self + 0x1BC, D_007D5218);
    func_002178B0(self + 0x1BC, D_007D51B0);
}
