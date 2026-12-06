#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class CMessage { public: s32 a; char pad[8]; virtual ~CMessage() {} };
class Message_MsgResetVelocity : public CMessage { public: Message_MsgResetVelocity() { a = 0; } virtual ~Message_MsgResetVelocity() {} };
class UnkVirt_004C65A0 { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(Message_MsgResetVelocity*);
};
extern "C" {
CVector func_001F9D00(void*);
int func_001F81F0(const CVector&, f32);
void func_002AF3C0(void*);
void func_002AF400();
void func_002C2510(void*);
void func_002C2570();
void func_00539F80(void*, void (*)(), void*);
int func_002AF780(char*, int, void*, int, int);
int func_001ED7D0(int, int, int);
UnkVirt_004C65A0* func_001ED790(int, int, int);
void GimEntrWarpGate_SendMsgSetOutOfControl(void*, int);
void func_004C6CF0(void*);
int func_002AF860(char*, int);
int func_00364F90();
void func_0036B990(int, int);
int func_00368520(int);
void func_003684D0(int, int);
void func_0010D9C0(char*, int, int);
void func_002C1300(int);
void func_002C1FC0(int, int, int);
extern s8 D_00872CEC;
extern char* D_00873234;
extern char D_0087C600[];
extern char D_008985D0[];
extern s8 D_00872C2C;
extern char* D_00873264;
extern char D_00874A00[];
extern char D_008985E0[];
extern int D_00872F48;
extern char D_0087F7B0[];
}

static inline char* GetA() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_008985D0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}

static inline char* GetB() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_008985E0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}

static inline int MsgId(int k) {
    int tbl[7] = { 0x35, 0x59, 0x3b, 0x41, 0x47, 0x4d, 0x53 };
    return tbl[k];
}

struct S12c4C65A0 { char p0[0xC0]; char pos[0x19C - 0xC0]; int f19C; int f1A0; int f1A4; int f1A8; };

extern "C" void GimEntrWarpGate_vfunc03(S12c4C65A0* self) {
    if (self->f1A0 == -1) return;
    switch (self->f1A8) {
    case 0:
        if (!func_001F81F0(func_001F9D00(self->pos), 0.5f)) return;
        if (self->f1A4 == -1) self->f1A4 = func_002AF780(GetA(), 0x12F, self->pos, 0, 1);
        if (!func_001ED7D0(D_00872F48, 0, 0)) {
            UnkVirt_004C65A0* o = func_001ED790(D_00872F48, 0, 0);
            if (o) {
                Message_MsgResetVelocity m;
                o->v45(&m);
            }
        }
        GimEntrWarpGate_SendMsgSetOutOfControl(self, 1);
        func_004C6CF0(self);
        self->f1A8 = 1;
        break;
    case 1:
        if (!func_002AF860(GetA(), self->f1A4)) self->f1A8 = 2;
        break;
    case 2: {
        GimEntrWarpGate_SendMsgSetOutOfControl(self, 0);
        int k = self->f19C;
        func_0036B990(func_00364F90(), 1);
        switch (func_00368520(func_00364F90())) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6:
            func_003684D0(func_00364F90(), k);
            break;
        default:
            func_003684D0(func_00364F90(), 8);
            break;
        }
        func_0010D9C0(D_0087F7B0, MsgId(k), 0);
        if (*(int*)(GetB() + 8)) {
            func_002C1300(*(int*)(GetB() + 8));
            func_002C1FC0(*(int*)(GetB() + 8), 9, 0);
        }
        break;
    }
    }
}
/* GimEntrWarpGate_vfunc03 was func_004C65A0 (address 0x004C65A0); evidence: analysis/naming/names.csv */
