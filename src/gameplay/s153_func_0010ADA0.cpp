#include "common.h"
struct L { int pad; char* a; int b; int out; };
extern "C" void func_00109B10(int* out, char* q, int* b, char** a);
static inline void in3(char* p, char* q) {
  if (q) {
    L l;
    l.a = p + 8;
    l.b = *(int*)(p + 0xC);
    func_00109B10(&l.out, q, &l.b, &l.a);
  }
}
static inline void in2(char* p, char* q) { if (q) in3(p, q); }
static inline void in1(char* p, char* q) { if (q) in2(p, q); }
extern "C" void func_0010ADA0(void* self, char* p) {
  if (p) in1(p, p + 4);
}
