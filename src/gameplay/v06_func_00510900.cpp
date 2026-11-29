#include "common.h"
extern "C" const char* const D_00815EB8[];
extern "C" const char* const D_00815ED0[];
extern "C" const char* const D_00815F00[];
extern "C" const char* const D_00815F18[];
extern "C" const char* const D_00815EE8[];
extern "C" const char* const D_00816050[];
extern "C" const char* const D_00816068[];
extern "C" const char* const D_00816080[];
extern "C" const char* const D_00816098[];
extern "C" const char* const D_008160B0[];
extern "C" const char* const D_008160C8[];
extern "C" s32 func_00514350(void* q, const char* n);
extern "C" void func_005144B0(void* q, const char* n);
extern "C" void func_005146C0(void* q, s32 a, s32 b, const char* n, f32 t);
extern "C" void func_005151F0(void* self, void* p, const char* n, f32 t);
extern "C" s32 func_00217440(void* q, const char* n, const char* s);
extern "C" void func_00346C30(s32 a, s32 b);
extern "C" char D_008166F8[];
struct S {
    char pad0[0xBC]; s32 bc; s32 c0; s32 c4; char pad1[0x144 - 0xC8]; char p144[0x6B0 - 0x144];
    char q[0x18]; s32 h;
};
extern "C" s32 func_00510900(S* self) {
    if (func_00514350(self->q, D_00815EB8[0]) || func_00514350(self->q, D_00815ED0[0]) ||
        func_00514350(self->q, D_00815F00[0]) || func_00514350(self->q, D_00815F18[0]) ||
        func_00514350(self->q, D_00815EE8[0]) || func_00514350(self->q, D_00816050[0]) ||
        func_00514350(self->q, D_00816068[0]) || func_00514350(self->q, D_00816080[0]) ||
        func_00514350(self->q, D_00816098[0]) || func_00514350(self->q, D_008160B0[0]) ||
        func_00514350(self->q, D_008160C8[0])) {
        if (func_00514350(self->q, D_00815EE8[0])) {
            func_005146C0(self->q, self->h, self->c0, D_00815EE8[0], 1.5f);
            func_005146C0(self->q, self->h, self->c4, D_00815EE8[0], 1.5f);
            func_005146C0(self->q, self->h, self->bc, D_00815F00[0], 0.9f);
            func_005151F0(self, self->p144, D_00815EE8[0], 1.5f);
        }
    return 1;
    }
    func_005144B0(self->q, D_00815EB8[0]);
    func_005144B0(self->q, D_00815ED0[0]);
    func_005144B0(self->q, D_00815F00[0]);
    func_005144B0(self->q, D_00815F18[0]);
    func_005144B0(self->q, D_00815EE8[0]);
    func_005144B0(self->q, D_00816050[0]);
    func_005144B0(self->q, D_00816068[0]);
    func_005144B0(self->q, D_00816080[0]);
    func_005144B0(self->q, D_00816098[0]);
    func_005144B0(self->q, D_008160B0[0]);
    func_005144B0(self->q, D_008160C8[0]);
    if (func_00217440(self->q, D_00815F18[0], D_008166F8) && func_00217440(self->q, D_00815EE8[0], D_008166F8)) {
        func_00346C30(self->h, 1);
        self->c0 = -999;
        self->c4 = -999;
        self->bc = -999;
    }
    return 0;
}
