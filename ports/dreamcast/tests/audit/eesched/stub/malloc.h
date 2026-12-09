#pragma once
#include <stdlib.h>
void *memalign(size_t align, size_t n);
struct mallinfo { int uordblks, fordblks; };
struct mallinfo mallinfo(void);
