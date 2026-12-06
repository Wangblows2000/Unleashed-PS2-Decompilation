/* t26: ENM_NIGH 0x008FF730, 420 bytes. One-shot ground probe: move the collision probe at +0x640 to the position, sweep it and, on a hit, notify the effect manager with the current matrix and latch +0x704; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40(const M40* o) { func_001FA490(this, o); }
};
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_NIGH() {}
};
struct H { u8 hit; u8 pad[15]; CVector_ENM_NIGH n; CVector_ENM_NIGH p; u8 tail[0x10]; H() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {} };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983650[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
void func_00212DD0(void* o, const void* v);
void func_002119A0(void* o, const void* v);
void func_0020F470(void* o, f32 v);
CVector_ENM_NIGH func_00212E20(void* o);
CVector_ENM_NIGH func_008D29C0(const void* v);
CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH* v);
CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
void func_00211A00(void* o, H* h, const CVector_ENM_NIGH& v, s32 a, f32 f);
}
inline void* GetMgr0() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983650);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_008FF730(u8* self) {
    if (*(s32*)(self + 0x704) != 0) return;
    func_00212DD0(*(void**)(self + 0x640), self + 0x520);
    func_002119A0(*(void**)(self + 0x640), self + 0x650);
    func_0020F470(*(void**)(self + 0x640), 1.0f / 60.0f);
    CVector_ENM_NIGH v = func_00212E20(*(void**)(self + 0x640));
    H h;
    CVector_ENM_NIGH a = func_008D29C0(self + 0x650);
    func_008D0250(&a, func_001F93C0(&a));
    func_00211A00(*(void**)(self + 0x640), &h, func_008D29C0(&a), 1, 1.0f / 60.0f);
    if (h.hit) {
        M40 m((M40*)(self + 0x4D0));
        func_002AF780(GetMgr0(), 0, &m, 0, 1);
        *(s32*)(self + 0x704) = 1;
    }
    func_008D0250(self + 0x520, v);
}
