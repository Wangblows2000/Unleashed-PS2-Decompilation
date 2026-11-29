#include "common.h"
struct W19B { u32 d[4]; };
struct Mgr { char pad[0x28]; s32 x28; char pad2C[0x14]; };
struct Glob { char pad[0x34]; s32 x34; };
struct Self {
    char pad0[0x7C4]; char x7C4[0x90]; char x854[0x18]; void* x86C; void* x870; void* x874; char pad878[4]; void* x87C;
    char pad880[0x1C6]; u8 xA46;
};
extern Mgr D_00874500;
extern W19B D_00890FB0;
extern Mgr* D_00872C08;
extern s8 D_00872C04;
extern Glob* D_00872F48;
extern "C" s32 D_0087F7B0[];
extern "C" void func_000D0230(Mgr*);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W19B* b);
extern "C" void func_002184A0(void*, f32, f32, f32);
extern "C" f32 func_0067B168();
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_001ED7D0(Glob*, s32, s32);
extern "C" void* func_0042D1F0();
extern "C" s32 func_0042D970(void*);
extern "C" s32 func_00324B20(s32);
extern "C" void* func_001ED9C0(Glob*);
extern "C" void func_004635A0(void*);
inline Mgr* GetMgr() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(&D_00874500);
            func_00539F80(&D_00874500, func_000D02D0, &D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = &D_00874500;
    }
    return D_00872C08;
}
inline s32 Mode4() { return GetMgr()->x28 == 4; }
extern "C" void func_003A8AB0(Self* self) {
    if (Mode4()) {
        s32 st = D_0087F7B0[0];
        if (st == 0x58 || st == 0x2E) {
            func_002184A0(self->x87C, 0.0f, 1.0f, 1.0f);
            func_002184A0(self->x87C, 1.0f, 3.4028235e+38f, func_0067B168());
        }
        if (func_0010D330(D_0087F7B0)) {
            func_002184A0(self->x854, 0.0f, 1.0f, 1.0f);
            func_002184A0(self->x854, 1.0f, 3.4028235e+38f, func_0067B168());
        }
        if (self->x86C) {
            func_002184A0(self->x86C, 0.0f, 1.0f, 1.0f);
            func_002184A0(self->x86C, 1.0f, 3.4028235e+38f, func_0067B168());
        }
        if (self->x870) {
            func_002184A0(self->x870, 0.0f, 1.0f, 1.0f);
            func_002184A0(self->x870, 1.0f, 3.4028235e+38f, func_0067B168());
        }
        if (D_00872F48->x34 == 0) {
            if (func_001ED7D0(D_00872F48, 0, 0) == 1) {
                func_002184A0(self->x7C4, 0.0f, 1.0f, 1.0f);
                func_002184A0(self->x7C4, 1.0f, 3.4028235e+38f, func_0067B168());
            } else if (self->xA46) {
                func_002184A0(self->x7C4, 0.0f, 1.0f, 1.0f);
                func_002184A0(self->x7C4, 1.0f, 3.4028235e+38f, func_0067B168());
            }
        }
        if (func_0042D970(func_0042D1F0()) || func_00324B20(2)) {
            func_004635A0(func_001ED9C0(D_00872F48));
        }
        if (self->x874) {
            func_002184A0(self->x874, 0.0f, 1.0f, 1.0f);
            func_002184A0(self->x874, 1.0f, 3.4028235e+38f, func_0067B168());
        }
    }
}
