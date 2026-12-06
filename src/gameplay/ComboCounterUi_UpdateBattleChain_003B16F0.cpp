#include "common.h"
class CMessage { public: int a; char pad[8]; CMessage() { a = 0; } virtual ~CMessage() {} };
class Message_MsgGetBattleChain : public CMessage { public: int v; virtual ~Message_MsgGetBattleChain() {} };
class Big { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(Message_MsgGetBattleChain* l); };
struct Q { char pad[0x86C]; void* p86C; char pad870[0xB84 - 0x870]; int iB84; };
struct S { char pad[0x50]; Q* p50; };
extern "C" void* D_00872F48;
extern "C" char D_007F07B8[], D_007F0518[], D_007F0FA0[], D_007F0FB0[], D_007EFED0[], D_007EFED8[], D_007F0D30[];
extern "C" Big* func_001ED790(void* o, int a, int b);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_00217920(void* p, char* a);
extern "C" void func_00218D20(void* p, char* a, char* b, char* c);
extern "C" int func_00217440(void* p, char* a, char* b);
extern "C" int func_002173B0(void* p, char* a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[4]; };
extern "C" void ComboCounterUi_UpdateBattleChain(S* self) {
    Big* o = func_001ED790(D_00872F48, 0, 0);
    if (!o) return;
    Message_MsgGetBattleChain l;
    o->v78(&l);
    if (l.v >= 2) {
        if (self->p50->iB84 != l.v) {
            self->p50->iB84 = l.v;
            func_00217920(self->p50->p86C, D_007F07B8);
            if (self->p50->iB84 == 2) {
                char b1[0x20];
                func_00681230(b1, D_007F0518, self->p50->iB84);
                func_00218D20(self->p50->p86C, D_007F07B8, D_007F0FA0, b1);
                CSDLIB_RCPtr_CSDLIB_CScene x(self->p50->p86C, D_007F07B8, D_007EFED8);
                CSDLIB_RCPtrAbs_Construct2(&x, 0);
            } else {
                char b2[0x20];
                func_00681230(b2, D_007F0518, self->p50->iB84 - 1);
                func_00218D20(self->p50->p86C, D_007F07B8, D_007F0FA0, b2);
                func_00681230(b2, D_007F0518, self->p50->iB84);
                func_00218D20(self->p50->p86C, D_007F07B8, D_007F0FB0, b2);
                CSDLIB_RCPtr_CSDLIB_CScene x(self->p50->p86C, D_007F07B8, D_007F0D30);
                CSDLIB_RCPtrAbs_Construct2(&x, 0);
            }
        }
    } else {
        if (func_00217440(self->p50->p86C, D_007F07B8, D_007EFED0)) {
            if (func_002173B0(self->p50->p86C, D_007F07B8)) self->p50->iB84 = l.v;
        } else {
            char b3[0x20];
            func_00681230(b3, D_007F0518, self->p50->iB84);
            func_00218D20(self->p50->p86C, D_007F07B8, D_007F0FA0, b3);
            CSDLIB_RCPtr_CSDLIB_CScene x(self->p50->p86C, D_007F07B8, D_007EFED0);
            CSDLIB_RCPtrAbs_Construct2(&x, 0);
        }
    }
}
/* ComboCounterUi_UpdateBattleChain was func_003B16F0 (address 0x003B16F0); evidence: analysis/naming/names.csv */
