#include "common.h"
struct H { char pad[4]; s16 sz; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct T16 { u32 w[4]; };
struct CC_001FE730 : T16 { CC_001FE730(s32 n); };
struct CC_001FE690 : T16 { CC_001FE690(); };
struct CC_001FEB90 : T16 { CC_001FEB90(s32 a, s32 b, s32 c, s32 d); };
struct CC_001FE9D0 : T16 { CC_001FE9D0(s32 a, s32 b); };
extern void* D_00872F58;
extern void* D_00872FAC;
extern "C" u8 D_007C2DC0[];
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpCapsuleShape_Construct(H* p, V4* a, V4* b, f32 r);
extern "C" void* func_001FEF90(void* w, const T16& a, const T16& b);
extern "C" void* func_000D6BD0(int);
extern "C" void* CCharacterProxy_Construct(void* o, BB* owner, void* shape, void* pos, void* rot, void* f, void* d);
extern "C" void func_008F16E0(char* t, s32 n);
extern "C" void func_00213000(void* o, f32 v);
extern "C" f32 func_00213010(void* o);
extern "C" void func_002115A0(void* o, const CVector_ENM_NIGH& v);
extern "C" void func_00211700(void* o, void* d);
extern "C" void func_008F14D0(char* t) {
    if (*(void**)(t + 0xC38) == 0 && *(void**)(t + 0xC40) == 0) {
        f32 r = 0.5f * *(f32*)(t + 0x510);
        f32 h = 0.6f * *(f32*)(t + 0x514);
        V4 a(0.0f, r, 0.0f, 0.0f);
        V4 b(0.0f, h - r, 0.0f, 0.0f);
        H* p = func_00552A30(D_00872F58, 0x40, 0x26);
        p->sz = 0x40;
        if (p) p = (H*)hkpCapsuleShape_Construct(p, &a, &b, r);
        *(void**)(t + 0xC38) = p;
        func_008F16E0(t, 0);
        void* k = func_001FEF90(D_00872FAC, CC_001FE730(0x25), CC_001FEB90(0x26, 0x23, 0x25, 0x1B));
        k = func_001FEF90(k, CC_001FE690(), CC_001FE9D0(8, 0x1E));
        CVector_ENM_NIGH pos(*(CVector_ENM_NIGH*)(t + 0x520));
        char* o = (char*)func_000D6BD0(0x1B0);
        if (o) {
            char* rot = t + 0x530;
            o = (char*)CCharacterProxy_Construct(o, (BB*)(SS*)t, *(void**)(t + 0xC38), &pos, rot, k, t + 0xAA0);
        }
        *(void**)(t + 0xC40) = o;
        func_00213000(*(void**)(t + 0xC40), 0.1f);
        func_002115A0(*(void**)(t + 0xC40), CVector_ENM_NIGH(0.0f, func_00213010(*(void**)(t + 0xC40)), 0.0f));
        func_00211700(*(void**)(t + 0xC40), D_007C2DC0);
        *(s32*)(t + 0xA1C) = 1;
        *(char**)(*(char**)(t + 0xC40) + 0xBC) = t + 0xC88;
    }
}
