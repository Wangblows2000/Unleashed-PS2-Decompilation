#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector*);
extern "C" void func_00517E30(CVector*, void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } CVector(void* p) { func_00517E30(this, p); } virtual ~CVector() {} };
typedef CVector V;
struct M { char b[64]; } __attribute__((aligned(16)));
struct P4 { f32 x, y, z, w; };
extern "C" {
void func_001FA490(M*, M*);
void func_00426DA0(void*);
void* func_001F8060(void*);
void func_001F7510(void*, P4*);
void func_001F9E80(M*, P4*);
M func_001FA300(f32);
M func_001FA270(f32);
void Matrix4_Multiply_InPlace(M*, const M&);
V func_000DB420(V*, const V&);
V func_001F9C80(const M&);
V func_0016F6D0(f32, const V&);
V func_000ED300(const V&, const V&);
void func_0035C2E0(void*, V*, V*, f32, f32, f32);
int func_001F8160(int);
void func_00426E50(void*, f32);
extern f32 D_007C2DC0[4];
extern M D_007C2DE0;
extern f32 D_00870060;
}
extern "C" void func_004289B0(char* t) {
  P4 f160;
  f160.x = D_007C2DC0[0]; f160.y = D_007C2DC0[1]; f160.z = D_007C2DC0[2]; f160.w = D_007C2DC0[3];
  M m120;
  func_001FA490(&m120, &D_007C2DE0);
  V v110;
  V v100;
  func_00426DA0(t);
  func_001F7510(func_001F8060(t), &f160);
  func_001F9E80(&m120, &f160);
  Matrix4_Multiply_InPlace(&m120, func_001FA300(D_00870060 * *(f32*)(t + 0x1B4)));
  Matrix4_Multiply_InPlace(&m120, func_001FA270(D_00870060 * *(f32*)(t + 0x1B0)));
  func_000DB420(&v110, V(t + 0x178));
  func_000DB420(&v100, func_000ED300(v110, func_0016F6D0(*(f32*)(t + 0x1B8), func_001F9C80(m120))));
  func_0035C2E0(t + 0x230, &v110, &v100, *(f32*)(t + 0x1A8), *(f32*)(t + 0x1AC), *(f32*)(t + 0x1A4));
  if (*(f32*)(t + 0x1A4) >= 2.0f) *(u32*)(t + 0x24C) |= 1;
  *(u8*)(t + 0x280) = func_001F8160(*(int*)(t + 0x1BC));
  func_00426E50(t, 0.0f);
}
