#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
extern "C" CVector* func_001EF220(void*);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" s32 func_002E7F80(CVector*, CVector*, CVector*, CVector*);
extern "C" void func_002746B0(void*, void*, CVector*, s32);
extern "C" void func_0024ADA0(void*, s32);
extern "C" void func_002676B0(void*, s32, void*);
extern "C" f32 D_008702C8;
extern "C" f32 D_008702CC;
struct T274280 { char pad0[0x54]; u8 b54; char pad55[0x88 - 0x55]; f32 f88; };
extern "C" s32 func_00274280(T274280* s, void* o) {
    CVector a;
    CVector b;
    CVector c;
    CVector d;
    func_000DB420(&c, *func_001EF220(o));
    c.y += 5.0f;
    func_000DB420(&d, c);
    d.y += -10.0f;
    if (func_002E7F80(&a, &b, &c, &d)) {
        f32 dy;
        f32 y = a.y;
        dy = y - func_001EF220(o)->y;
        s->f88 = y;
        if (s->b54 == 0 && dy > D_008702C8) {
            s->b54 = 1;
            func_002746B0(s, o, &a, 3);
            func_0024ADA0(o, 0x1F03A9);
        }
        if (dy > D_008702CC) {
            func_002676B0(s, 0x1F, o);
            return 1;
        }
    }
    return 0;
}
