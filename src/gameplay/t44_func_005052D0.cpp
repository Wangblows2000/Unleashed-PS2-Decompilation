#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_00505BC0(void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00506440 { public: char pad[0x170]; CC_00506440(); };
struct S {
    char pad[0x110];
    int a; int b; int c; f32 d; f32 e; f32 f; int g; CC_00506440* p;
};
extern "C" S* func_005052D0(S* s) {
    s->a = 1;
    s->b = 0;
    s->c = 0;
    s->d = 1.0f;
    s->e = 1.0f;
    s->f = 1.05f;
    s->g = 0;
    s->p = 0;
    func_00505BC0(s);
    s->p = new CC_00506440;
    return s;
}
