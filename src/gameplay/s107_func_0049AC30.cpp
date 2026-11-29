#include "common.h"
struct M40 { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_001EF2E0(void* d, void* s);
extern "C" void func_001FA500(void* d, void* a, void* b);
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_0023B040(void* o, s32 i, void* m);
struct E { s32 id; char m10[0x10 - 4]; char pad[0x20]; };
struct O { char pad[0x3C0]; char arr[4 * 0x60]; };
extern "C" void func_0049AC30(char* self) {
    M40 d, c, b, a;
    func_001EF2E0(&d, self);
    for (s32 i = 0; i < 4; i++) {
        char* p = self + i * 0x60;
        s32* e = (s32*)(p + 0x3C0);
        if (*e == -1) continue;
        func_001FA500(&a, p + 0x3D0, &d);
        func_001FA500(&b, &a, self + i * 0x40 + 0x550);
        func_001FA490(&c, &b);
        func_0023B040(self, *e, &c);
    }
}
