#include "common.h"
struct V3 { f32 x, y, z; V3(const V3& o); };
struct T35_27E7D0 { char pad[0x164]; V3 v; };
extern "C" void func_0027E7D0(T35_27E7D0* self, V3 v) {
    self->v = v;
}
