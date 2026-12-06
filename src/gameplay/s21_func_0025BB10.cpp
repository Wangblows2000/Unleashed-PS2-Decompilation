#include "common.h"
extern "C" void* func_000E77B0();
extern "C" void func_001EC8F0(void* a, f32 f);
extern "C" void func_001EC990(void* a, f32 f);
extern "C" void func_0025BAF0(void* s);
extern "C" void* func_000E5920();
extern "C" void func_000E5140(void* a, f32 f);
extern "C" void ModeSonicMotionViewer_UpdateLoadSequence(void* s);
extern "C" f32 D_008709A8;
extern "C" void func_0025BB10(void* s) {
    func_001EC8F0(func_000E77B0(), D_008709A8);
    func_0025BAF0(s);
    func_000E5140(func_000E5920(), D_008709A8);
    func_001EC990(func_000E77B0(), D_008709A8);
    ModeSonicMotionViewer_UpdateLoadSequence(s);
}
