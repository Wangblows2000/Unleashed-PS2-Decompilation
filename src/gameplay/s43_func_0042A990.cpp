#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct Ent { f32 a, b, c, d; };
extern "C" Ent D_007F8DEC[];
extern "C" char D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" int func_0042A990(char* self, int idx) {
    C_0084A2C0 v;
    func_001F94C0(&v);
    v.x = D_007F8DEC[idx].a; v.y = D_007F8DEC[idx].a; v.z = D_007F8DEC[idx].a;
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
