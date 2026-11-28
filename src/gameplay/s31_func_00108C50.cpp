#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001FA0A0(void* p);
extern "C" void func_001FA0B0(void* p, void* v);
extern "C" void func_001F9E80(void* p, void* v);
extern "C" void func_00517E30(void* d, void* s);
extern "C" void func_00516E40(void* d, void* s);
extern "C" void func_00109CD0(void* p);
extern "C" void func_00109F00(void* p, int a, void* q);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_00109D60();
extern "C" u8 D_0087C7C0[];
extern "C" u8 D_0087F790[];
extern void* D_00872D88;
extern s8 D_00872D50;
extern "C" void func_00108C50(char* self, char* src) {
    func_001FA0A0(self + 0xC0);
    if (src) {
        {
            C_0084A2C0 a;
            func_00517E30(&a, src + 8);
            func_001FA0B0(self + 0xC0, &a);
        }
        char b[16];
        func_00516E40(b, src + 0x14);
        func_001F9E80(self + 0xC0, b);
    }
    *(int*)(self + 0x160) = 0;
    char* q = self;
    if (self) q = self + 0x20;
    if (!D_00872D88) {
        if (!D_00872D50) {
            func_00109CD0(D_0087C7C0);
            func_00539F80(D_0087C7C0, (void*)func_00109D60, D_0087F790);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, q);
}
