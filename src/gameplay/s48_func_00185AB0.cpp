#include "common.h"
struct V { char b[16]; };
extern "C" s32 func_00185D50(void*);
extern "C" void func_00185D00(void*);
extern "C" void func_000DCC90(V*, void*);
extern "C" void func_0016E5E0(void*, V*, f32);
extern "C" void func_0016E5D0(void*, V*, f32);
extern "C" void func_000D2760(V*, s32);
extern void* D_00870BD0;
struct S { char pad[0x488]; f32 f; };
extern "C" void func_00185AB0(S* self, f32 f) {
    if (f != 0.0f) {
        if (func_00185D50(self) != 0) func_00185D00(self);
        V a;
        func_000DCC90(&a, D_00870BD0);
        func_0016E5E0(self, &a, 0.0f);
        func_000D2760(&a, -1);
        self->f = f;
        V b;
        func_000DCC90(&b, D_00870BD0);
        func_0016E5D0(self, &b, 0.0f);
        func_000D2760(&b, -1);
    }
}
