#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct Q_003974A0 { f32 x, y, z, w; };
extern "C" C_0084A2C0 func_001F9D00(void* m);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* d, const C_0084A2C0& s);
extern "C" Q_003974A0 func_001F9290(void* a, void* b, f32 t);
extern "C" void func_001FA0A0(void* m);
extern "C" void func_001FA0B0(void* m, C_0084A2C0* v);
extern "C" void func_001F9E80(void* m, Q_003974A0* q);
struct S_003974A0 {
    char pad[0x1F0]; char m[0x80]; u8 b270; u8 b271; char pad2[0xE]; char q280[0x10]; char q290[0x10]; f32 t; f32 dt;
};
extern "C" void func_003974A0(S_003974A0* self) {
    C_0084A2C0 pos;
    Q_003974A0 q;
    self->t += self->dt;
    if (self->t >= 1.0f) {
        self->t = 1.0f;
        self->b270++;
        self->b271 = 0;
    }
    func_000DB420(&pos, func_001F9D00(self->m));
    q = func_001F9290(self->q290, self->q280, self->t);
    func_001FA0A0(self->m);
    func_001FA0B0(self->m, &pos);
    func_001F9E80(self->m, &q);
}
