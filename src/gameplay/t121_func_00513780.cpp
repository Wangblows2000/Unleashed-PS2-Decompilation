#include "common.h"
struct S { char p0[0x9E]; s8 x9E; char p9F[0xD8 - 0x9F]; s8 xD8[4]; char pDC[0x103 - 0xDC]; u8 b103;
    char p104[0x157 - 0x104]; s8 x157; char p158[0x184 - 0x158]; void* x184; char p188[0x6B0 - 0x188]; char o6B0[4]; };
extern "C" {
extern s32 D_00816550[];
extern s32 D_008160E0[];
extern s32 D_008160F8[];
extern s32 D_00816158[];
extern char D_008166D8[];
int func_00514510(char*, s32);
int func_00514570(char*, s32);
void func_00514430(char*, s32);
void FileSelect_UpdateItemSelectMotions(S*, u8);
int func_00513B90(S*, s8*, int, int, int, int, int);
void func_00445C80(S*);
void func_004FBDC0(void*, int);
void func_002194A0(void* d, void* s, s32 a, const char* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
struct Bs { Bs(void* s, s32 a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, s32 a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00513780(S* s) {
    s8 idx = s->x9E;
    if (s->xD8[idx] == -1) goto tail;
    if (!s->b103) return;
    if (s->x157 != 2) goto tail;
    if (idx >= 0) {
        s32 id = D_00816550[s->xD8[idx]];
        if (func_00514510(s->o6B0, id)) return;
        if (func_00514570(s->o6B0, id)) {
            func_00514430(s->o6B0, D_008160E0[0]);
            func_00514430(s->o6B0, D_008160F8[0]);
            func_00514430(s->o6B0, D_00816158[0]);
            if (s->xD8[0] != -1) func_00514430(s->o6B0, D_00816550[s->xD8[0]]);
            if (s->xD8[1] != -1) func_00514430(s->o6B0, D_00816550[s->xD8[1]]);
            if (s->xD8[2] != -1) func_00514430(s->o6B0, D_00816550[s->xD8[2]]);
            s->x157 = 3;
            FileSelect_UpdateItemSelectMotions(s, s->x9E);
            return;
        }
    }
    {
        int last = 0;
        for (int i = 0; i < 4; i++) {
            if (s->xD8[i] == -1) {
                if (i != 0) last = i - 1;
                break;
            }
        }
        if (func_00513B90(s, &s->x9E, 0x40, 0x80, 0, last, 0) == 1) {
            int kk = s->xD8[s->x9E];
            func_00445C80(s);
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->o6B0, D_00816550[kk], D_008166D8);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            void* o = s->x184;
            if (o) {
                int m;
                switch (s->x9E) {
                case 0: m = 1; break;
                case 1: m = 2; break;
                case 2: m = 3; break;
                }
                func_004FBDC0(o, m);
            }
        }
    }
tail:
    FileSelect_UpdateItemSelectMotions(s, s->x9E);
}
