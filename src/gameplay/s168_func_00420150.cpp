#include "common.h"
struct S { char pad[0x210]; int a[1]; };
extern "C" int func_00420280(S* s, int k, int i);
extern "C" void func_00420330(S* s, int v);
extern "C" void func_00420150(S* s, u16 i) {
    func_00420330(s, func_00420280(s, 1, i) ? s->a[i] : 0);
}
