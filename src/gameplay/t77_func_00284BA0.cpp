#include "common.h"
struct V;
struct Pair { f32 key; char second[4]; };
struct Node { char pad[0xC]; Pair val; };
struct It { Node* n; };
struct Pr { It first; It second; Pr(const It& a, const It& b) : first(a), second(b) {} };
struct M { char pad[0x20]; char map[4]; };
extern "C" f32 func_00288040(void*);
extern "C" It func_00285A50(void*, f32*);
extern "C" It func_00285A10(void*, f32*);
extern "C" void* func_002864C0(void*);
extern "C" void func_000FEA60(It*);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" void func_00286560(void*, s32);
struct CC_CSDLIB_RCPtrAbs { CC_CSDLIB_RCPtrAbs(); };
class CSDLIB_RCPtr_CSDLIB_CScene : public CC_CSDLIB_RCPtrAbs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* v) { CsdmRCPtr_Assign(this, v); }
    CSDLIB_RCPtr_CSDLIB_CScene(s32 z) { func_00286560(this, z); }
    virtual void v0();
    char pad[4];
};
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_00284BA0(M* m, void* p) {
    f32 key = func_00288040(p);
    Pr r(func_00285A10(m->map, &key), func_00285A50(m->map, &key));
    for (; r.first.n != r.second.n; func_000FEA60(&r.first)) {
        if (func_002864C0(r.first.n->val.second) == p) {
            Pair* pr = &r.first.n->val;
            return CSDLIB_RCPtr_CSDLIB_CScene(pr->second);
        }
    }
    return CSDLIB_RCPtr_CSDLIB_CScene(0);
}
