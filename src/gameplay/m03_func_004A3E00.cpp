#include "common.h"
struct S4A3 {
    char pad0[0x14];
    s32 n14;
    u8 b18;
    char pad19[0x2A - 0x19];
    u8 b2A;
    char pad2B[0x34 - 0x2B];
    u8 b34;
    char pad35[3];
    char o38[0x6C - 0x38];
    u8 b6C;
    char pad6D[3];
    char o70[4];
};
extern "C" char D_00801E20[];
extern "C" const char* D_00766CE0[];
extern "C" void* func_003FBD70();
extern "C" void func_003FBD80(void* p);
extern "C" void MovieSubtitle_RequestTimeFile(void* p, u16 a);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DAA0(void* p);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" void* func_004DEE60(const char* s);
extern "C" void func_000FD460(void* p, void* a, s32 b, s32 c, s32 d);
extern "C" void func_004A3E00(S4A3* self) {
    char buf[0x100];
    self->b18 = 0;
    func_003FBD80(func_003FBD70());
    MovieSubtitle_RequestTimeFile(func_003FBD70(), *(u16*)&self->n14);
    self->b2A = 0;
    s32 n = self->n14;
    s32 idx;
    switch (func_0047DAA0(func_0047D8A0())) {
    case 0: idx = 0; break;
    case 1: idx = 1; break;
    case 2: idx = 2; break;
    case 3: idx = 3; break;
    case 4: idx = 4; break;
    case 5: idx = 5; break;
    case 6: idx = 6; break;
    default: idx = 0; break;
    }
    func_00681230(buf, D_00801E20, n, D_00766CE0[idx]);
    func_000FD460(self->o38, func_004DEE60(buf), 0xB, 0, 0);
    self->b34 = 0;
    func_000FD460(self->o70, (void*)0x74D, 0xB, 0, 0);
    self->b6C = 0;
}
