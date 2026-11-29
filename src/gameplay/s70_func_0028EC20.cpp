#include "common.h"
struct S70E { int n; char* p; int p2[2]; };
struct S70F { int n; S70E* arr; char pad[0x3C]; void* buf; };
extern "C" {
void func_0028ECD0(char*);
void func_0028DF20(void*);
}
extern "C" void func_0028EC20(S70F* s) {
  for (int i = 0; i < s->n; i++) {
    for (int j = 0; j < s->arr[i].n; j++) {
      func_0028ECD0(s->arr[i].p + j * 0x144);
    }
  }
  if (s->buf) {
    func_0028DF20(s->buf);
    s->buf = 0;
  }
}
