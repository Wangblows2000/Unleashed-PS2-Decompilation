#include "common.h"
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC { CB* pi; ~SC() { if (pi) pi->release(); } };
struct V3 { f32 x, y, z; };
struct SP { V3* px; SC pn; };
extern "C" {
s32 func_00184920(void* o);
SP func_001847F0(void* o);
s32 func_0053A0B0(const V3* v);
void func_001E5890(void* o, f32 f);
s32 CPlayerSpeedContext_Request2DPath(void* o, f32 f);
void func_001C3E20(void* s, s32 a, s32 b, s32 c, f32 f);
extern V3* D_0075CF28[];
extern V3* D_008A4618[];
void func_001C57F0(char* self) {
    void* o = *(void**)(self + 0x170);
    if (func_00184920(o)) {
        s32 r = func_0053A0B0(&V3(func_001847F0(o).px == 0 ? *D_008A4618[0] : *D_0075CF28[0]));
        if (r) {
            o = *(void**)(self + 0x170);
            func_001E5890(o, 1.0f);
            if (!func_00184920(o)) func_001C3E20(self, 1, 1, 1, 0.0f);
            return;
        }
    }
    o = *(void**)(self + 0x170);
    if (CPlayerSpeedContext_Request2DPath(o, 20.0f)) {
        func_001E5890(o, 1.0f);
        if (!func_00184920(o)) func_001C3E20(self, 1, 1, 1, 0.0f);
    }
}
}
