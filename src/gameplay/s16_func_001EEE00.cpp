#include "common.h"
extern "C" void func_003A6E00(int p);
extern "C" void func_001EE7E0(void* p);
extern "C" void func_001EDBF0(void* p, f32 f);
struct S { char pad[0x180]; int f180; char pad2[0x120]; f32 t; };
extern "C" void func_001EEE00(S* s, f32 f) {
    if (s->t > 0.0f) {
        s->t = s->t - f;
        if (s->t <= 0.0f) {
            s->t = 0.0f;
            func_003A6E00(s->f180);
        }
    }
    func_001EE7E0(s);
    func_001EDBF0(s, f);
}
