#include "common.h"
extern "C" s32 D_0087F7BC[];
extern "C" s32 D_0087393C;
extern "C" void* D_00872F48;
extern "C" void func_001F7BD0(void* p, s32 a, s32 b);
extern "C" void func_00475250(void* p, s32 a);
extern "C" void func_00474030(void* p);
extern "C" void GimSonicShrineRobo_CreateStates(void* p);
extern "C" void func_004CBDE0(void* p);
extern "C" void func_004CB8B0(void* p, s32 a, f32 f);
extern "C" void func_004CC9C0(void* p, void* q, s32 a);
extern "C" void* func_001ED970(void* p);
extern "C" void func_003CC1C0(void* p, f32 a);
struct P4761B0 { char pad[0x1F0]; f32 f1F0; f32 f1F4; };
struct O4761B0 {
    char pad[4]; u16 h4; char pad6[0x5A8 - 6]; void* p5A8; char pad5ac[0x648 - 0x5AC];
    f32 f648; char pad64c[0x650 - 0x64C]; char s650[0x14]; void* p664; char pad668[0x694 - 0x668]; P4761B0* p694;
};
extern "C" void GimSonicShrineRobo_vfunc02(O4761B0* self) {
    if (D_0087F7BC[0]) {
        self->h4 |= 1;
        return;
    }
    func_001F7BD0(self, 4, 0x12C);
    func_00475250(self, 0);
    func_00474030(self);
    GimSonicShrineRobo_CreateStates(self);
    func_004CBDE0(self->p5A8);
    f32 t = self->p694->f1F0;
    self->f648 = t;
    func_004CB8B0(self->p5A8, 7, t);
    if (D_0087393C) self->f648 = self->p694->f1F4;
    func_004CC9C0(self->p664, self->s650, 0);
    func_003CC1C0(func_001ED970(D_00872F48), 1.0f);
}
/* GimSonicShrineRobo_vfunc02 was func_004761B0 (address 0x004761B0); evidence: analysis/naming/names.csv */
