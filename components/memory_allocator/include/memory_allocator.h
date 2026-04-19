#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

#include <stddef.h>
#include <stdint.h>


#define BLOCK_SIZE 100
#define NUM_BLOCKS 10

#define HEAP_SIZE (BLOCK_SIZE * NUM_BLOCKS)

typedef struct block {
  struct block *next;
} block_t;

typedef struct {
  uint8_t heap[HEAP_SIZE];
  block_t *free_list;
} allocator_t;

void allocator_init(allocator_t *alloc);
void *allocator_alloc(allocator_t *alloc);
void allocator_free(allocator_t *alloc, void *ptr);

#endif // MEMORY_ALLOCATOR_H