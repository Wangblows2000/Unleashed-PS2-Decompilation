#include "common.h"
struct M { f32 m[16]; };
extern "C" char* D_00872F48;
extern "C" M func_001FA300(f32 a);
extern "C" void func_001FA490(void* d, const M& m);
extern "C" void func_0041CD30(void* s);
extern "C" void func_0041C2A0(char* s) {
    func_001FA490(s + 0x1E0, func_001FA300(2.0943952f * *(f32*)(D_00872F48 + 0x30)));
    func_0041CD30(s);
}
