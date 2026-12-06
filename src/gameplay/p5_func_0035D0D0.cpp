#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct S_0035D0D0 {
    char pad0[0x60];
    C_0084A2C0 m60;
    f32 m70;
    s32 m74;
};
extern "C" f32 D_008733A0;
extern "C" void* func_00170A40(S_0035D0D0*);
extern "C" s32 func_001DD5C0(void*);
extern "C" void func_001DCE50(void*, s32);
extern "C" void func_00183050(void*, f32);
extern "C" s32 func_00167510(s32, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" C_0084A2C0 func_00188FA0(void*);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" void func_00189070(void*, const C_0084A2C0&);
extern "C" void func_001D7B20(void*);
extern "C" void func_0035D0D0(S_0035D0D0* self) {
    void* p = func_00170A40(self);
    if (!func_001DD5C0(p)) {
        func_001DCE50(p, 1);
        return;
    }
    func_00183050(p, 0.0f);
    s32 id;
    f32 len;
    f32 f;
    if (func_00167510(*(s32*)((char*)p + 0x114), &id, &len, 8)) {
        f = len * func_00167660(id);
    } else {
        f = D_008733A0;
    }
    self->m70 = f;
    self->m74 = 0;
    func_000DB420(self->m60, func_00188FA0(p));
    func_00189070(p, func_001F93C0(func_00188FA0(p)));
    func_001D7B20(p);
}
