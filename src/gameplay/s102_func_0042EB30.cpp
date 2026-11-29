#include "common.h"
extern "C" void func_000DCC90(void* l, void* a);
extern "C" void func_000D2760(void* l, int f);
struct L { char pad[0x10]; L(void* a) { func_000DCC90(this, a); } };
extern "C" void* D_0087204C;
extern "C" void* func_00170A40();
extern "C" void func_00189070(void* a, void* b);
extern "C" void func_001856E0(void* a, int b);
extern "C" void func_001E6A40(void* a);
extern "C" void func_0016E5C0(void* a, void* b, f32 c);
extern "C" int func_001856C0(void* a, int b);
extern "C" void func_0042EF80(void* a);
struct T { char pad[0x60]; char q[0x69]; u8 f; };
extern "C" void func_0042EB30(char* t) {
    void* s = func_00170A40();
    func_00189070(s, t + 0x60);
    func_001856E0(s, 3);
    func_001856E0(s, 5);
    func_001E6A40(s);
    if (*(u8*)(t + 0xC9)) {
        L l(D_0087204C);
        func_0016E5C0(s, &l, 0.0f);
        func_000D2760(&l, -1);
        *(u8*)(t + 0xC9) = 0;
    }
    if (!func_001856C0(s, 0x31)) func_0042EF80(t);
}
