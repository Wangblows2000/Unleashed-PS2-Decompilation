#include "common.h"
extern "C" void func_00517E30(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const void* q) { func_00517E30(this, q); }
    virtual ~CVector() {}
};
struct Q392A00 { f32 x, y, z, w; };
struct S392A00 {
    char pad0[0x178];
    char p178[0xC];
    char p184[0x20];
    f32 f1A4, f1A8, f1AC, f1B0;
};
extern "C" void func_001FA0A0(void* m);
extern "C" void func_001FA0B0(void* m, const CVector* v);
extern "C" Q392A00 func_00516E40(const void* s);
extern "C" void func_001F9E80(void* m, const Q392A00* q);
extern "C" void func_001F9F50(void* m, s32 a);
extern "C" void func_00392A00(S392A00* self, void* m) {
    func_001FA0A0(m);
    func_001FA0B0(m, &CVector(self->p178));
    func_001F9E80(m, &func_00516E40(self->p184));
    func_001F9F50(m, (s32)(182.04443359375f * self->f1A8));
    func_001FA0B0(m, &CVector(0.0f, 0.0f, -self->f1A4));
    func_001FA0B0(m, &CVector(0.0f, self->f1B0, 0.0f));
    func_001F9F50(m, (s32)(182.04443359375f * self->f1AC));
}
