#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948A00[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
}
inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948A00);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr1*)D_009481A0;
    }
    return D_00873264;
}
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct P922DF0 {
    f32 x, y, z;
    P922DF0(const CVector_ENM_DAY& v) : x(v.x), y(v.y), z(v.z) {}
};
struct M922DF0 { f32 m[16]; };
extern "C" char D_009449C0[];
extern "C" char D_00944A08[];
extern "C" s32 func_00680488();
extern "C" s32 func_0039CCF0(void* p, const char* name, M922DF0* out, void* m);
extern "C" CVector_ENM_DAY func_001F9D00(M922DF0* m);
extern "C" s32 func_002C5D30(s32 id, P922DF0* p, s32 a, s32 b, f32 f);
extern "C" void func_00922DF0(char* self, s32 arg) {
    s32 k = func_00680488() % 2;
    for (s32 i = 0; i < 2; i++) {
        char* e = self + i * 4;
        s32* cur = (s32*)(e + 0x1718);
        if (*cur == arg) return;
        s32* idp = (s32*)(e + 0x1710);
        s32 id = *idp;
        if (id >= 0) {
            Mgr1* m = GetMgr1();
            if (m && m->on && m->impl) func_002C5000(m->impl, id, -1, -1);
            *idp = -1;
        }
        if (arg != -1) {
            if (i == k) {
                *(s32*)(e + 0x1720) = 2;
            } else {
                M922DF0 mt;
                func_0039CCF0(*(void**)(self + 0x594), i == 0 ? D_009449C0 : D_00944A08, &mt, self + 0x4D0);
                P922DF0 p(func_001F9D00(&mt));
                *idp = func_002C5D30(arg, &p, 0, 0, 0.0f);
            }
        }
        *cur = arg;
    }
}
