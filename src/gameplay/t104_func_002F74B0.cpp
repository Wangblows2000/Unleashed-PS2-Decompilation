#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Mtx { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_001FA490(Mtx* d, const Mtx* s);
extern "C" C_0084A2C0 func_001F9D00(const Mtx* m);
extern "C" C_0084A2C0 func_000DB420(char* p, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001DA790(const Mtx* m, const C_0084A2C0& v);
extern "C" void func_000DBC90(void* a, int b, Mtx* out, const Mtx* m);
extern "C" s32 func_002F7830(char* self, const Mtx* m, void* c);
extern "C" void func_002F7BF0(char* self, const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" s32 func_002F74B0(char* self, void* a, const Mtx* mp, void* c) {
    Mtx m2;
    Mtx m;
    Mtx m3;
    s32 r;
    if (*(s32*)(self + 0x1C) == 0) return 0;
    func_001FA490(&m, mp);
    if (a == 0) {
        func_000DB420(self + 0x80, func_001F9D00(&m));
        r = func_002F7830(self, &m, c);
    } else if (*(s32*)(self + 0x4) < 0) {
        func_000DBC90(a, *(s32*)(self + 0x0), &m2, &m);
        func_000DB420(self + 0x80, func_001F9D00(&m2));
        r = func_002F7830(self, &m2, c);
    } else {
        func_000DBC90(a, *(s32*)(self + 0x0), &m2, 0);
        func_000DBC90(a, *(s32*)(self + 0x4), &m3, 0);
        func_002F7BF0(self, func_001F9D00(&m2), func_001F9D00(&m3));
        func_000DB420(self + 0x80, func_001DA790(mp, func_001F9D00(&m2)));
        r = func_002F7830(self, mp, c);
    }
    return r;
}
