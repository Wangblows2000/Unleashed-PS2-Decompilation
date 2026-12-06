#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct Q { f32 x, y, z, w; };
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; };
struct B16 { u8 b[0x10]; };
struct CC_001FE690 : B16 { CC_001FE690(); };
struct CC_001FE730 : B16 { CC_001FE730(s32 a); };
struct CC_001FE960 : B16 { CC_001FE960(s32 a); };
struct T16 { char pad[0x10]; };
extern "C" void func_00985040(T16* o, const void* s);
extern "C" void func_00985AF0(T16* o, s32 f);
struct E {
    s32 type; s32 u4; u8 u8_[0x100]; f32 f108, f10C, f110, f114, f118, f11C, f120; s32 u124;
};
struct O { u8 p0[0xA94]; s32 uA94[7]; s32 uAB0[7]; };
extern "C" E D_0099D230[];
extern "C" Q D_007C2DC0;
extern "C" M D_007C2DE0;
extern void* D_0087300C;
extern void* D_00872F94;
extern void* D_00872F58;
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" s32 hkpCapsuleShape_Construct(H* p, const V4& a, const V4& b, f32 r);
extern "C" void* func_001FEF90(void* d, const B16& a, const B16& b);
extern "C" Q func_001F8AC0(const CVector_PHOENIX& v, s32 n);
extern "C" void func_0023AD20(O* s);
extern "C" void func_0023B0A0(O* s, s32 a);
extern "C" s32 func_0023AD70(O* s, const T16* c, s32 h, void* g, M* m);
extern "C" void func_009875B0(O* s, s32 b, M* m);
extern "C" void func_001F9E80(M* m, const Q* q);
extern "C" void func_009867E0(O* s) {
    func_0023AD20(s);
    T16 o;
    M m;
    Q q = D_007C2DC0;
    void* g;
    for (u32 i = 0; i < 7; i++) {
        func_001FA490(&m, &D_007C2DE0);
        q = D_007C2DC0;
        E* e = &D_0099D230[i];
        if (e->u124) {
            switch (e->type) {
            case 0:
                g = D_0087300C;
                goto rotx;
            case 1:
                g = func_001FEF90(D_00872F94, CC_001FE690(), CC_001FE960(0x10));
                goto rotx;
            case 2:
                g = func_001FEF90(D_00872F94, CC_001FE730(0x2B), CC_001FE960(0x1B));
            rotx:
                q = func_001F8AC0(CVector_PHOENIX(1.0f, 0.0f, 0.0f), 0x3FFF);
                break;
            case 3: case 4: case 5: case 6:
                q = func_001F8AC0(CVector_PHOENIX(0.0f, 0.0f, -1.0f), 0x3FFF);
                g = D_0087300C;
                break;
            }
            func_009875B0(s, e->u4, &m);
            func_001F9E80(&m, &q);
            V4 a(e->f108, e->f10C, e->f110, 0.0f);
            V4 b(e->f114, e->f118, e->f11C, 0.0f);
            H* p = func_00552A30(D_00872F58, 0x40, 0x26);
            p->sz = 0x40;
            if (p) p = (H*)hkpCapsuleShape_Construct(p, a, b, e->f120);
            s->uAB0[e->type] = (s32)p;
            func_00985040(&o, e->u8_);
            s->uA94[e->type] = func_0023AD70(s, &o, s->uAB0[e->type], g, &m);
            func_00985AF0(&o, -1);
        }
    }
    func_0023B0A0(s, 1);
}
