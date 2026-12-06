#include "common.h"
class CO_000DCC90_000D2760 {
public:
    u32 w0; char c[4]; u32 p;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
    const char* c_str() const { return (w0 & 1) ? (const char*)p : (const char*)this + 1; }
};
typedef CO_000DCC90_000D2760 Str;
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S { char pad[0xFC]; f32 fFC[9]; f32 f120; char pad2[0x18C - 0x124]; char f18C[0x18]; char f1A4[4]; };
extern const char* D_00871A50;
extern f32 D_00871A54;
extern f32 D_00871A58;
extern f32 D_00871A68;
extern "C" void* D_00872F48;
extern "C" char D_007D5060[], D_007D5158[], D_007D52F8[], D_007D4FB0[], D_0087F7B0[];
extern "C" void func_00681230(char*, const char*, ...);
extern "C" Str func_00332800(S*, u32);
extern "C" Str func_00332870(S*, u32);
extern "C" void func_00218D20(void*, const char*, const char*, char*);
extern "C" u32 func_001EE370(void*);
extern "C" f32 func_001EE390(void*, u32);
extern "C" f32 func_00332690(S*);
extern "C" void func_003383F0(S*);
extern "C" void func_00338B20(S*);
extern "C" void func_00338F00(S*);
extern "C" s32 func_0010D340(void*);
extern "C" void func_00217920(void*, void*);
static inline void row(S* s, u32 i, char* buf) {
    Str a = func_00332800(s, i);
    Str b = func_00332870(s, i);
    func_00218D20(s->f1A4, a.c_str(), b.c_str(), buf);
}
extern "C" void func_00339D50(S* s) {
    char buf[0x28];
    func_00681230(buf, D_00871A50, 0, 0, 0);
    for (u32 i = 0; i < 8; i++) {
        row(s, i, buf);
    }
    func_00218D20(s->f1A4, D_007D5060, D_007D5158, buf);
    u32 n = func_001EE370(D_00872F48);
    for (u32 j = 0; j < n; j++) {
        f32 v = D_00871A58 * D_00871A54;
        f32 r = func_001EE390(D_00872F48, j);
        r = (v <= r) ? v - D_00871A68 : r;
        s->fFC[j] = r;
    }
    f32 t = func_00332690(s);
    if (t >= 3600.0f) t = 3599.999f;
    s->f120 = t;
    func_001EE370(D_00872F48);
    func_00332690(s);
    func_003383F0(s);
    func_00338B20(s);
    func_00338F00(s);
    if (func_0010D340(D_0087F7B0) == 0) {
        { CSDLIB_RCPtr_CSDLIB_CScene a(s->f18C, D_007D52F8, D_007D4FB0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
        func_00217920(s->f18C, D_007D52F8);
    }
}
