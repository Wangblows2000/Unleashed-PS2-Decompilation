#include "common.h"
struct V4 {
    f32 x, y, z, w;
    V4() {}
    V4(const V4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
extern "C" V4 func_0054F760(void* a, void* b);
extern "C" void func_00304070(void* p);
extern "C" void func_002106B0(void* s, V4* p, V4* v, f32* t, f32 dt);
static inline bool big(f32 t) { return t > 1.1920929e-07f; }
extern "C" void func_0020F470(char* self, f32 dt) {
    f32 t = dt;
    V4 pos(*(V4*)(self + 0x100));
    V4 vel(*(V4*)(self + 0x110));
    V4 off = func_0054F760(self + 0x130, self + 0xF0);
    pos.x = pos.x + off.x;
    pos.y = pos.y + off.y;
    pos.z = pos.z + off.z;
    pos.w = pos.w + off.w;
    if (*(void**)(self + 0xBC)) func_00304070(*(void**)(self + 0xBC));
    u32 i = 0;
    while (!!big(t) && i < *(u32*)(self + 0x84)) {
        func_002106B0(self, &pos, &vel, &t, dt);
        i++;
    }
    pos.x = pos.x - off.x;
    pos.y = pos.y - off.y;
    pos.z = pos.z - off.z;
    pos.w = pos.w - off.w;
    *(V4*)(self + 0x100) = pos;
    *(V4*)(self + 0x110) = vel;
}
