#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() {}
    virtual ~CVector_ENM_DAY() {}
};
struct M8D59F0 { f32 m[16]; };
struct O8D59F0 {
    u8 pad0[0x520];
    u8 unk520[0x10];
    u8 unk530[0xA60 - 0x530];
    CVector_ENM_DAY unkA60;
    u8 padA70[0xAB0 - 0xA70];
    u8 unkAB0[0x10];
};
extern "C" char D_007C2DE0[];
extern "C" void func_001F94C0(CVector_ENM_DAY* v);
extern "C" CVector_ENM_DAY func_008D0870(void* a, const char* name);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
extern "C" void func_001FA490(M8D59F0* out, void* in);
extern "C" void func_001F9E80(M8D59F0* m, void* p);
extern "C" CVector_ENM_DAY func_001F9C80(M8D59F0* m);
extern "C" void func_00278C80(O8D59F0* self, CVector_ENM_DAY* v, CVector_ENM_DAY* w, f32 a, f32 b, f32 c);
extern "C" void func_008D59F0(O8D59F0* self, const char* name) {
    CVector_ENM_DAY v;
    func_001F94C0(&v);
    func_008CF260(&v, func_008D0AE0(func_008D0870(self->unkAB0, name), self->unk520));
    M8D59F0 m;
    func_001FA490(&m, D_007C2DE0);
    func_001F9E80(&m, self->unk530);
    func_008CF260(&self->unkA60, func_001F9C80(&m));
    func_00278C80(self, &v, &self->unkA60, 0.1f, 4.0f, 10.0f);
}
