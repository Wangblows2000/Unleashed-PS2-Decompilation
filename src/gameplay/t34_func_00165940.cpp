#include "common.h"
struct N { N* next; N* prev; };
extern "C" void func_00165940(N* a, N* b, N* c) { a->next->prev = b; b->next = a->next; a->next = c; c->prev = a; }
