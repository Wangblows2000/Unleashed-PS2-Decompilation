#include "common.h"
struct Node { char pad[0x10]; s32 val; };
struct It { Node* p; };
struct Tree { s32 unk0; char header[0xC]; s32 size; };
extern "C" It func_002D6460(Tree* t, const s32& key);
extern "C" s32 func_002D6400(Tree* t, s32 key) {
    if (t->size != 0) {
        Node* p = func_002D6460(t, key).p;
        if (p != (Node*)t->header) return p->val;
    }
    return 0;
}
