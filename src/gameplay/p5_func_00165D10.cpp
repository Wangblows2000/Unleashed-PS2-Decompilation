#include "common.h"
struct H_00165D10 {
    void* nx;
    void* pv;
};
struct CD_000FA510 {
    u32 n;
    H_00165D10 h;
    ~CD_000FA510();
};
struct L_00165D10 : CD_000FA510 {
    L_00165D10() { n = 0; H_00165D10* p = &h; p->pv = p; p->nx = p; }
    ~L_00165D10() {}
};

struct CD_000F54B0 {
    u32 w[3];
    ~CD_000F54B0();
};
extern "C" void func_00165E10(CD_000F54B0* self, const L_00165D10* src);
struct P_00165D10 {
    u32 key;
    CD_000F54B0 second;
    P_00165D10(const u32& k, const L_00165D10& v) : key(k) { func_00165E10(&second, &v); }
};
struct N_00165D10 {
    N_00165D10* left;
    N_00165D10* right;
    u32 pc;
    P_00165D10 value;
};
struct T_00165D10 {
    u32 size;
    N_00165D10* root;
};
extern "C" N_00165D10* func_001667B0(T_00165D10* t, N_00165D10* parent, bool comp, bool leftmost, const P_00165D10& v);
extern "C" P_00165D10* func_00165D10(T_00165D10* t, const u32& k) {
    N_00165D10* y = 0;
    N_00165D10* parent = (N_00165D10*)&t->root;
    N_00165D10* x = t->root;
    bool left = true;
    bool leftmost = true;
    while (x) {
        parent = x;
        if (k < x->value.key) {
            left = true;
            x = x->left;
        } else {
            y = x;
            left = false;
            x = x->right;
            leftmost = false;
        }
    }
    if (y == 0 || y->value.key < k)
        return &func_001667B0(t, parent, left, leftmost, P_00165D10(k, L_00165D10()))->value;
    return &y->value;
}
