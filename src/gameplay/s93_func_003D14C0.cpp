#include "common.h"
struct V { char b[0x40]; };
extern "C" s32 D_00871E98[2];
extern "C" u8 D_007C2DE0[];
extern "C" f32 func_001F7E30();
extern "C" void func_003D80C0(void*, f32);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_003D7DF0(void*, int, void*, void*);
extern "C" void* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_003D1580(void*);
extern "C" void func_003D14C0(char* p) {
  func_003D80C0(p + 0x1E8, func_001F7E30());
  for (u32 i = 0; i < 2; i++) {
    V t;
    func_001FA490(&t, D_007C2DE0);
    func_003D7DF0(p + 0x1B0, D_00871E98[i], &t, p + 0xC0);
    func_002152F0(func_001090D0(p, i), &t);
    func_001FE260(func_00109540(p, i), &t);
  }
  func_003D1580(p);
}
