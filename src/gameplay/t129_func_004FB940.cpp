#include "common.h"
struct S4FB940 {
    char pad0[0x8];
    u32 kind;
    char pad1[0x14 - 0xC];
    s32 type;
    u32 flags;
    char pad2[0x2D - 0x1C];
    u8 b2D;
};
extern "C" void* D_00872F48;
extern "C" s32 D_0087099C;
extern "C" void* func_001ED970(void* p);
extern "C" s32 func_004BE310(void* p);
extern "C" s32 func_00513750(void* p);
extern "C" void func_004FC220(S4FB940* s, s32 n);
extern "C" void func_00513A00(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void* func_0040E580();
extern "C" s32 func_0040E8D0(void* p, s32 n);
extern "C" void func_004FB940(S4FB940* s) {
    void* o = func_001ED970(D_00872F48);
    if (func_004BE310(o)) return;
    if (func_00513750(o)) return;
    func_004FC220(s, 1);
    if (o == 0) return;
    s32 m = 9;
    if (s->flags & 0xF000) m = 10;
    switch (s->kind) {
    case 0:
        func_00513A00(o, 0, 1, 7, -1);
        break;
    case 1:
        func_00513A00(o, 1, 0, 5, m);
        break;
    case 2:
        func_00513A00(o, 2, 1, 7, -1);
        break;
    case 3:
        func_00513A00(o, 3, 2, 8, -1);
        break;
    case 4:
        func_00513A00(o, 4, 0, 9, -1);
        break;
    case 5:
        func_00513A00(o, 5, 0, 6, 7);
        break;
    case 6:
        if ((u32)(D_0087099C - 0x12) < 3) {
            s32 r = func_0040E8D0(func_0040E580(), 1);
            if (s->type == 0x4000 || s->type == 0x5000 || s->type == 0x6000) {
                s->b2D = 1;
                func_00513A00(o, 0xC, 1, 7, -1);
            } else if (r == 9) {
                func_00513A00(o, 0x12, 1, 7, -1);
            } else {
                s->b2D = 1;
                func_00513A00(o, 0xC, 1, 7, -1);
            }
        } else {
            s->b2D = 1;
            func_00513A00(o, 0xC, 1, 7, -1);
        }
        break;
    case 7:
        func_00513A00(o, 9, 0, m, -1);
        break;
    case 8:
        func_00513A00(o, 10, 0, m, -1);
        break;
    case 9:
        func_00513A00(o, 0xB, 0, m, -1);
        break;
    case 10:
        func_00513A00(o, 0x10, 0, m, -1);
        break;
    case 11:
        func_00513A00(o, 8, 1, 7, -1);
        break;
    case 12:
        func_00513A00(o, 9, 0, m, -1);
        break;
    }
}
