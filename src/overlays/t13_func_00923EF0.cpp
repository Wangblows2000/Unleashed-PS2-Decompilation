#include "common.h"
class UnkVirt_00923EF0 { public: char pad[0x1C]; virtual ~UnkVirt_00923EF0(); };
struct S { char pad[0xFCC]; UnkVirt_00923EF0* o; };
extern "C" void func_00923EF0(S* p) {
    delete p->o;
    p->o = 0;
}
