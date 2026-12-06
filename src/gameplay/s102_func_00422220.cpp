#include "common.h"
class CO_00317270_003171F0 { public: char pad[8]; CO_00317270_003171F0(); ~CO_00317270_003171F0(); };
extern "C" f32 func_00317400(void* p);
extern "C" f32 func_00317410(void* p);
extern "C" void func_00317430(void* p, f32 v);
extern "C" void func_00317440(void* p, f32 v);
extern "C" void func_00317450(void* p, f32 v);
extern "C" void CVectorSq_Construct2(void* a, void* b);
struct O { char pad[4]; f32 x; f32 y; };
struct P { char pad[0x4C]; O* o; };
extern "C" int func_00422220(void* self, P* o2) {
    CO_00317270_003171F0 l;
    f32 h = o2->o->x;
    func_00317430(&l, h / 2.0f + h * func_00317400((char*)o2->o + 0x24) / 2.0f);
    h = o2->o->y;
    func_00317440(&l, h / 2.0f + h * func_00317410((char*)o2->o + 0x24) / 2.0f);
    func_00317450(&l, 0.0f);
    CVectorSq_Construct2(self, &l);
    return 0;
}
