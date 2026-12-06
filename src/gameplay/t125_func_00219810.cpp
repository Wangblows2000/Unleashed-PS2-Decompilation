#include "common.h"
extern "C" char D_007A6350[];
extern "C" u8 D_00851FB0[];
extern "C" u8 D_00851FC0[];
class CO_00286410_00286430 {
public:
    CO_00286410_00286430();
    virtual ~CO_00286410_00286430();
};
extern "C" void CsdmRCPtr_Assign(void* d, const void* s);
class CSDLIB_RCPtr_CSDLIB_CScene : public CO_00286410_00286430 {
public:
    s32 v;
    CSDLIB_RCPtr_CSDLIB_CScene(const CSDLIB_RCPtr_CSDLIB_CScene& o) { CsdmRCPtr_Assign(this, &o); }
    virtual ~CSDLIB_RCPtr_CSDLIB_CScene() {}
};
typedef CSDLIB_RCPtr_CSDLIB_CScene SP;
class UnkVirt_00219810 {
public:
    virtual ~UnkVirt_00219810();
    virtual void v1(void* a);
};
class G { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void* v3(u32 n, const char* s, s32 a); };
extern "C" G* func_0028DEE0();
extern "C" void CSDLIB_CResourceBase_CSDLIB_Scene_Construct(void* p);
extern "C" void func_00219DE0(void* p);
extern "C" void func_00219DD0(void* p);
extern "C" void func_00219DA0(void* p);
extern "C" void CSDLIB_RCPtr_CSDLIB_CNode_Construct2(void* p);
extern "C" void CSDLIB_CSceneMotionRepeat_Construct2(void* p);
extern "C" void func_00219CD0(void* p);
extern "C" void CSDLIB_RCPtr_char_Construct2(void* p);
extern "C" void CsdmScene_ResetState(void* p);
struct Node {
    u8 b[0xF8];
    Node(void* a) {
        CSDLIB_CResourceBase_CSDLIB_Scene_Construct(this);
        func_00219DE0(b + 0x10);
        func_00219DD0(b + 0x20);
        *(void**)b = D_00851FB0;
        *(void**)(b + 0x10) = D_00851FC0;
        func_00219DA0(b + 0x20);
        func_00219DA0(b + 0x30);
        func_00219DA0(b + 0x40);
        func_00219DA0(b + 0x50);
        func_00219DA0(b + 0x60);
        func_00219DA0(b + 0x70);
        CSDLIB_RCPtr_CSDLIB_CNode_Construct2(b + 0xA4);
        CSDLIB_CSceneMotionRepeat_Construct2(b + 0xB4);
        func_00219CD0(b + 0xD4);
        CSDLIB_RCPtr_char_Construct2(b + 0xE8);
        *(s32*)(b + 0xF4) = 0;
        CsdmScene_ResetState(this);
        ((UnkVirt_00219810*)this)->v1(a);
    }
    void* operator new(u32 n) { return func_0028DEE0()->v3(n, D_007A6350, 0x28); }
};
struct Src { void* p0; };
extern "C" SP CsdmProject_GetSceneByKey(void* p, s32 k);
extern "C" s32 func_00286520(SP* t);
extern "C" void* func_002864C0(const SP& t);
extern "C" f32 func_00288040(void* p);
extern "C" SP func_00218A10(Src* s, s32 k);
extern "C" SP func_00284F30(void* p, s32 a, s32 b, f32 f);
extern "C" void CSDLIB_RCPtr_CSDLIB_CScene_Construct2(void* self, SP t);
static inline f32 lookup(Src* s, s32 k) {
    if (s->p0) {
        SP t = CsdmProject_GetSceneByKey(s->p0, k);
        if (func_00286520(&t)) return func_00288040(func_002864C0(t));
    }
    return -1.0f;
}
extern "C" s32 func_00219810(void* self, Src* s, s32 a, s32 k, f32 f) {
    if (f == -1.0f) f = lookup(s, k);
    Node* n = new Node(func_002864C0(func_00218A10(s, k)));
    SP t = func_00284F30(s->p0, a, 0, f);
    ((UnkVirt_00219810*)func_002864C0(t))->v1(n);
    delete (UnkVirt_00219810*)n;
    CSDLIB_RCPtr_CSDLIB_CScene_Construct2(self, t);
    return 0;
}
