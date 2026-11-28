#include "common.h"
// Per-frame update of a flag-driven effect object (TENTATIVE names): updates a manager, clears byte +0xC1 after
// pushing a string, and calls func_0043F4C0 when state 0x31 is not active.
extern "C" void* func_00170A40();
extern "C" void func_00189070(void* p, void* q);
extern "C" void func_001856E0(void* p, int v);
extern "C" void* func_001E6A40(void* p);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_0016E5C0(void* p, void* t, f32 f);
extern "C" void func_000D2760(void* t, int f);
extern "C" int func_001856C0(void* p, int v);
extern "C" void func_0043F4C0(void* self);
extern "C" void* D_008720CC;
extern "C" void func_0043EE90(u8* self) {
    void* p = func_00170A40();
    func_00189070(p, self + 0xB0);
    func_001856E0(p, 3);
    func_001856E0(p, 5);
    func_001E6A40(p);
    if (self[0xC1]) {
        u8 tmp[16];
        func_000DCC90(tmp, D_008720CC);
        func_0016E5C0(p, tmp, 0.0f);
        func_000D2760(tmp, -1);
        self[0xC1] = 0;
    }
    if (!func_001856C0(p, 0x31)) func_0043F4C0(self);
}
