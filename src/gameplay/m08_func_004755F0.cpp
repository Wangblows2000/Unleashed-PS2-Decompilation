#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct Nm { const char* name; s32 pad; };
struct S { char p0[0xC0]; char mC0[0x2B4]; void* p374; char p378[0x1F0]; u8 b568; };
extern "C" Nm D_007FD974[];
extern "C" char D_007FDA28[];
extern "C" V D_007FD940;
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_0039CCF0(void* p, const char* n, void* out, void* m);
extern "C" void func_001FA490(void* d, void* s);
extern "C" V func_0016F6D0(const V& a, f32 t);
extern "C" void func_001FA070(void* m, const V* v);
extern "C" void func_001F9EC0(void* m, s32 n);
extern "C" void func_001F9F50(void* m, s32 n);
extern "C" V func_001F9D00(void* m);
extern "C" V func_000ED300(const V* a, const V* b);
extern "C" void func_001F9D70(void* m, const V* v);
static inline void getm(S* s, u32 k, void* out) {
    const char* nm = D_007FD974[k].name;
    if (!s->p374 || !func_00681890(nm, D_007FDA28) || !func_0039CCF0(s->p374, nm, out, s->mC0)) func_001FA490(out, s->mC0);
}
extern "C" void func_004755F0(S* s, u32 k, void* out) {
    switch (k) {
    case 0:
        getm(s, k, out);
        func_001FA070(out, &func_0016F6D0(D_007FD940, 3.5f));
        break;
    case 1:
        getm(s, k, out);
        func_001FA070(out, &D_007FD940);
        func_001F9EC0(out, 0x3FFF);
        break;
    case 2: case 3: case 4: case 5:
        getm(s, k, out);
        func_001FA070(out, &func_0016F6D0(D_007FD940, 1.7f));
        func_001F9F50(out, 0x3FFF);
        break;
    case 6: case 7:
        getm(s, k, out);
        func_001FA070(out, &func_0016F6D0(D_007FD940, 1.5f));
        break;
    case 8: {
        getm(s, k, out);
        func_001FA070(out, &func_0016F6D0(D_007FD940, 3.0f));
        V v = func_001F9D00(out);
        if (s->b568 == 8) {
            func_001F9F50(out, 0x3FFF);
            func_001F9D70(out, &func_000ED300(&v, &V(40.0f, 50.0f, 20.0f)));
        } else if (s->b568 == 9) {
            func_001F9F50(out, -0x3FFF);
            func_001F9D70(out, &func_000ED300(&v, &V(-40.0f, 50.0f, 20.0f)));
        }
        break;
    }
    }
}
