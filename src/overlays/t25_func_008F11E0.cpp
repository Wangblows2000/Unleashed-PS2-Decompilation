#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_002F3960 {
    u8 b;
    CC_002F3960();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CO_008F1410_008F0960 {
    void* p;
    void* q;
    CO_008F1410_008F0960(CC_002F3960* o);
    ~CO_008F1410_008F0960();
};
class UnkVirt_008F11E0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual s32 v24();
};
struct G48 { u8 pad[0x34]; s32 unk34; };
extern "C" G48* D_00872F48;
extern "C" void func_008F13E0(CO_008F1410_008F0960* t, void* p);
extern "C" void func_002F39C0(void* p);
extern "C" void func_002F3A00(void* p, f32 f);
extern "C" void func_008F1AD0(void* s);
extern "C" void func_008F1540(void* s, s32 a);
extern "C" void func_008F1C30(void* s, f32 f);
extern "C" void func_008F33C0(void* s, f32 f);
extern "C" s32 func_008F2260(void* s);
extern "C" void func_00279180(void* s);
extern "C" void func_00417580(void* s);
extern "C" void func_002F39E0(void* p, s32 a);
extern "C" void func_0023B010(void* s, void* p);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" void func_008F28F0(void* s);
extern "C" void func_00388EA0(void* a, void* b);
extern "C" void func_008F1ED0(void* s);
extern "C" void func_008F1E30(void* s);
extern "C" void func_008F1F30(void* s);
extern "C" void func_008F11E0(u8* self, f32 dt) {
    if (*(s32*)(self + 0xA8C)) {
        {
            CO_008F1410_008F0960 t(new CC_002F3960);
            func_008F13E0(&t, self + 0xBE8);
        }
        func_002F39C0(*(void**)(self + 0xBE8));
        func_002F3A00(*(void**)(self + 0xBE8), 2.5f);
        func_008F1AD0(self);
        func_008F1540(self, *(s32*)(self + 0xA3C));
        s32 saved = *(s32*)(self + 0xAA8);
        *(s32*)(self + 0xAA8) = 1;
        func_008F1C30(self, dt);
        *(s32*)(self + 0xAA8) = saved;
        *(s32*)(self + 0xA8C) = 0;
    }
    func_008F33C0(self, dt);
    func_008F1C30(self, dt);
    if (*(s32*)(self + 0xA9C) == 1) *(s32*)(self + 0xAA0) = func_008F2260(self);
    func_00279180(self);
    func_00417580(self);
    void* b = *(void**)(self + 0xBE8);
    if (b) func_002F39E0(b, ((UnkVirt_008F11E0*)self)->v24());
    func_0023B010(self, self + 0x4D0);
    func_001F9D00(self + 0x4D0);
    bool below = func_001F9D00(self + 0x4D0).y < -2000.0f;
    if (below) *(u16*)(self + 4) |= 1;
    if (*(s32*)(self + 0xBD8)) func_008F28F0(self);
    func_00388EA0(self + 0xBE0, self + 0x520);
    func_008F1ED0(self);
    func_008F1E30(self);
    func_008F1F30(self);
    if (D_00872F48->unk34) *(u16*)(self + 4) |= 1;
}
