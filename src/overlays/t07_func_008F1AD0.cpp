#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
extern void* D_00872F58;
extern void* D_00872FCC;
extern void* D_008731BC;
extern "C" u8 D_007A7090[];
extern "C" u8 D_007C2DC0[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" s32 func_001FEF90(void* w, const CC_001FE690& a, const CC_001FE960& b);
extern "C" void* func_000D6BD0(int);
extern "C" void* CCharacterProxy_Construct(void* o, BB* owner, void* shape, void* pos, void* rot, s32 f, void* d);
extern "C" void func_00201C50(void* o, s32 a, void* b);
extern "C" void func_00213000(void* o, f32 v);
extern "C" void func_002115A0(void* o, const CVector_ENM_DAY& v);
extern "C" void func_00211700(void* o, void* d);
extern "C" void func_008F1AD0(char* t) {
    if (*(void**)(t + 0xA80) == 0) {
        V4 a(0.0f, 1.5f, 0.0f, 0.0f);
        V4 b(0.0f, 0.95f, 0.0f, 0.0f);
        s32 f = func_001FEF90(D_00872FCC, CC_001FE690(), CC_001FE960(0x13));
        H* p = func_00552A30(D_00872F58, 0x40, 0x26);
        p->sz = 0x40;
        if (p) p = (H*)hkpCapsuleShape_Construct(p, &a, &b, 0.8f);
        *(void**)(t + 0xA84) = p;
        char* o = (char*)func_000D6BD0(0x1B0);
        if (o) {
            char* rot = t + 0x530;
            char* pos = t + 0x520;
            o = (char*)CCharacterProxy_Construct(o, (BB*)(SS*)t, *(void**)(t + 0xA84), pos, rot, f, D_007A7090);
        }
        *(void**)(t + 0xA80) = o;
        func_00201C50(o, 0x2002, D_008731BC);
        func_00213000(*(void**)(t + 0xA80), 0.1f);
        func_002115A0(*(void**)(t + 0xA80), CVector_ENM_DAY(0.0f, 0.0f, 0.0f));
        func_00211700(*(void**)(t + 0xA80), D_007C2DC0);
    }
}
