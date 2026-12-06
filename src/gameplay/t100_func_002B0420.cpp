#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" char D_00877120[];
extern "C" char D_00885550[];
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char* D_00872D68;
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 n);
extern "C" void func_00539F80(void* p, void (*d)(void*, s32), void* r);
extern "C" void* func_000E5540(void* p, s32 n);
static inline char* GetTask() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00885550);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
struct SubD0 { char pad[8]; s32 f8; };
class CC_00242B80 {
public:
    char pad[0xD0];
    SubD0 sD0;
    char padDC[400 - 0xDC];
    CC_00242B80(void* owner, void* task, s32 a, void* b, void* c, u8 d, s32 e);
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
struct Self_002B0420 {
    bool f0;
    u8 f1;
    u8 f2;
    u8 pad3;
    CC_00242B80* obj;
    s32 f8;
};
static inline bool isNeg(CC_00242B80* o) { return &o->sD0 ? (bool)(s32)(o->sD0.f8 < 0) : false; }
extern "C" void func_002437A0(CC_00242B80* o, void* p);
extern "C" void func_002B0420(Self_002B0420* self, s32 idx, s32 off, void* p4, void* p5, void* p6, void* p7, s32 p8) {
    if (self->f0 == 0 && D_00872D68 != 0) {
        self->f8 = (*(s32**)(D_00872D68 + 0x1C))[idx];
        self->f8 += off;
        self->f2 = 0;
        if (p8) self->f2 = 1;
        void* task = func_000E5540(GetTask(), 0x11);
        if (p7) task = p7;
        self->obj = new CC_00242B80(self, task, self->f8, p5, p6, self->f2, 5);
        if (p4) func_002437A0(self->obj, p4);
        self->f0 = 1;
        self->f1 = 1;
        if (p8) {
            self->f0 = isNeg(self->obj);
            self->f1 = 0;
        }
    }
}
