#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int D_0087204C, D_00872050;
extern "C" void* func_00170A40();
extern "C" char* func_001E6A40(void*);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E5C0(void*, void*, f32);
extern "C" void func_000D2760(void*, int);
extern "C" C_0084A2C0 func_00188FA0(void*);
extern "C" C_0084A2C0 func_000DB420(char*, C_0084A2C0*);
extern "C" void func_001856D0(void*, int);
extern "C" void func_0042ED30(void*, int);
extern "C" void func_0042EBE0(char* self, int f) {
    void* s1 = func_00170A40();
    char* s0 = func_001E6A40(s1);
    if (!f) {
        if (*(u8*)(self + 0xC9)) {
            char la[16];
            func_000DCC90(la, D_0087204C);
            func_0016E5C0(s1, la, 0.0f);
            func_000D2760(la, -1);
            *(u8*)(self + 0xC9) = 0;
        }
    }
    *(int*)(self + 0x70) = *(int*)(s0 + 0xC);
    *(int*)(self + 0x74) = *(int*)(s0 + 0x14);
    *(int*)(self + 0xC4) = 0;
    *(u8*)(self + 0xC0) = 0;
    if (*(int*)(self + 0x74) == 1) {
        char lb[16];
        func_000DCC90(lb, D_00872050);
        func_0016E5C0(s1, lb, 0.0f);
        func_000D2760(lb, -1);
        *(u8*)(self + 0xC9) = 1;
    }
    if (f) {
        C_0084A2C0 t = func_00188FA0(s1);
        C_0084A2C0 u = func_000DB420(self + 0x60, &t);
    }
    func_001856D0(s1, 3);
    func_001856D0(s1, 5);
    func_0042ED30(self, f);
    *(u8*)(self + 0xCA) = 1;
    *(int*)(self + 0xCC) = 0;
}
