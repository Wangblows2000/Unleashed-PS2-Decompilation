#include "common.h"
struct T { char pad[0x15A]; u8 b15A; char pad2[0x184 - 0x15B]; int f184; int f188; char pad3[4]; u8 b190; };
struct S { char pad[0x50]; T* f50; };
extern "C" void* D_00873380;
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DB90(void* p);
extern "C" void func_0034E260(void* p);
extern "C" char* func_0034E1E0(void* p, s8 b);
extern "C" void func_0034DD10(void* p, u8 b);
extern "C" void func_0034E2A0(void* p);
extern "C" int func_004FA7B0(int k);
extern "C" void func_004FBDB0(int a, u8 b);
extern "C" void func_005152B0(S* s, u32 mode) {
    s8 b = func_0047DB90(func_0047D8A0());
    T* t = s->f50;
    if (t->f188 == 2) return;
    t->b190 = 0;
    func_0034E260(D_00873380);
    switch (mode) {
    case 0: s->f50->f184 = func_004FA7B0(4); break;
    case 1: s->f50->f184 = func_004FA7B0(5); break;
    case 2: s->f50->f184 = func_004FA7B0(2); break;
    case 3: s->f50->f184 = func_004FA7B0(6); break;
    case 4: s->f50->f184 = func_004FA7B0(1); break;
    case 5:
        func_0034DD10(func_0034E1E0(D_00873380, b) + 8, b);
        func_0034E2A0(D_00873380);
        s->f50->f184 = func_004FA7B0(3);
        break;
    case 6: s->f50->f184 = func_004FA7B0(0); break;
    }
    func_004FBDB0(s->f50->f184, s->f50->b15A);
    s->f50->b15A = 0;
    s->f50->f188 = 2;
}
