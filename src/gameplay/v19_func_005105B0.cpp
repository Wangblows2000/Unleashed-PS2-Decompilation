#include "common.h"
struct TE { s32 id; char pad[0x14]; };
extern TE D_00815D80[];
extern s32 D_00873A0C;
extern "C" s32 func_004FD360(s32, s32);
extern "C" s32 func_00514350(void*, s32);
extern "C" s32 func_005142F0(void*, s32);
extern "C" void func_005144B0(void*, s32);
extern "C" void func_005151F0(void*, void*, s32, f32);
extern "C" s32 func_006FF170(s32, s32);
extern "C" void func_005146C0(void*, s32, s32, s32, f32);
extern "C" s32 func_005105B0(char* self) {
    s32 w = func_004FD360(D_00873A0C, -1);
    s32 a, b, c, d, e, f, g, h, i, j, k;
    if (func_00514350(self + 0x6B0, a = D_00815D80[0].id) ||
        func_00514350(self + 0x6B0, b = D_00815D80[1].id) ||
        func_00514350(self + 0x6B0, c = D_00815D80[2].id) ||
        func_00514350(self + 0x6B0, d = D_00815D80[3].id) ||
        func_00514350(self + 0x6B0, e = D_00815D80[5].id) ||
        func_00514350(self + 0x6B0, f = D_00815D80[6].id) ||
        func_00514350(self + 0x6B0, g = D_00815D80[7].id) ||
        func_00514350(self + 0x6B0, h = D_00815D80[8].id) ||
        func_005142F0(self + 0x6B0, i = D_00815D80[9].id) ||
        func_005142F0(self + 0x6B0, j = D_00815D80[10].id) ||
        func_005142F0(self + 0x6B0, k = D_00815D80[11].id)) {
        s32 x = D_00815D80[1].id;
        func_005151F0(self, self + 0x104, x, 1.5f);
        s32 y = D_00815D80[2].id;
        func_005151F0(self, self + 0x114, y, 1.5f);
        s32 z = D_00815D80[3].id;
        func_005151F0(self, self + 0x124, z, 1.5f);
        if (func_006FF170(w, *(s8*)(self + 0x9C))) func_005146C0(self + 0x6B0, *(s32*)(self + 0x6C8), *(s32*)(self + 0xAC), x, 1.5f);
        if (func_006FF170(w, *(s8*)(self + 0x9C) + 1)) func_005146C0(self + 0x6B0, *(s32*)(self + 0x6C8), *(s32*)(self + 0xB0), y, 1.5f);
        if (func_006FF170(w, *(s8*)(self + 0x9C) + 2)) func_005146C0(self + 0x6B0, *(s32*)(self + 0x6C8), *(s32*)(self + 0xB4), z, 1.5f);
        return 1;
    }
    func_005144B0(self + 0x6B0, a);
    func_005144B0(self + 0x6B0, b);
    func_005144B0(self + 0x6B0, c);
    func_005144B0(self + 0x6B0, d);
    func_005144B0(self + 0x6B0, e);
    func_005144B0(self + 0x6B0, f);
    func_005144B0(self + 0x6B0, g);
    func_005144B0(self + 0x6B0, h);
    func_005144B0(self + 0x6B0, i);
    func_005144B0(self + 0x6B0, j);
    func_005144B0(self + 0x6B0, k);
    *(s32*)(self + 0xAC) = -999;
    *(s32*)(self + 0xB0) = -999;
    *(s32*)(self + 0xB4) = -999;
    return 0;
}
