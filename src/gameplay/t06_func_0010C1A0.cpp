#include "common.h"
class UnkVirt_0010C1A0 { public: virtual void v0(); virtual int v1(void* p, void* s); };
struct N { N* left; N* right; int unk8; void* key; UnkVirt_0010C1A0* val; };
struct T { int unk0; N header; };
extern "C" void* func_00539B80(void* s, int n);
extern "C" void func_0010C6C0(N** out, T* t, void** kp);
extern "C" int func_0010C1A0(u8* p, void* s, T* t) {
    if (*p) return 0;
    if (!t) return 0;
    N* it;
    void* k = func_00539B80(s, 0xC);
    func_0010C6C0(&it, t, &k);
    if (it != &t->header) return it->val->v1(p, s);
    return 0;
}
