#include "common.h"
struct S123Tmp { char b[16]; };
struct S123Str { u32 w[3]; S123Str() { u32* p = w; for (unsigned i = 0; i < 3; i++) p[i] = 0; } };
extern "C" void func_0039E370(S123Tmp* t, void* o, int i);
extern "C" void func_000FEAD0(S123Str* d, S123Tmp* s);
extern "C" void func_000D2760(S123Tmp* t, int f);
extern "C" void func_002178B0(void* d, void* s);
extern "C" void func_0039D4D0(char* self) {
    S123Str s;
    S123Tmp t0;
    func_0039E370(&t0, self, 0);
    func_000FEAD0(&s, &t0);
    func_000D2760(&t0, -1);
    func_002178B0(self + 0x83C, (s.w[0] & 1) ? (void*)s.w[2] : (void*)((char*)&s + 1));
    S123Tmp t1;
    func_0039E370(&t1, self, 1);
    func_000FEAD0(&s, &t1);
    func_000D2760(&t1, -1);
    func_002178B0(self + 0x83C, (s.w[0] & 1) ? (void*)s.w[2] : (void*)((char*)&s + 1));
    S123Tmp t2;
    func_0039E370(&t2, self, 2);
    func_000FEAD0(&s, &t2);
    func_000D2760(&t2, -1);
    func_002178B0(self + 0x83C, (s.w[0] & 1) ? (void*)s.w[2] : (void*)((char*)&s + 1));
    func_000D2760((S123Tmp*)&s, -1);
}
