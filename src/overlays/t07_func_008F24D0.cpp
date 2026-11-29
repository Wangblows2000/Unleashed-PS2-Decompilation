#include "common.h"
struct C_008621F8 {
    u32 unk0[3];
    virtual ~C_008621F8() {}
    virtual void unk_v1();
};
extern "C" C_008621F8 func_008D0AE0(void* a, void* b);
extern "C" C_008621F8 func_008CF250(const C_008621F8& v, f32 s);
extern "C" C_008621F8 func_008D0870(void* a, const C_008621F8& b);
extern "C" s32 func_002AEE70(void* o, void* v, f32 x, f32 y, f32 z);
extern "C" bool func_008F24D0(u8* self) {
    C_008621F8 d = func_008D0AE0(self + 0xBA0, self + 0xBB0);
    C_008621F8 p = func_008D0870(self + 0xBA0, func_008CF250(d, 20.0f));
    if (*(void**)(self + 0xD8) != 0) {
    if (func_002AEE70(*(void**)(self + 0xD8), &p, *(f32*)(self + 0xA10), *(f32*)(self + 0xA14), *(f32*)(self + 0xA18))) return true;
    if (func_002AEE70(*(void**)(self + 0xD8), self + 0xBA0, 1.5f, *(f32*)(self + 0xA14), *(f32*)(self + 0xA18))) return true;
    return false;
    }
    return false;
}
