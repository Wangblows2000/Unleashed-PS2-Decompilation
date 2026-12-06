#include "common.h"
extern "C" void* func_000E77B0();
extern "C" void func_001EC8F0(void* a, f32 f);
extern "C" void func_001EC990(void* a, f32 f);
extern "C" void func_0025BAF0(void* s);
class UnkVirt_0025BA50 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
extern "C" UnkVirt_0025BA50* func_000E5920();
struct R25BA50 { char pad[0x24]; s32 f24; };
extern "C" R25BA50* func_000E65B0(void* p);
extern "C" void ModeSonicMotionViewer_UpdateLoadSequence(void* s);
extern "C" f32 D_008709A8;
extern "C" s32 D_00872C0C;
struct S25BA50 { char pad[0x1C]; s32 f1c; };
extern "C" void ModeSonicMotionViewer_vfunc03(S25BA50* s) {
    func_001EC8F0(func_000E77B0(), D_008709A8);
    func_0025BAF0(s);
    func_000E5920()->v3(D_008709A8);
    if (s->f1c == 5) {
        func_001EC990(func_000E77B0(), D_008709A8);
    }
    func_000E65B0(&D_00872C0C)->f24 += 1;
    ModeSonicMotionViewer_UpdateLoadSequence(s);
}
/* ModeSonicMotionViewer_vfunc03 was func_0025BA50 (address 0x0025BA50); evidence: analysis/naming/names.csv */
