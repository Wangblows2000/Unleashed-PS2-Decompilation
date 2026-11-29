#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct V3 { f32 x, y, z; };
struct Row { V3 v; int w; };
struct Mat { Row r[4]; };
extern "C" C_0084A2C0 func_001F9C90();
extern "C" C_0084A2C0 func_001F9CF0(void* a);
extern "C" C_0084A2C0 func_001F9C80(void* a);
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" void* func_0067EB10(void* d, void* s, int n);
extern "C" Mat func_001FA6D0(void* a) {
    Mat m;
    m.r[3].w = 1; m.r[2].w = 0; m.r[1].w = 0; m.r[0].w = 0;
    V3 t0; { C_0084A2C0 c0 = func_001F9C90(); t0.x = c0.x; t0.y = c0.y; t0.z = c0.z; }
    V3 t1; { C_0084A2C0 c1 = func_001F9CF0(a); t1.x = c1.x; t1.y = c1.y; t1.z = c1.z; }
    V3 t2; { C_0084A2C0 c2 = func_001F9C80(a); t2.x = c2.x; t2.y = c2.y; t2.z = c2.z; }
    V3 t3; { C_0084A2C0 c3 = func_001F9D00(a); t3.x = c3.x; t3.y = c3.y; t3.z = c3.z; }
    func_0067EB10(&m.r[0], &t0, 12); func_0067EB10(&m.r[1], &t1, 12); func_0067EB10(&m.r[2], &t2, 12); func_0067EB10(&m.r[3], &t3, 12);
    return m;
}
