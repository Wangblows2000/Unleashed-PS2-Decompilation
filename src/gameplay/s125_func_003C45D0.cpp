#include "common.h"
extern "C" {
extern int D_00871D5C;
void* func_00164070();
void func_003C4740(void*);
int func_001E6A50(void*);
int func_001DBC40(void*, void*);
int func_00184920(void*);
int func_001856C0(void*, int);
int func_001DBB10(void*, void*);
int func_0018FD90(void*);
int func_001DC0C0(void*, void*);
int func_001DB6B0(void*, void*);
void func_000DCC90(void*, int);
u8 func_0018B5F0(void*, void*, void*);
void func_000D2760(void*, int);
void func_00176D90(void*);
}
extern "C" void func_003C45D0(void* a) {
  void* s = func_00164070();
  func_003C4740(a);
  if (func_001E6A50(s)) {
    if (func_001DBC40(s, a)) return;
    goto fb;
  }
  if (func_00184920(s)) {
    if (func_001856C0(s, 0x34)) {
      if (func_001DBB10(s, a)) return;
      goto fb;
    }
  }
  if (func_0018FD90(s)) {
    if (func_001DC0C0(s, a)) return;
    goto fb;
  }
  if (func_001DB6B0(s, a)) return;
fb:
  {
    char loc[16];
    func_000DCC90(loc, D_00871D5C);
    u8 r = func_0018B5F0(s, a, loc);
    func_000D2760(loc, -1);
    if (!r) func_00176D90(a);
  }
}
