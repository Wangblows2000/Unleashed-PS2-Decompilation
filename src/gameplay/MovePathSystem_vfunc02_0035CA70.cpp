#include "common.h"
struct M32 { char b[0x10]; };
struct O32 { char pad[0x18]; f32 t; char pad2[0x20 - 0x1C]; char m20[0x70 - 0x20]; M32 m70; M32 m80; };
extern u8 D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" s32 func_003227C0(void*, void*, f32);
extern "C" void func_001F9D70(void*, void*);
extern "C" void MovePathSystem_vfunc02(O32* self, f32 t) {
    func_001FA490(&self->m80, D_007C2DE0);
    self->t = t;
    if (func_003227C0(self->m20, &self->m80, self->t) == 0) {
        func_001F9D70(&self->m80, &self->m70);
    }
}
/* MovePathSystem_vfunc02 was func_0035CA70 (address 0x0035CA70); evidence: analysis/naming/names.csv */
