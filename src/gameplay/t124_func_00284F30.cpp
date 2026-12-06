#include "common.h"
struct H { void* vt; void* p; };
struct Z { u8 c; };
class Alloc { public: virtual void v0(); virtual void v1(); virtual void v2();
    virtual char* v3(int, const char*, int); };
class Src { public: virtual void* v0(); };
struct Obj { char pad[0x38]; s32 f38; };
extern "C" {
extern u8 D_00850370[];
extern u8 D_00850390[];
extern u8 D_00851FB0[];
extern u8 D_00851FC0[];
extern const char D_007CB570[];
s32 func_00681AF0(const char*);
char* func_0028DEF0(int, const char*, int);
void func_006819D8(char*, const char*);
void CSDLIB_RCPtrAbs_Construct(void*);
void func_002865A0(void*, void*);
void func_00286560(void*, void*);
void func_002863D0(void*, s8);
void func_002863E0(void*, s8);
void CSDLIB_RCPtrAbs_Construct2(void*, int);
void CsdmRCPtr_Assign(void*, void*);
char* func_002864C0(void*);
Alloc* func_0028DEE0();
void CSDLIB_CResourceBase_CSDLIB_Scene_Construct(void*);
void func_00219DE0(void*);
void func_00219DD0(void*);
void func_00219DA0(void*);
void CSDLIB_RCPtr_CSDLIB_CNode_Construct2(void*);
void CSDLIB_CSceneMotionRepeat_Construct2(void*);
void func_00219CD0(void*);
void CSDLIB_RCPtr_char_Construct2(void*);
void CsdmScene_ResetState(void*);
void CsdmScene_InitWithFontList(void*, Obj*, void*, s32, f32);
void func_00284830(Obj*, void*);
}
static inline void ctora(H* h, void* p, Z z) {
    CSDLIB_RCPtrAbs_Construct(h);
    h->vt = D_00850370;
    func_002865A0(h, p);
    if (h->p) func_002863D0(h->p, (s8)z.c);
}
static inline void resetb(H* h, Z z) {
    char* p = func_0028DEE0()->v3(0xF8, D_007CB570, 0x4C0);
    if (p) {
        CSDLIB_CResourceBase_CSDLIB_Scene_Construct(p);
        func_00219DE0(p + 0x10);
        func_00219DD0(p + 0x20);
        *(void**)p = D_00851FB0;
        *(void**)(p + 0x10) = D_00851FC0;
        func_00219DA0(p + 0x20);
        func_00219DA0(p + 0x30);
        func_00219DA0(p + 0x40);
        func_00219DA0(p + 0x50);
        func_00219DA0(p + 0x60);
        func_00219DA0(p + 0x70);
        CSDLIB_RCPtr_CSDLIB_CNode_Construct2(p + 0xA4);
        CSDLIB_CSceneMotionRepeat_Construct2(p + 0xB4);
        func_00219CD0(p + 0xD4);
        CSDLIB_RCPtr_char_Construct2(p + 0xE8);
        *(s32*)(p + 0xF4) = 0;
        CsdmScene_ResetState(p);
    }
    func_002865A0(h, p);
    if (h->p) func_002863E0(h->p, (s8)z.c);
}
extern "C" s32 func_00284F30(H* out, Obj* o, const char* str, Src* src, f32 f) {
    H a;
    H b;
    char* buf = func_0028DEF0(func_00681AF0(str) + 1, D_007CB570, 0x4B5);
    func_006819D8(buf, str);
    ctora(&a, buf, Z());
    CSDLIB_RCPtrAbs_Construct(&b);
    b.vt = D_00850390;
    func_00286560(&b, 0);
    if (src) {
        func_00286560(&b, src->v0());
    } else {
        resetb(&b, Z());
    }
    CsdmRCPtr_Assign(func_002864C0(&b) + 0xE8, &a);
    char* pa = func_002864C0(&a);
    CsdmScene_InitWithFontList(func_002864C0(&b), o, pa, o->f38, f);
    func_00284830(o, &b);
    CSDLIB_RCPtrAbs_Construct(out);
    out->vt = D_00850390;
    CsdmRCPtr_Assign(out, &b);
    b.vt = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    a.vt = D_00850370;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    return 0;
}
