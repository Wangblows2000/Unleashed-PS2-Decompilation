#include "common.h"
extern "C" void func_00332B70(void*, void*, s32);
extern "C" void func_000FEAD0(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_002178B0(void*, void*);
struct Str { s32 f; s32 pad; char* p; s32 q; };
extern "C" void func_003390C0(u8* self) {
    Str r;
    Str t0, t1, t2;
    s32* z = (s32*)&r;
    u32 i = 0;
    do { z[i] = 0; i++; } while (i < 3);
    func_00332B70(&t0, self, 0);
    func_000FEAD0(&r, &t0);
    func_000D2760(&t0, -1);
    func_002178B0(self + 0x1A4, (r.f & 1) ? (void*)r.p : (void*)((char*)&r + 1));
    func_00332B70(&t1, self, 1);
    func_000FEAD0(&r, &t1);
    func_000D2760(&t1, -1);
    func_002178B0(self + 0x1A4, (r.f & 1) ? (void*)r.p : (void*)((char*)&r + 1));
    func_00332B70(&t2, self, 2);
    func_000FEAD0(&r, &t2);
    func_000D2760(&t2, -1);
    func_002178B0(self + 0x1A4, (r.f & 1) ? (void*)r.p : (void*)((char*)&r + 1));
    func_000D2760(&r, -1);
}
