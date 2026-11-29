#include "common.h"
extern "C" {
void* func_003C6060();
void* func_001F7DA0(void*);
void* func_000FDA10(void*, int);
void func_003D7B70(void*, int, int);
void func_000DA540(void*, void*, void*);
void func_003D85F0(void*, int);
void func_003D8610(void*, void*);
void func_003D8620(void*, void*);
}
struct T { char pad[0x14]; int f14; };
extern "C" void func_003C4CE0(char* o) {
  void* s = func_001F7DA0(func_003C6060());
  int i = 0;
  do {
    int a = ((T*)func_000FDA10(func_000FDA10(s, 0), i))->f14;
    char* p = o + i * 32 + 0x1AC;
    func_003D7B70(p, a, 1);
    func_000DA540(o + i * 24 + 0x210, p, func_000FDA10(s, 1));
    int b = ((T*)func_000FDA10(func_000FDA10(s, 2), i))->f14;
    char* q = o + i * 16 + 0x25C;
    func_003D85F0(q, b);
    func_003D8610(q, p);
    func_003D8620(q, p);
    i++;
  } while (i < 3);
}
