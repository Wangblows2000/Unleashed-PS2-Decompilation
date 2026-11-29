#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" int func_001788D0(int, int);
extern "C" void func_00178820(int, int);
extern "C" int func_00167650(int);
extern "C" void func_0016EB80(void*, int, int);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E570(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" int func_00192450(void*);
extern "C" void func_001923E0(void*);
extern char D_007C2DD0[];
extern void* D_00870BCC;
struct S { char pad[0x37C]; int f37C; u8 b380; char pad2[0x49C - 0x381]; int f49C; int pad3; int f4A4; };
extern "C" void func_0018FE20(S* self) {
    if (func_001788D0(self->f37C, 0x1E) && func_001788D0(self->f37C, 0x1E)) {
        if (self->b380) func_0016EB80(self, func_00167650(self->f4A4), 1);
        else func_0016EB80(self, func_00167650(self->f49C), 1);
        func_00178820(self->f37C, 0x1E);
        func_000DB420((char*)self + 0x610, D_007C2DD0);
        func_000DB420((char*)self + 0x620, D_007C2DD0);
    }
    if (func_001788D0(self->f37C, 0x21) && func_001788D0(self->f37C, 0x21)) {
        char s[12];
        func_000DCC90(s, D_00870BCC);
        func_0016E570(self, s);
        func_000D2760(s, -1);
    }
    if (func_00192450(self)) func_001923E0(self);
}
