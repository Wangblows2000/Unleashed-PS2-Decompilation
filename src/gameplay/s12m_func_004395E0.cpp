#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" int sq_throwerror(void* L, const char* m);
extern "C" void* func_0047D8A0();
extern "C" char func_0047DAA0(void* p);
extern "C" int func_0030A710(const char** out, void* L, int idx);
extern "C" int func_00681890(const char* a, const char* b);
extern "C" void func_00116D90(void* L, f32 v);
extern "C" char D_007F9F90[];
extern "C" char D_007F9FC0[];
extern "C" char D_007F9FE0[];
extern "C" char D_007FA000[];
extern "C" char D_007FA020[];
extern "C" char D_007FA040[];
extern "C" char D_007FA050[];
extern "C" char D_007FA070[];
extern "C" char D_007FA090[];
extern "C" char D_007FA0B0[];
extern "C" char D_007FA0C8[];
extern "C" char D_007FA0E0[];
extern "C" f32 D_008736B0;
extern "C" f32 D_0087209C;
extern "C" f32 D_008720A0;
extern "C" f32 D_008720A4;
extern "C" f32 D_008720B0;
extern "C" f32 D_008720A8;
extern "C" f32 D_008720B4;
extern "C" f32 D_008720AC;
extern "C" f32 D_008720B8;
extern "C" f32 D_008720BC;
extern "C" f32 D_008720C0;
extern "C" f32 D_008720C4;
extern "C" f32 D_008720C8;
extern "C" f32 D_008736B4;
extern "C" f32 D_008736B8;

struct LArgs {
    int n;
    void* L;
    LArgs(void* l) : n(func_00119AD0(l)), L(l) {}
    void Push(f32 v) { func_00116D90(L, v); }
};

extern "C" int clNPCTalk_SQ_GetParam(void*, void* L) {
    LArgs a(L);
    int n = a.n;
    if (n != 2) {
        return sq_throwerror(a.L, D_007F9F90);
    }
    bool flag = func_0047DAA0(func_0047D8A0()) == 0 ? true : false;
    const char* s;
    if (!func_0030A710(&s, L, 2)) {
        return sq_throwerror(a.L, D_007F9F90);
    }
    if (!func_00681890(s, D_007F9FC0)) { a.Push(D_008736B0); return 1; }
    if (!func_00681890(s, D_007F9FE0)) { a.Push(D_0087209C); return 1; }
    if (!func_00681890(s, D_007FA000)) { a.Push(D_008720A0); return 1; }
    if (!func_00681890(s, D_007FA020)) {
        if (flag) { a.Push(D_008720A4); return 1; } else { a.Push(D_008720B0); return 1; }
    }
    if (!func_00681890(s, D_007FA040)) {
        if (flag) { a.Push(D_008720A8); return 1; } else { a.Push(D_008720B4); return 1; }
    }
    if (!func_00681890(s, D_007FA050)) {
        if (flag) { a.Push(D_008720AC); return 1; } else { a.Push(D_008720B8); return 1; }
    }
    if (!func_00681890(s, D_007FA070)) { a.Push(D_008720BC); return 1; }
    if (!func_00681890(s, D_007FA090)) { a.Push(D_008720C0); return 1; }
    if (!func_00681890(s, D_007FA0B0)) { a.Push(D_008720C4); return 1; }
    if (!func_00681890(s, D_007FA0C8)) { a.Push(D_008720C8); return 1; }
    if (!func_00681890(s, D_007FA0E0)) {
        if (flag) { a.Push(D_008736B4); return 1; } else { a.Push(D_008736B8); return 1; }
    }
    func_00116D90(a.L, 0.0f);
    return 1;
}
/* clNPCTalk_SQ_GetParam was func_004395E0 (address 0x004395E0); evidence: analysis/naming/names.csv */
