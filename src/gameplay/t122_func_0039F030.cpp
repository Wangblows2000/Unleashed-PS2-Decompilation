#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" {
extern void* D_00872F48;
extern char D_007EFEB0[];
extern char D_007EFEC0[];
extern char D_007EFED8[];
extern char D_007EFED0[];
s32 func_001ED7D0(void* a, s32 b, s32 c);
void func_00217920(void* a, void* b);
void func_002178B0(void* a, void* b);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
CVector func_000DB420(void* a, void* b);
}
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Q { char p0[0x878]; void* m878; char p1[0xA60 - 0x87C]; char mA60[4]; };
struct Self { char p0[0x50]; Q* m50; };
struct P { char p0[0x10]; s32 m10; char p1[0xC]; char m20[4]; };
inline void H(Self* self, P* q, char* s) {
    if (q->m10 == 0 || q->m10 == 3) {
        func_00217920(self->m50->m878, s);
        CSDLIB_RCPtr_CSDLIB_CScene a(self->m50->m878, s, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (q->m10 == 2) {
        CSDLIB_RCPtr_CSDLIB_CScene b(self->m50->m878, s, D_007EFED0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    } else if (q->m10 == 4) {
        func_002178B0(self->m50->m878, s);
    } else if (q->m10 == 5) {
        func_00217920(self->m50->m878, s);
    } else {
        func_000DB420(self->m50->mA60, q->m20);
    }
}
extern "C" s32 func_0039F030(Self* self, P* q) {
    if (!func_001ED7D0(D_00872F48, 0, 0)) H(self, q, D_007EFEB0);
    else H(self, q, D_007EFEC0);
    return 1;
}
