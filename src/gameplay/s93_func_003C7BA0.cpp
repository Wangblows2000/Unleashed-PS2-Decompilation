#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_003C6AD0 { public: char pad[0x28]; virtual void v0() {} CC_003C6AD0(void* a); };
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct O { char pad[0xC]; void* m; };
extern "C" void* D_00872F48;
extern "C" f32 D_008708E0;
extern "C" void func_000D91A0(void*, int);
extern "C" void func_001FF310();
extern "C" void func_002A67A0();
extern "C" void func_001ECE10(void*, int, void*);
extern "C" void func_001EC990(void*, f32);
extern "C" void* func_0040E580();
extern "C" void func_0040E630(void*, int);
extern "C" void* func_00364F90();
extern "C" void func_0036F790(void*, int);
extern "C" void func_004CA960();
extern "C" void func_00215B80(int);
extern "C" void MAttract_vfunc00(O* p) {
  func_000D91A0(p, 0x1E);
  p->m = new CC_003C6AD0(p);
  func_001FF310();
  func_002A67A0();
  {
    C_0084A2C0 v(0.0f, D_008708E0, 0.0f);
    func_001ECE10(D_00872F48, 0x400, &v);
  }
  func_001EC990(D_00872F48, 1.0f);
  func_0040E630(func_0040E580(), 1);
  func_0036F790(func_00364F90(), 1);
  func_004CA960();
  func_00215B80(0);
}
/* MAttract_vfunc00 was func_003C7BA0 (address 0x003C7BA0); evidence: analysis/naming/names.csv */
