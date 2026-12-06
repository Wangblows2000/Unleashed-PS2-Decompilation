#include "common.h"
#define VV(n) virtual void v##n();
class Self {
public:
    char pad[0x1C];
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6) VV(7) VV(8) VV(9)
    VV(10) VV(11) VV(12) VV(13) VV(14) VV(15) VV(16) VV(17) VV(18) VV(19)
    VV(20) VV(21) VV(22) VV(23) VV(24) VV(25) VV(26) VV(27) VV(28)
    virtual void v29(void*);
    VV(30) VV(31) VV(32) VV(33)
    virtual void* v34();
    char pad2[0xC0 - 0x20];
    char sub[0x19C - 0xC0];
    int kind;
};
class Lay { public: VV(0) VV(1) VV(2) virtual void set(void*); };
struct Tbl { char pad[0x20]; int a[0x11]; int b[0x11]; int c[0x11]; };
struct CC_001FE730 { char b[0x10]; CC_001FE730(int); };
struct CC_001FE6E0 { char b[0x10]; CC_001FE6E0(); };
struct CC_001FE690 { char b[0x10]; CC_001FE690(); };
struct CC_001FE9D0 { char b[0x10]; CC_001FE9D0(int, int); };
struct CC_001FE960 { char b[0x10]; CC_001FE960(int); };
extern "C" void* func_001F7D20(void*);
extern "C" void* func_001FEF90(void*, const CC_001FE730&, const CC_001FE6E0&);
extern "C" void* func_001FEE70(const CC_001FE690&, const void*);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_00108D70(Self*, int, int);
extern "C" void func_00109110(Self*, int, int);
extern "C" void func_00108E40(Self*, int, f32, f32, f32);
extern "C" void AddShapeCollision(Self*, int);
extern "C" void func_001096B0(Self*, int);
extern "C" Lay* func_001090D0(Self*, int);
extern "C" Lay* func_00109540(Self*, int);
extern "C" Lay* func_00109970(Self*, int);
extern "C" void* D_00872FA0;
extern "C" Tbl* D_0087367C;
extern "C" void func_00425860(Self* s) {
    void* m = func_001F7D20(s->v34());
    void* a = func_001FEF90(D_00872FA0, CC_001FE730(0x1D), CC_001FE6E0());
    void* b = func_001FEE70(CC_001FE690(), &CC_001FE9D0(0x10, 0x1B));
    void* c = func_001FEE70(CC_001FE690(), &CC_001FE960(0x10));
    switch (s->kind) {
    default:
        { int x = *(int*)(func_000FDA10(func_000FDA10(m, 3), 0) + 0x18); func_00108D70(s, *(int*)(func_000FDA10(func_000FDA10(m, 3), 0) + 0x14), x); }
        func_001090D0(s, 0)->set(a);
        { int x = *(int*)(func_000FDA10(func_000FDA10(m, 3), 1) + 0x18); func_00109110(s, *(int*)(func_000FDA10(func_000FDA10(m, 3), 1) + 0x14), x); }
        func_00109540(s, 0)->set(b);
        break;
    case 3: case 4: case 5:
        func_00108E40(s, D_0087367C->a[s->kind], 1.0f, 0.5f, 0.4f);
        func_001090D0(s, 0)->set(a);
        { int x = *(int*)(func_000FDA10(func_000FDA10(m, 3), 1) + 0x18); func_00109110(s, *(int*)(func_000FDA10(func_000FDA10(m, 3), 1) + 0x14), x); }
        func_00109540(s, 0)->set(b);
        break;
    case 1: case 2: case 7:
        func_00108E40(s, D_0087367C->a[s->kind], 1.0f, 0.5f, 0.4f);
        func_001090D0(s, 0)->set(a);
        AddShapeCollision(s, D_0087367C->b[s->kind]);
        func_00109540(s, 0)->set(b);
        AddShapeCollision(s, D_0087367C->c[s->kind]);
        func_00109540(s, 1)->set(c);
        break;
    case 0x10:
        func_001096B0(s, D_0087367C->a[s->kind]);
        func_00109970(s, 0)->set(a);
        AddShapeCollision(s, D_0087367C->b[s->kind]);
        func_00109540(s, 0)->set(b);
        break;
    }
    s->v29(s->sub);
}
