#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct M { char pad[4]; char* e; };
struct T { char pad[0x68]; M* m; };
extern char D_007C2DD0[];
extern "C" CVector func_000DB420(int, void*);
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
