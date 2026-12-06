#include "common.h"
struct Node { Node* prev; Node* next; f32 t; s32 v; };
struct It { Node* p; It() {} It(Node* n) : p(n) {} };
struct LB2;
extern "C" It func_0010C780(LB2* l, const It& first, const It& last);
struct LB2 {
    s32 count; Node* tail; Node* head;
    It begin() { It i; i.p = head; return i; }
    It end() { It i; i.p = (Node*)&tail; return i; }
    It erase(It f, It l) { return func_0010C780(this, f, l); }
    ~LB2() { func_0010C780(this, It(head), It((Node*)&tail)); }
};
struct LB1 : LB2 { ~LB1() {} };
struct List : LB1 { ~List() {} };
struct TB2;
extern "C" void func_0010AF30(TB2* t, void* root);
struct TB2 {
    s32 unk0; void* root; s32 unk8;
    ~TB2() { if (root) func_0010AF30(this, root); }
};
struct Tree : TB2 { ~Tree() {} };
extern "C" void func_000D6BF0(void* p);
struct CMessageActor;
extern "C" void func_00109FD0(void* m, CMessageActor* o);
class CMessageActor {
public:
    char pad[0xC];
    void* fC;
    Tree m10;
    List m1C;
    virtual ~CMessageActor();
    virtual void v1();
    virtual void v2(s32 v);
    virtual void v3();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CMessageActor::~CMessageActor() {
    if (fC) func_00109FD0(fC, this);
    v3();
}
