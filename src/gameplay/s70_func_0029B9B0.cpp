#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct RV { char b[0x40]; };
extern "C" {
extern f32 D_0087028C;
extern void* D_00873234;
extern s8 D_00872CEC;
extern char D_0087C600[];
extern char D_00881420[];
void func_001FA0A0(RV*);
int func_001EF220(void*);
C_0084A2C0 func_000ED300(int, const C_0084A2C0&);
void func_001F9D70(const RV*, const C_0084A2C0&);
void func_002AF3C0(void*);
void func_002AF400();
void func_00539F80(void*, void(*)(), void*);
void func_002AF780(void*, int, const RV*, void*, int);
}
extern "C" void func_0029B9B0(void* a, void* s) {
  RV q;
  func_001FA0A0(&q);
  func_001F9D70(&q, func_000ED300(func_001EF220(s), C_0084A2C0(0.0f, D_0087028C, 0.0f)));
  if (!D_00873234) {
    if (!D_00872CEC) {
      func_002AF3C0(D_0087C600);
      func_00539F80(D_0087C600, func_002AF400, D_00881420);
      D_00872CEC = 1;
    }
    D_00873234 = D_0087C600;
  }
  func_002AF780(D_00873234, 0x138, &q, s, 1);
}
