#include "common.h"
class V { public: char pad[0xC]; virtual ~V() {} };
struct M { char pad[0x40]; };
extern "C" V func_001F9D00(void*);
extern "C" V func_001F9CA0(void*);
extern "C" V func_001F93C0(const V&);
extern "C" V func_0016F6D0(f32, const V&);
extern "C" V func_0016FF70(const V&);
extern "C" void func_000D9530(void*);
extern "C" void func_001FA490(M*, void*);
extern "C" V func_000ED300(const V&, const V&);
extern "C" void func_001F9D70(M*, const V&);
extern "C" void func_000D9DD0(M*, void*, int, int);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_004DF2D0(char* p) {
    f32 h = 0.5f * *(f32*)(p + 0x1A0);
    V a = func_001F9D00(p + 0xC0);
    V b = func_0016F6D0(h, func_001F93C0(func_001F9CA0(p + 0xC0)));
    V c = func_0016FF70(b);
    func_000D9530(p + 0x208);
    M m;
    func_001FA490(&m, p + 0xC0);
    func_001F9D70(&m, func_000ED300(a, b));
    func_000D9DD0(&m, p + 0x1A8, 0x101, 0);
    func_001FA490(&m, p + 0xC0);
    func_001FA090(&m, -1.0f, 1.0f, 1.0f);
    func_001F9D70(&m, func_000ED300(a, c));
    func_000D9DD0(&m, p + 0x1A8, 0x101, 0x40);
}
