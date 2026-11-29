#include "common.h"
class UnkVirt_0017A990 { public: virtual ~UnkVirt_0017A990() {} };
class UnkVirt2_0017A990 { public: char pad[0x18]; virtual ~UnkVirt2_0017A990() {} };
struct S { char pad[0x374]; UnkVirt_0017A990* a; int x; UnkVirt_0017A990* b; UnkVirt2_0017A990* c; };
extern "C" void func_0016B010(void*);
extern "C" void func_0017A990(S* s) {
    if (s->a) {
        delete s->a;
        s->a = 0;
    }
    if (s->b) {
        delete s->b;
        s->b = 0;
    }
    if (s->c) {
        delete s->c;
        s->c = 0;
    }
    func_0016B010(s);
}
