#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" {
s32 func_00248300(void* a, void* b);
void func_0024F310(void* a, void* b, C_0084A2C0* v);
void func_00424750(void* a);
void func_003EB6D0(void* a, s32 b);
bool func_00274450(void* a, s32 b);
void func_002676B0(void* a, s32 b, void* c);
}
struct Obj273470 {
    char pad0[0x47];
    u8 b47;
    char pad48[0x64 - 0x48];
    f32 f64;
    bool A() { return f64 > 0.0f; }
    bool B() { return b47 == 1; }
    s32 Check() { return A() || B(); }
};
extern "C" bool func_00273470(Obj273470* self, char* ctx, void* arg) {
    if ((u8)self->Check()) return false;
    if (*(u8*)(ctx + 0x39E)) return false;
    if (func_00248300(ctx, arg)) {
        char* base = (arg == 0) ? ctx + 0x14D0 : ctx + 0x1830;
        void* p = *(void**)(base + 0x118);
        C_0084A2C0 v(*(C_0084A2C0*)(base + 0x150));
        func_0024F310(ctx, p, &v);
        func_00424750(p);
        func_003EB6D0(ctx + 0x2820, 1);
        if (func_00274450(self, 1)) {
            func_002676B0(self, 5, ctx);
            *(u8*)(ctx + 0x37F) = 1;
            return true;
        }
    }
    return false;
}
