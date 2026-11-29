#include "common.h"
struct S3518F0 { u8 ok; char pad[0x43]; void* p; void* a; void* b; };
extern "C" void func_00351A60(S3518F0* s);
extern "C" void func_0029E580(void** a, void** b, void* p);
extern "C" s32 func_003518F0(S3518F0* s, void* p) {
    func_00351A60(s);
    if (p == 0) return 0;
    s->p = p;
    func_0029E580(&s->a, &s->b, p);
    if (s->a == 0 || s->b == 0) {
        func_00351A60(s);
        return 0;
    }
    s->ok = 1;
    return 1;
}
