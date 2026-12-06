#include "common.h"
struct CD_00286430 {
    virtual ~CD_00286430();
    u32 unk4;
};
struct CSDLIB_RCPtr_CSDLIB_CScene : CD_00286430 {
    ~CSDLIB_RCPtr_CSDLIB_CScene() {}
};
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_002194A0(void* obj, const char* a, const char* b, s32 n);
extern "C" char D_00802B38[];
extern "C" char D_00802B30[];
extern "C" char D_00802B28[];
extern "C" char D_008028A0[];
extern "C" char D_008028B8[];
extern "C" char D_00802878[];
extern "C" char D_008028B0[];
extern "C" char D_00802828[];
extern "C" char D_008028C8[];
extern "C" char D_008028D0[];
extern "C" void* func_0040E580();
extern "C" int func_0040E830(void*);
extern "C" int func_00217530(void*, const char*, const char*);
extern "C" int func_00217440(void*, const char*, const char*);
extern "C" int func_00217A50(void*, const char*);
extern "C" void func_00217920(void*, const char*);
extern "C" void func_002178B0(void*, const char*);
extern "C" void func_004AB300(void*, void*, const char*, int);
extern "C" void func_004ABBC0(void*, int);
struct N { char p0[0x18]; int w18; int w1C; char p20[4]; u8 b24; char p25[7]; N* next; };
struct L { char p0[0x2C]; N* end; };
class S;
typedef void (S::*PM)();
class S {
public:
    char p0[0x228]; char c228[0x34]; int w25C; int w260; int w264; char c268[0x2A0];
    N* first; L* list; char p510[0x38]; int w548; char p54C[0x4C]; PM pm;
};

extern "C" void func_004AB6B0(S* s) {
    if (!func_0040E830(func_0040E580())) {
        if (s->pm) (s->*s->pm)();
        for (N* n = s->first; n != s->list->end; n = n->next) {
            if (n->w1C < 0) {
                if (func_00217530(n, D_00802B38, D_00802B30)) {
                    func_004AB300(s->c268, n, D_00802B28, 1);
                    if (n->w18 == s->w548) func_004ABBC0(s->c268, n->w18);
                    n->b24 = 1;
                }
            }
        }
    }
    void* c = s->c228;
    if (func_00217A50(c, D_008028A0)) {
        if (s->w260 != 0) {
            func_00217920(c, D_008028A0);
            func_002194A0(c, D_008028A0, D_00802878, 1);
        }
    } else if (s->w260 == 0) {
        if (!func_00217440(c, D_008028A0, D_008028B0)) func_002194A0(c, D_008028A0, D_008028B0, 1);
    }
    if (func_00217A50(c, D_008028B8)) {
        if (s->w260 + s->w264 != s->w25C) {
            func_00217920(c, D_008028B8);
            func_002194A0(c, D_008028B8, D_00802878, 1);
        }
    } else if (s->w260 + s->w264 == s->w25C) {
        if (!func_00217440(c, D_008028B8, D_008028B0)) func_002194A0(c, D_008028B8, D_008028B0, 1);
    }
    if (func_00217530(c, D_008028A0, D_00802878)) {
        func_002194A0(c, D_008028A0, D_00802828, 3);
        if (func_00217440(c, D_008028B8, D_00802828)) func_002194A0(c, D_008028B8, D_00802828, 3);
    }
    if (func_00217530(c, D_008028B8, D_00802878)) {
        func_002194A0(c, D_008028B8, D_00802828, 3);
        if (func_00217440(c, D_008028A0, D_00802828)) func_002194A0(c, D_008028A0, D_00802828, 3);
    }
    if (func_00217530(c, D_008028A0, D_008028B0)) func_002178B0(c, D_008028A0);
    if (func_00217530(c, D_008028B8, D_008028B0)) func_002178B0(c, D_008028B8);
    if (func_00217530(c, D_008028A0, D_008028C8)) func_002194A0(c, D_008028A0, D_008028D0, 3);
    if (func_00217530(c, D_008028B8, D_008028C8)) func_002194A0(c, D_008028B8, D_008028D0, 3);
}
