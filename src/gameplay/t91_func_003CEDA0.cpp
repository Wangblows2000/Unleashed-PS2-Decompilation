#include "common.h"
class UnkVirt_003CEDA0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a); };
struct O;
typedef void (O::*PM)();
struct Ent { s32 id; f32 f; char pad[8]; PM pm; };
struct O {
    char pad[0xC0];
    char pC0[0x170 - 0xC0];
    s32 f170;
    char pad174[4];
    s32 f178;
    f32 f17C;
    s32 f180;
};
extern "C" Ent D_007F2E90[];
extern "C" char D_0087C600[];
extern "C" char D_00891280[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" UnkVirt_003CEDA0* func_00109540(O* s, s32 a);
extern "C" void func_002AF3C0(void* a);
extern "C" void func_002AF400(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_002AF780(void* a, s32 b, void* c, s32 d, s32 e);
extern "C" void func_003CEDA0(O* s) {
    if (D_007F2E90[s->f170].pm) {
        (s->*D_007F2E90[s->f170].pm)();
    }
    func_00109540(s, 0)->v3(s->f180);
    s->f178 = 0;
    s->f17C = D_007F2E90[s->f170].f;
    s32 id = D_007F2E90[s->f170].id;
    void* p;
    void* t;
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00891280);
            D_00872CEC = 1;
        }
        t = D_0087C600;
        D_00873234 = t;
    }
    p = D_00873234;
    func_002AF780(p, id, s->pC0, 0, 1);
}
