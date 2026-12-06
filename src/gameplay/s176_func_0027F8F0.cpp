#include "common.h"
extern "C" u8 D_0084A120[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_00286560(void*, int);
struct R {
    char b[0x10];
    R() { CSDLIB_RCPtrAbs_Construct(this); *(void**)this = D_0084A120; func_00286560(this, 0); }
    R(const R&);
};
class UnkVirt_0027F8F0 { public: virtual void v0(); virtual void v1(); virtual R v2(); };
struct Node { char pad[0x10]; UnkVirt_0027F8F0* obj; };
struct It { Node* n; };
extern char* D_00873148;
extern "C" void func_0027F970(It*, char*, int*);
extern "C" R func_0027F8F0(int key) {
    It it;
    func_0027F970(&it, D_00873148, &key);
    if (it.n == (Node*)(D_00873148 + 4)) return R();
    return it.n->obj->v2();
}
