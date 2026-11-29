#include "common.h"
struct E_004FCF00 { char pad[0x24]; u32 flags; };
extern "C" int func_004F73E0(void* self);
extern "C" E_004FCF00* func_004FD360(void* self, int a);
extern "C" void* func_0034E1B0(void* p);
extern "C" void func_0034DCD0(void* p);
extern "C" void* func_0034E240(void* p, int i);
extern "C" void func_0034DD10(void* p, u8 i);
extern "C" void func_004FDC90(void* self, int i, int a);
extern "C" void func_004FDCE0(void* self);
extern void* D_00873380;
extern "C" int func_004FCF00(void* self) {
    if (!func_004F73E0(self)) return -100;
    for (int i = 0; i < 7; i++) {
        E_004FCF00* e = func_004FD360(self, -1);
        if (e[i].flags & 1) {
            if (!(func_004FD360(self, -1)[i].flags & 8)) {
                if (i == 6) func_0034DCD0(func_0034E1B0(D_00873380));
                else func_0034DD10(func_0034E240(D_00873380, i), i);
                func_004FDC90(self, i, 3);
            }
        }
    }
    func_004FDCE0(self);
    return 0;
}
