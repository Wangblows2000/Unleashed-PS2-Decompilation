#include "common.h"
class CO_00286410_00286430 { public: CO_00286410_00286430(); ~CO_00286410_00286430(); };
extern "C" void func_002865A0(void* p, s32 v);
class CSDLIB_RCPtr_CSDLIB_CScene : public CO_00286410_00286430 { public: CSDLIB_RCPtr_CSDLIB_CScene() { func_002865A0(this, 0); } CSDLIB_RCPtr_CSDLIB_CScene(const CSDLIB_RCPtr_CSDLIB_CScene&); virtual ~CSDLIB_RCPtr_CSDLIB_CScene() {} s32 a; };
class CSDLIB_RCPtr_CSDLIB_CNode : public CO_00286410_00286430 { public: CSDLIB_RCPtr_CSDLIB_CNode() { func_002865A0(this, 0); } CSDLIB_RCPtr_CSDLIB_CNode(const CSDLIB_RCPtr_CSDLIB_CNode&); virtual ~CSDLIB_RCPtr_CSDLIB_CNode() {} s32 a; };
extern "C" {
CSDLIB_RCPtr_CSDLIB_CScene CsdmProject_GetSceneByKey(void* o, void* a);
CSDLIB_RCPtr_CSDLIB_CNode func_00287870(void* v, void* b);
void CsdmRCPtr_Assign(void* d, const void* s);
s32 func_00286520(void* p);
void* func_002864C0(void* p);
void HeapStack_Push(s32 n);
void HeapStack_Pop();
void func_00282910(void* v, void* c);
}
extern "C" void func_00218D20(void** self, void* a, void* b, void* c) {
    CSDLIB_RCPtr_CSDLIB_CScene p1;
    CSDLIB_RCPtr_CSDLIB_CNode p2;
    if (*self == 0) return;
    {
        CSDLIB_RCPtr_CSDLIB_CScene t = CsdmProject_GetSceneByKey(*self, a);
        CsdmRCPtr_Assign(&p1, &t);
    }
    if (!func_00286520(&p1)) return;
    {
        CSDLIB_RCPtr_CSDLIB_CNode t = func_00287870(func_002864C0(&p1), b);
        CsdmRCPtr_Assign(&p2, &t);
    }
    if (!func_00286520(&p2)) return;
    HeapStack_Push(4);
    func_00282910(func_002864C0(&p2), c);
    HeapStack_Pop();
}
