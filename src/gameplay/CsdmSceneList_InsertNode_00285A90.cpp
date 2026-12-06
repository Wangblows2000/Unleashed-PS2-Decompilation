#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void CsdmRCPtr_Assign(void* d, const void* s);
struct Bs { Bs() { CSDLIB_RCPtrAbs_Construct(this); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(const CSDLIB_RCPtr_CSDLIB_CScene& o) { CsdmRCPtr_Assign(this, &o); } virtual void v0(); char pad[0x4]; };
typedef CSDLIB_RCPtr_CSDLIB_CScene V;
struct Node { Node* prev; Node* next; V val; };
struct It { Node* p; };
struct List { s32 count; };
struct FileLike { char pad[0xC]; void* fC; };
extern FileLike* D_0077F760[];
extern char D_007CB680[];
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
inline void* operator new(unsigned int, void* p) { return p; }
struct Holder {
    void* a; Node* n; s32 pad8;
    Holder(void* a_, Node* n_) : a(a_), n(n_) {}
    ~Holder() { if (n) func_000D6BF0(n); }
    Node* release() { Node* r = n; n = 0; return r; }
};
static inline Node* link(Node* p, Node* n) { p->prev->next = n; n->prev = p->prev; p->prev = n; n->next = p; return n; }
extern "C" int CsdmSceneList_InsertNode(It* out, List* l, It* pos, const V* v) {
    void* a = (char*)l + 4;
    Node* n = (Node*)func_000D6BD0(0x10);
    if (!n) {
        func_0067D008(D_0077F760[0]->fC, D_007CB680);
        func_0067B560();
    }
    Holder h(a, n);
    new (&n->val) V(*v);
    Node* nn = link(pos->p, h.release());
    l->count++;
    out->p = nn;
    return 0;
}
/* CsdmSceneList_InsertNode was func_00285A90 (address 0x00285A90); evidence: analysis/naming/names.csv */
