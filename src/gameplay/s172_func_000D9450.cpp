#include "common.h"
extern "C" void func_00529070(void*);
extern "C" void func_0051CCE0(void*, void*, int);
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void func_00520C30(void*);
extern "C" u8 D_0087C190[];
extern "C" u8 D_00878190[];
extern "C" u8 D_0087C1A0[];
extern "C" u8 D_0087C1E0[];
extern "C" int D_00872CB4;
extern "C" void func_000D9450() {
    f32 r[4] = { 0.0f, 0.0f, 512.0f, 448.0f };
    func_00529070(r);
    func_0051CCE0(D_0087C190, D_00878190, 0x100);
    func_0067ECC8(D_0087C1A0, 0, 0x40);
    func_00520C30(D_0087C1E0);
    D_00872CB4 = 0;
}
