#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
struct T { int id; f32 x, y, z; int w; };
extern "C" T D_007F6D80[];
extern "C" char D_0084A2C0[];
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" int func_00409570(char* self, int i) {
    CVector v;
    v.x = D_007F6D80[i].x;
    v.y = D_007F6D80[i].y;
    v.z = D_007F6D80[i].z;
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
