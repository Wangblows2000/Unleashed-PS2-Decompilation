#include "common.h"
class UnkVirt_002D6320 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); };
struct Node { char pad[0x10]; UnkVirt_002D6320* obj; };
struct It { Node* n; };
struct Map { char pad[4]; char hdr[0xC]; void* x10; };
extern "C" It func_002D6460(Map*, const int&);
extern "C" void func_002D6320(Map* m, int key) {
    if (m->x10) {
        Node* n = func_002D6460(m, key).n;
        if (n != (Node*)m->hdr) n->obj->v12();
    }
}
