#include "common.h"
struct V { char pad[8]; s32 id; };
struct LNode;
struct LIt { LNode* p; };
struct List { s32 count; LNode* tail; LNode* head; };
struct MNode { MNode* l; MNode* r; s32 u8; s32 key; List val; };
struct MIt { MNode* p; };
struct Pair { s32 id; V* v; };
struct PairRet { s32 a; s32 b; };
struct O { char pad[0x10]; char map10[1]; };
extern s32 D_00870A38;
extern "C" void func_0010A6C0(MIt* out, void* map, s32* key);
extern "C" s32 func_0010BB70(V* v);
extern "C" void func_0010AA10(PairRet* out, O* o, Pair* p);
extern "C" int List_InsertPtr(LIt* out, List* l, LIt* pos, V** v);
extern "C" void func_0010BB80(V* v, O* o, s32 key);
extern "C" int func_00109F00(O* o, s32 key, V* v) {
    MIt r;
    LIt ins;
    LIt e;
    PairRet pret;
    Pair pr;
    func_0010A6C0(&r, o->map10, &key);
    if (v->id == 0) {
        v->id = D_00870A38;
        D_00870A38++;
    }
    V* t = v;
    pr.id = func_0010BB70(t);
    pr.v = t;
    func_0010AA10(&pret, o, &pr);
    List* l = &r.p->val;
    e.p = (LNode*)&l->tail;
    List_InsertPtr(&ins, l, &e, &v);
    func_0010BB80(v, o, r.p->key);
    return 1;
}
