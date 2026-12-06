#include "common.h"
struct S14Self { char pad[0x170]; void* f170; };
struct S14Tmp { char b[16]; };
extern "C" void func_001E5890(void*, f32);
extern "C" s32 CPlayerSpeedContext_Request2DPath(void*, f32);
extern "C" void func_001C3E20(void*, s32, s32, s32, f32);
extern "C" void func_000DCC90(S14Tmp*, s32);
extern "C" void func_0016B760(void*, S14Tmp*);
extern "C" void func_000D2760(S14Tmp*, s32);
extern s32 D_00871050;
extern "C" void func_001C59E0(S14Self* self) {
    void* p = self->f170;
    func_001E5890(p, 1.0f);
    if (CPlayerSpeedContext_Request2DPath(p, 20.0f)) {
        func_001C3E20(self, 1, 0, 1, 0.0f);
        S14Tmp t;
        func_000DCC90(&t, D_00871050);
        func_0016B760(self, &t);
        func_000D2760(&t, -1);
    }
}
