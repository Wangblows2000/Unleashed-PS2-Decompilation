#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct M { char pad[4]; char* e; };
struct T { char pad[0x68]; M* m; };
extern char D_007C2DD0[];
extern "C" C_0084A2C0 func_000DB420(int, void*);
extern "C" void func_00518040(int, void*, void*);
extern "C" void func_00112FF0(char* t, int a, f32* out) {
    char* e = *(char**)(*(char**)(t + 0x68) + 4);
    if (e) {
        func_00518040(a, t + 0x120, e);
        *out = *(f32*)(e + 0xC);
    } else {
        func_000DB420(a, D_007C2DD0);
        *out = 0.0f;
    }
}
