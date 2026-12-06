#include "common.h"
class UnkVirt_009318B0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void func_008F13E0(void* a, void* b);
struct CC_002F3960 {
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
    CC_002F3960();
};
struct CO_00931AE0_008F0960 {
    s32 a, b;
    CO_00931AE0_008F0960(CC_002F3960* p);
    ~CO_00931AE0_008F0960();
    void sw(void* p) { func_008F13E0(this, p); }
};
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
struct Ev9318B0 {
    f32 a;
    s32 b;
    Ev9318B0() : a(0.0f), b(0) {}
};
extern "C" u32 D_00946060[];
extern "C" s32 func_00164710(void* p);
extern "C" void func_00932180(void* p);
extern "C" void func_009320A0(void* p);
extern "C" void func_009322E0(void* p, f32 dt);
extern "C" void func_009324D0(void* p, s32 a, s32 b, u8 c);
extern "C" void func_00931C00(void* p, u8 c);
extern "C" void func_00932530(void* p, u32 v);
extern "C" void func_002F39C0(void* p);
extern "C" void func_002F3A00(void* p, f32 f);
extern "C" void func_00161D50(void* p, Ev9318B0* e);
extern "C" void func_00279180(void* p);
extern "C" void func_00417580(void* p);
extern "C" void func_00932AF0(void* p);
extern "C" void func_002F39E0(void* p, void* q);
extern "C" void func_0023B010(void* p, void* q);
extern "C" void func_00388EA0(void* p, void* q);
#define F(T, o) (*(T*)(self + (o)))
extern "C" void func_009318B0(u8* self, f32 dt) {
    if (func_00164710(self + 0xA14)) {
        func_00932180(self);
        func_009320A0(self);
        func_009322E0(self, dt);
        F(s32, 0xA90) = 0;
        u8 b = !(F(s32, 0x9D4) == 2);
        if (F(s32, 0x9D8)) func_009324D0(self, 0, 1, b);
        if (F(s32, 0x9DC)) func_009324D0(self, 1, 1, b);
        func_00931C00(self, b);
        func_00932530(self, D_00946060[0]);
        CO_00931AE0_008F0960(new CC_002F3960).sw(self + 0xAE0);
        func_002F39C0(F(void*, 0xAE0));
        func_002F3A00(F(void*, 0xAE0), 2.5f);
    }
    F(s32, 0xA6C) = (s32)((f32)F(s32, 0xA6C) + dt);
    Ev9318B0 ev;
    ev.a = dt;
    ev.b = F(s32, 0xA6C);
    func_00161D50(self + 0xA14, &ev);
    func_009322E0(self, dt);
    func_00279180(self);
    func_00417580(self);
    func_00932AF0(self);
    void* g = F(void*, 0xAE0);
    if (g) func_002F39E0(g, ((UnkVirt_009318B0*)self)->v24());
    func_0023B010(self, self + 0x4D0);
    func_001F9D00(self + 0x4D0);
    func_00388EA0(self + 0xB14, self + 0x520);
    if (func_001F9D00(self + 0x4D0).y < -2000.0f) F(u16, 4) |= 1;
}
