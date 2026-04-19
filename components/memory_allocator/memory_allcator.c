#include "memory_allocator.h"
#include <cstddef>

void allocator_init(allocator_t *alloc) {
  alloc->free_list = (block_t *)alloc->heap;
  for (uint32_t i = 0; i < NUM_BLOCKS - 1; i++) {
    block_t *current = (block_t *)(alloc->heap + i * BLOCK_SIZE);
    current->next = (block_t *)(alloc->heap + (i + 1) * BLOCK_SIZE);
  }
  ((block_t *)(alloc->heap + (NUM_BLOCKS - 1) * BLOCK_SIZE))->next = NULL;
}

void *allocator_alloc(allocator_t *alloc) {
  if (alloc->free_list == NULL) {
    return NULL;
  }
  block_t *block = alloc->free_list;
  alloc->free_list = block->next;
  return block;
}
