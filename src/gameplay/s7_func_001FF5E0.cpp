#include "common.h"
struct M { unsigned long w[2]; };
extern "C" M* func_001FF5E0(M* a, const M* b) { for (unsigned i = 0; i < 2; i++) { unsigned long t = b->w[i]; a->w[i] = a->w[i] & t; } return a; }
