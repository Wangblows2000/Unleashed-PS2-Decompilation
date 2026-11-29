#include "common.h"
struct CO_000DCC90_000D2760 {
    char pad[0xC];
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
class UnkVirtP_00177B70 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();  virtual void v41(int); };
class UnkVirtSB_00177B70 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();  virtual void v10(); };
class UnkVirtS_00177B70 : public UnkVirtSB_00177B70 { public: char pad4[0x34]; char map[4]; char end[4]; };
class UnkVirtO_00177B70 { public: virtual void v0(); virtual s32* v1(); };
struct Node { char p0[0x18]; UnkVirtO_00177B70* o; };
extern "C" {
extern char* D_00870B78;
extern char* D_00870B7C;
extern char D_007AECB0[];
extern char D_007AECC0[];
extern s32 D_007A6000[];
extern s32 D_007AE870[];
extern f32 D_00872E38;
UnkVirtP_00177B70* func_00164070();
int func_001856C0(UnkVirtP_00177B70*, int);
void func_0016E760(UnkVirtP_00177B70*, CO_000DCC90_000D2760*);
void func_0016E590(UnkVirtP_00177B70*, CO_000DCC90_000D2760*);
void func_00176AD0(Node**, char*, CO_000DCC90_000D2760*);
int func_00681890(s32, s32);
u8 func_00176A80(UnkVirtO_00177B70**);
void func_00191E20(UnkVirtP_00177B70*);
void func_002D62C0(char*, int);
int func_00167510(s32, s32*, f32*, int);
f32 func_00167660(s32);
f32 func_00184230(UnkVirtP_00177B70*);
void func_0016E2C0(UnkVirtP_00177B70*, int);
void func_00176D50(UnkVirtS_00177B70*);
}
static inline f32 getk(UnkVirtP_00177B70* p, int idx) {
    s32 h;
    f32 w;
    if (func_00167510(*(s32*)((char*)p + 0x114), &h, &w, idx)) return w * func_00167660(h);
    return D_00872E38;
}
extern "C" void func_00177B70(UnkVirtS_00177B70* s) {
    u8 r;
    UnkVirtP_00177B70* p = func_00164070();
    if (func_001856C0(p, 0x30)) {
        CO_000DCC90_000D2760 a(D_00870B78);
        func_0016E760(p, &a);
        return;
    }
    {
        CO_000DCC90_000D2760 b(D_00870B7C);
        func_0016E590(p, &b);
    }
    r = 0;
    {
        CO_000DCC90_000D2760 k(D_007AECB0);
        Node* it;
        func_00176AD0(&it, s->map, &k);
        if (it != (Node*)s->end) {
            UnkVirtO_00177B70* o = it->o;
            s32* t = o ? o->v1() : D_007A6000;
            if (func_00681890(*t, D_007AE870[0]) == 0) r = func_00176A80(&it->o);
        }
    }
    if (!r) {
        func_00191E20(p);
        func_002D62C0((char*)p + 0x3FC, 10);
        p->v41(3);
    }
    f32 lim = getk(p, 0x3E);
    if (!(func_00184230(p) <= lim)) {
        s->v10();
        return;
    }
    r = 0;
    {
        CO_000DCC90_000D2760 k(D_007AECC0);
        Node* it;
        func_00176AD0(&it, s->map, &k);
        if (it != (Node*)s->end) {
            UnkVirtO_00177B70* o = it->o;
            s32* t = o ? o->v1() : D_007A6000;
            if (func_00681890(*t, D_007AE870[0]) == 0) r = func_00176A80(&it->o);
        }
    }
    if (r) func_0016E2C0(p, 9);
    else func_0016E2C0(p, 8);
    func_00176D50(s);
}
