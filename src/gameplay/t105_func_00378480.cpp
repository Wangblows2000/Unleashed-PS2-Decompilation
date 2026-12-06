#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_0087C600;
extern W19B D_00890C28;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AFBD0(S509*, s32);
extern "C" void Enemy_Destruct(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
class UnkVirt_00378480 { public: virtual ~UnkVirt_00378480(); };
class UnkRef_00378480 { public: virtual ~UnkRef_00378480(); u16 u4; s16 s6; };
extern "C" u8 D_00855050[];
extern "C" u8 D_00855080[];
extern "C" u8 D_0084A2C0[];
struct Self {
    char p0[0x1C]; void* vt1C; char p20[0x48 - 0x20]; void* vt48; char p4C[0x598 - 0x4C];
    UnkRef_00378480* x598; UnkVirt_00378480* x59C;
    char v5A0[0x10]; char v5B0[0x10]; char v5C0[0x10]; char v5D0[0x10]; char p5E0[8]; s32 x5E8;
};
static inline void rel(UnkRef_00378480* p) {
    if (p->u4) {
        if (--p->s6 == 0) delete p;
    }
}
static inline void kill(Self* s) {
    if (s->x59C) {
        delete s->x59C;
        s->x59C = 0;
    }
}
static inline void vdt(char* m) {
    if (m) *(void**)(m + 0xC) = D_0084A2C0;
}
extern "C" Self* EnemyShotBase_Destruct(Self* self, s16 flag) {
    if (self) {
        self->vt1C = D_00855050;
        self->vt48 = D_00855080;
        if (self->x598) {
            rel(self->x598);
            self->x598 = 0;
        }
        if (self->x59C) kill(self);
        if (self->x5E8 >= 0) {
            if (!D_00873234) {
                if (!D_00872CEC) {
                    func_002AF3C0(&D_0087C600);
                    func_00539F80(&D_0087C600, func_002AF400, &D_00890C28);
                    D_00872CEC = 1;
                }
                D_00873234 = &D_0087C600;
            }
            func_002AFBD0(D_00873234, self->x5E8);
            self->x5E8 = -1;
        }
        vdt(self->v5D0);
        vdt(self->v5C0);
        vdt(self->v5B0);
        vdt(self->v5A0);
        Enemy_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* EnemyShotBase_Destruct was func_00378480 (address 0x00378480); evidence: analysis/naming/names.csv */
