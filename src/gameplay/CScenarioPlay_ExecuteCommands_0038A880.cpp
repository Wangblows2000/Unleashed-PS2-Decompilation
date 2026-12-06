#include "common.h"
struct Op { f32 time; s32 type; char pad[0x58]; };
struct Snd { char pad[0x350]; f32 vol; };
struct Mgr { char pad[0x6F8]; Snd* snd; };
struct Res { char pad[0x24]; s32 state; };
struct S {
    char pad0[4]; u16 flags; char pad1[0x4C - 6]; s32 f4C; char pad2[0x6C - 0x50]; f32 t6C; f32 t70; Op* op; Res* res;
    char pad3[0xC4 - 0x7C]; s32 fC4; s32 fC8; char pad4[0x1D0 - 0xCC]; s32 f1D0; u8 b1D4; u8 b1D5; u8 b1D6; char pad5;
    f32 f1D8; char pad6[0x1E0 - 0x1DC]; f32 f1E0; s32 f1E4; char pad7[0x1F0 - 0x1E8]; char sub[4];
};
extern "C" s32 func_0038AF60(S*, void*);
extern "C" s32 func_0038B210(S*, void*);
extern "C" s32 CScenarioPlay_OpPlayCSD(S*, void*);
extern "C" s32 func_0038B6B0(S*, void*);
extern "C" s32 func_0038BA60(S*, void*);
extern "C" s32 func_0038BAB0(S*, void*);
extern "C" s32 func_0038BAD0(S*, void*);
extern "C" s32 func_0038BC00(S*, void*);
extern "C" s32 func_0038BC10(S*, void*);
extern "C" s32 func_0038BC20(S*, void*);
extern "C" s32 func_0038BC70(S*, void*);
extern "C" s32 CScenarioPlay_OpSendActorMessage(S*, void*);
extern "C" s32 func_0038BEC0(S*, void*);
extern "C" s32 func_0038BEE0(S*, void*);
extern "C" s32 func_0038BF90(S*, void*);
extern "C" s32 CScenarioPlay_OpCalcVariable(S*, void*);
extern "C" s32 func_0038C2E0(S*, void*);
extern "C" s32 func_0038C3F0(S*, void*);
extern "C" s32 func_0038C570(S*, void*);
extern "C" s32 func_0038C5B0(S*, void*);
extern "C" s32 func_0038C630(S*, void*);
extern "C" s32 func_0038C6A0(S*, void*);
extern "C" s32 func_0038C6D0(S*, void*);
extern "C" s32 func_0038C820(S*, void*);
extern "C" s32 func_0038CDE0(S*, void*);
extern "C" s32 func_0038CE00(S*, void*);
extern "C" s32 func_0038CE10(S*, void*);
extern "C" s32 func_0038CF30(S*, void*);
extern "C" s32 func_0038D170(S*, void*);
extern "C" s32 func_0038D1F0(S*, void*);
extern "C" s32 func_0038D320(S*, void*);
extern "C" s32 func_0038D3E0(S*, void*);
extern "C" s32 func_0038D440(S*, void*);
extern "C" s32 func_0038D5A0(S*, void*);
extern "C" void func_0038C270(S*, void*);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" s32 func_001ED790(void*, s32, s32);
extern "C" s32 func_00299560(Snd*);
extern "C" void func_00299550(Snd*, f32);
extern "C" void func_002994E0(Snd*, s32);
extern "C" void func_00298C50(Snd*, s32, s32);
extern "C" void func_0038DB60(void*, f32);
extern "C" void* func_00364F90();
extern "C" s32 func_0036CE50(void*);
extern "C" void* func_0042D1F0();
extern "C" void func_0042D560(void*, s32);
extern "C" void func_002F9550(s32);
extern "C" void* D_00872F48;
extern "C" Mgr* D_00872CE8;
extern "C" s32 D_0087F7B0[];
extern "C" void CScenarioPlay_ExecuteCommands(S* s, f32 dt) {
    if (s->op == 0) {
        s->flags |= 1;
        return;
    }
    if (s->fC4 == 0) {
        s->fC4 = func_001ED750(D_00872F48, 0, 0);
        s->fC8 = func_001ED790(D_00872F48, 0, 0);
    }
    if (s->res && !s->b1D5) {
        Snd* p = D_00872CE8->snd;
        if (p) {
            if (func_00299560(p)) s->b1D5 = 1;
            else if (p->vol < s->f1D8 && p->vol <= 1.0f) s->b1D5 = 1;
            s->f1D8 = p->vol;
        }
    }
    s32 r = 0;
    s32 stop = 0;
    while (s->op->type != 0x25) {
        if (!(s->op->time <= s->t6C)) break;
        switch (s->op->type) {
        case 0: r = func_0038AF60(s, (char*)s->op + 0x10); break;
        case 1: r = func_0038B210(s, (char*)s->op + 0x10); break;
        case 2: r = CScenarioPlay_OpPlayCSD(s, (char*)s->op + 0x10); break;
        case 3: r = func_0038B6B0(s, (char*)s->op + 0x10); break;
        case 4: r = func_0038BA60(s, (char*)s->op + 0x10); break;
        case 5: r = func_0038BAB0(s, (char*)s->op + 0x10); break;
        case 6: r = func_0038BAD0(s, (char*)s->op + 0x10); break;
        case 7: r = func_0038BC00(s, (char*)s->op + 0x10); break;
        case 8: r = func_0038BC10(s, (char*)s->op + 0x10); stop = 1; break;
        case 9: r = func_0038BC20(s, (char*)s->op + 0x10); break;
        case 10: r = func_0038BC70(s, (char*)s->op + 0x10); break;
        case 11: r = CScenarioPlay_OpSendActorMessage(s, (char*)s->op + 0x10); break;
        case 12: r = func_0038BEC0(s, (char*)s->op + 0x10); break;
        case 13: r = func_0038BEE0(s, (char*)s->op + 0x10); break;
        case 23:
            r = func_0038BF90(s, (char*)s->op + 0x10);
            if (!r) func_0038C270(s, (char*)s->op + 0x1C);
            break;
        case 19: func_0038C270(s, (char*)s->op + 0x10); break;
        case 14: r = 1; break;
        case 15: r = 0; break;
        case 16: r = CScenarioPlay_OpCalcVariable(s, (char*)s->op + 0x10); break;
        case 17: r = func_0038C2E0(s, (char*)s->op + 0x10); break;
        case 18: r = func_0038C3F0(s, (char*)s->op + 0x10); break;
        case 20: r = func_0038C570(s, (char*)s->op + 0x10); break;
        case 21: r = func_0038C5B0(s, (char*)s->op + 0x10); break;
        case 22: r = func_0038C630(s, (char*)s->op + 0x10); break;
        case 24: r = func_0038C6A0(s, (char*)s->op + 0x10); break;
        case 25: r = func_0038C6D0(s, (char*)s->op + 0x10); break;
        case 26: r = func_0038C820(s, (char*)s->op + 0x10); break;
        case 27: r = func_0038CDE0(s, (char*)s->op + 0x10); break;
        case 28: r = func_0038CE00(s, (char*)s->op + 0x10); break;
        case 29: r = func_0038CE10(s, (char*)s->op + 0x10); break;
        case 30: r = func_0038CF30(s, (char*)s->op + 0x10); break;
        case 31: r = func_0038D320(s, (char*)s->op + 0x10); break;
        case 32: r = func_0038D3E0(s, (char*)s->op + 0x10); break;
        case 33: r = func_0038D440(s, (char*)s->op + 0x10); break;
        case 34: r = func_0038D170(s, (char*)s->op + 0x10); break;
        case 35: r = func_0038D1F0(s, (char*)s->op + 0x10); break;
        case 36: r = func_0038D5A0(s, (char*)s->op + 0x10); break;
        }
        if (r == 1 || s->b1D6 == 1) {
            s->op++;
            if (stop) break;
        } else {
            break;
        }
    }
    dt /= 60.0f;
    func_0038DB60(s->sub, dt);
    if (!stop) {
        s->t6C += dt;
        s->t70 += dt;
    }
    if (s->f4C == 1 && s->t70 > 25.0f) s->b1D6 = 1;
    if (s->res) {
        Snd* p = D_00872CE8->snd;
        if (s->f1E4 && p) func_00299550(p, s->f1E0);
        if (s->res->state == 1 && p && func_00299560(p)) {
            func_002994E0(p, 0);
            func_00298C50(p, s->f1D0, 0);
            s->res = 0;
            s->f1D0 = -1;
        }
    }
    s32 t = s->op->type;
    if (t == 0xF || t == 0x25) {
        s->op = 0;
        if (s->f4C == 0) {
            if (func_0036CE50(func_00364F90()) == 1 && D_0087F7B0[0] == 0x35) func_0042D560(func_0042D1F0(), 0x10);
            else func_0042D560(func_0042D1F0(), 0x6E);
        }
        if (s->res) {
            func_002994E0(D_00872CE8->snd, 0);
            s->res = 0;
            if (s->b1D4 == 1) {
                func_002F9550(0);
                s->b1D4 = 0;
            }
        }
    }
}
/* CScenarioPlay_ExecuteCommands was func_0038A880 (address 0x0038A880); evidence: analysis/naming/names.csv */
