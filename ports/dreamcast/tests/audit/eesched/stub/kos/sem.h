#pragma once
typedef struct { int count, initialized; } semaphore_t;
int sem_init(semaphore_t *s, int n);
int sem_destroy(semaphore_t *s);
int sem_wait(semaphore_t *s);
int sem_signal(semaphore_t *s);
