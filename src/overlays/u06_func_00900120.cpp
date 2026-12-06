#include "common.h"
struct H { char pad[4]; s16 sz; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct BA { char pad[0x20]; };
struct BB { s32 x; };
struct SS : BA, BB {};
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE6E0 { u8 b[0x10]; CC_001FE6E0(); };
extern void* D_00872F58;
extern void* D_00872FAC;
extern "C" u8 D_007A7090[];
extern "C" u8 D_007C2DC0[];
extern "C" u8 D_00971BC8[];
extern "C" void func_000D2990(void* a, void* o, s32 n, void* d, u32 f);
extern "C" CVector_ENM_NIGH func_00900440(void* o);
extern "C" CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpSphereShape_Construct(H* p, f32 r);
extern "C" s32 func_001FEF90(void* w, const CC_001FE690& a, const CC_001FE6E0& b);
extern "C" void* func_000D6BD0(int);
extern "C" void* CCharacterProxy_Construct(void* o, BB* owner, void* shape, void* pos, void* rot, s32 f, void* d);
extern "C" void func_00213000(void* o, f32 v);
extern "C" void func_002115A0(void* o, const CVector_ENM_NIGH& v);
extern "C" void func_00211700(void* o, void* d);
extern "C" void func_00900120(char* t) {
    func_000D2990(t + 0x660, t, 2, D_00971BC8, 0x010003E8);
    func_008D0250(t + 0x6A0, func_008D0250(t + 0x6B0, func_00900440(t)));
    f32 r = *(f32*)(t + 0x628) / 10.0f;
    H* p = func_00552A30(D_00872F58, 0x20, 0x26);
    p->sz = 0x20;
    if (p) p = (H*)hkpSphereShape_Construct(p, r);
    *(void**)(t + 0x648) = p;
    s32 f = func_001FEF90(D_00872FAC, CC_001FE690(), CC_001FE6E0());
    char* o = (char*)func_000D6BD0(0x1B0);
    if (o) {
        char* rot = t + 0x530;
        char* pos = t + 0x520;
        o = (char*)CCharacterProxy_Construct(o, (BB*)(SS*)t, *(void**)(t + 0x648), pos, rot, f, D_007A7090);
    }
    *(void**)(t + 0x640) = o;
    func_00213000(*(void**)(t + 0x640), 0.1f);
    func_002115A0(*(void**)(t + 0x640), CVector_ENM_NIGH(0.0f, 0.0f, 0.0f));
    func_00211700(*(void**)(t + 0x640), D_007C2DC0);
}
