#pragma once
struct kthread;
typedef struct kos_mutex { unsigned type; struct kthread *holder; int count; } mutex_t;
int mutex_lock(mutex_t *m);
int mutex_unlock(mutex_t *m);
