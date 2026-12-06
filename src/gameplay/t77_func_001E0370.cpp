#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
extern "C" CVector func_000DB420(CVector*, const CVector&);
struct Y { s32 a; s32 b; u8 c; };
struct R { s32 key; char pad[0xC]; CVector vec; Y y; char tail[0x10]; };
struct Node { char pad[0x20]; R val; };
struct It { Node* p; };
extern "C" It func_001E9950(void*, void*);
static inline bool get(char* self, R& r) {
    if (*(s32*)(self + 0xEC0)) {
        R* s = &func_001E9950(self + 0xF80, self + 0xEC4).p->val;
        r.key = s->key;
        func_000DB420(&r.vec, s->vec);
        r.y = s->y;
        return true;
    }
    return false;
}
extern "C" s32 func_001E0370(char* self, CVector* out) {
    R r;
    if (get(self, r) && r.y.c) {
        func_000DB420(out, r.vec);
        return 1;
    }
    return 0;
}
