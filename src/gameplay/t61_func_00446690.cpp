#include "common.h"
class UnkVirt_00446690 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(void* a); };
extern "C" void* D_00872F48;
extern "C" f32 func_00447330(void* s);
extern "C" s32 func_004473B0(void* s);
extern "C" UnkVirt_00446690* func_001ED790(void* a, s32 b, s32 c);
extern "C" void func_00446720(void* s);
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class Message_MsgGetPosition : public CMessage { public: void* p; Message_MsgGetPosition(void* q) : p(q) {} virtual ~Message_MsgGetPosition() {} };
struct S { char pad[0x70]; f32 f70; char pad74[8]; s32 v7C; char pad80[0x10]; char o90[4]; };
extern "C" void func_00446690(S* s) {
    s->f70 = func_00447330(s);
    s->v7C = func_004473B0(s);
    UnkVirt_00446690* p = func_001ED790(D_00872F48, 0, 0);
    if (p) {
        Message_MsgGetPosition l(s->o90);
        p->v63(&l);
    }
    func_00446720(s);
}
