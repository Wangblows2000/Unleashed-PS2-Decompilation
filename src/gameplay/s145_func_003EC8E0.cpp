#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q { s32 a, b; f32 c, d; };
struct F { u32 w; };
extern f32 D_00870320;
extern f32 D_00870374;
extern "C" C_0084A2C0 func_003ECCF0(Q q);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" C_0084A2C0 func_0016F6D0(char*, f32);
extern "C" int func_001EF220(char*);
extern "C" C_0084A2C0 func_000ED300(int, C_0084A2C0);
extern "C" C_0084A2C0 func_000ED2F0(C_0084A2C0, void*);
extern "C" void func_003EC8E0(u32* o, char* p, void* c, int flag) {
    if (!flag) { o[0] = 1; return; }
    Q q; q.a = *(s32*)(p + 0x1DC0); q.b = *(s32*)(p + 0x1DC4); q.c = *(f32*)(p + 0x1DC8); q.d = *(f32*)(p + 0x1DCC);
    C_0084A2C0 v = func_003ECCF0(q);
    v.z = -v.z;
    int s0 = (int)(D_00870320 * func_0067B4B8(v.z, v.x));
    C_0084A2C0 w = func_000ED2F0(func_000ED300(func_001EF220(p), func_0016F6D0(p + 0x460, D_00870374)), c);
    int r = (int)(D_00870320 * func_0067B4B8(w.z, w.x));
    o[2] <<= 2;
    int d = (r - s0) & 0xFFFF;
    if (!(d & 0x8000)) { if (d < 0xE001) o[2] = (o[2] & ~3) + 1; }
    else { if (d >= 0x2000) o[2] = (o[2] & ~3) + 2; }
    u64 lo = (u64)o[2] << 46 >> 46;
    u32 a;
    if (lo == 0) o[0] = 1;
    else if ((a = o[0]) == 2) { if (lo & 0x15555) o[0] = 2; else o[0] = 3; }
    else if (a == 3) { if (lo & 0x2AAA) o[0] = 3; else o[0] = 2; }
    else if (a == 1) {
        if ((lo & 0x15) == 0x15) o[0] = 2;
        else if ((lo & 0x2A) == 0x2A) o[0] = 3;
    }
}
