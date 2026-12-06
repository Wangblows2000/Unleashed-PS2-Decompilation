#include "common.h"
extern "C" void func_00217920(void* w, const char* s);
extern "C" void func_00217990(void* w, const char* a, const char* b);
extern "C" void func_002178B0(void* w, const char* s);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_0045A0B0(void* self, f32 v);
extern "C" void func_0045A140(void* self, f32 v);
extern "C" void func_0045AFE0(void* self);
extern "C" char D_007FBBC0[];
extern "C" char D_007FBBE0[];
extern "C" char D_007FBBF8[];
extern "C" char D_007FBC08[];
extern "C" char D_007FBC18[];
extern "C" char D_007FBC28[];
extern "C" char D_007FBC38[];
extern "C" char D_007FBC40[];
extern "C" char D_007FBC48[];
extern "C" char D_007FBC50[];
extern "C" char D_007FBC60[];
extern "C" char D_007FBC70[];
extern "C" char D_007FBC78[];
extern "C" char D_007FBC88[];
extern "C" char D_007FBC98[];
extern "C" char D_007FBCA0[];
extern "C" char D_007FBCB0[];
extern "C" char D_007FBCC0[];
extern "C" char D_007FBCC8[];
extern "C" u8 D_00872230;

struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {}
    virtual void v0();
    char pad[0x4];
};
struct W457D10 { char pad[0xF0]; void* w; };
struct S457D10 { char pad0[8]; f32 a; char pad1[0x38 - 0xC]; f32 b; char pad2[0x108 - 0x3C]; W457D10* g; };

extern "C" void func_00457D10(S457D10* self) {
    func_00217920(self->g->w, D_007FBBC0);
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBBC0, D_007FBBE0); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    func_00217920(self->g->w, D_007FBBF8);
    func_00217920(self->g->w, D_007FBC08);
    func_00217920(self->g->w, D_007FBC18);
    func_00217990(self->g->w, D_007FBBF8, D_007FBC28);
    func_00217920(self->g->w, D_007FBC38);
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBC38, D_007FBC40); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    func_00217920(self->g->w, D_007FBC48);
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBC48, D_007FBBE0); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    func_00217920(self->g->w, D_007FBC50);
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBC50, D_007FBBE0); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    char buf[0x28];
    u32 i;
    for (i = 0; i < 3; i++) {
        func_00681230(buf, D_007FBC60, i + 1);
        func_00217920(self->g->w, buf);
        CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, buf, D_007FBBE0);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
    for (; i < 10; i++) {
        func_00681230(buf, D_007FBC60, i + 1);
        func_00217920(self->g->w, buf);
        CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, buf, D_007FBC70);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
    for (i = 0; i < 4; i++) {
        func_00681230(buf, D_007FBC78, i + 1);
        { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, buf, D_007FBC70); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
        func_002178B0(self->g->w, buf);
    }
    func_00217920(self->g->w, D_007FBC88);
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBC88, D_007FBC98); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBCA0, D_007FBC98); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBCB0, D_007FBC98); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene o(self->g->w, D_007FBCC0, D_007FBC98); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    func_002178B0(self->g->w, D_007FBC48);
    func_002178B0(self->g->w, D_007FBC50);
    if (D_00872230) {
        func_00217920(self->g->w, D_007FBCC8);
    }
    func_0045A0B0(self, self->a);
    func_0045A140(self, self->b);
    func_0045AFE0(self);
}
