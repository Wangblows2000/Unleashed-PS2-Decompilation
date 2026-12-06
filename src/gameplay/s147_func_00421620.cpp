#include "common.h"
extern "C" {
void func_002B88E0(void* d, int a, void* b);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
int func_00286520(void* p);
void* func_002864C0(void* p);
void func_00287E30(void* a, f32 x, f32 y);
void func_003173C0(void* p);
f32 func_00317400(void* p);
f32 func_00317410(void* p);
}
struct Bs { Bs(int a, void* b) { func_002B88E0(this, a, b); } };
struct L : Bs { L(int a, void* b) : Bs(a, b) {} char pad[8]; };
extern "C" u8 D_00850390[];
extern "C" void func_00421620(char* t) {
  ((u8*)t)[0x2C] = ((u8*)t)[0x2D];
  if (*(int*)(t + 0x10)) {
    func_003173C0(t + 0x24);
    f32 f21 = *(f32*)(t + 4) * func_00317400(t + 0x24) / 2.0f;
    f32 f20 = *(f32*)(t + 8) * func_00317410(t + 0x24) / 2.0f;
    t[0x2D] = 0;
    if (f21 <= -*(f32*)(t + 4) / 2.0f || f21 >= *(f32*)(t + 4) / 2.0f) t[0x2D] = 1;
    if (f20 <= -*(f32*)(t + 8) / 2.0f || f20 >= *(f32*)(t + 8) / 2.0f) t[0x2D] = 1;
    L loc(*(int*)(t + 0x10), (*(u32*)(t + 0x14) & 1) ? (void*)*(int*)(t + 0x1C) : (void*)(t + 0x15));
    if (!func_00286520(&loc)) {
      *(void**)&loc = D_00850390;
      CSDLIB_RCPtrAbs_Construct2(&loc, 0);
      return;
    }
    f21 += *(f32*)(t + 4) / 2.0f;
    f20 += *(f32*)(t + 8) / 2.0f;
    func_00287E30(func_002864C0(&loc), f21, f20);
    *(void**)&loc = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&loc, 0);
  }
}
