#include "memory_allocator.h"
#include <stddef.h>

/**
 * @brief Initializes the custom memory allocator.
 *
 * This function sets up the free list by partitioning the pre-allocated heap
 * into blocks of fixed size and linking them together.
 *
 * @param alloc Pointer to the allocator structure.
 */
void allocator_init(allocator_t *alloc) {
  if (alloc == NULL)
    return;

  alloc->free_list = (block_t *)alloc->heap;

  for (uint32_t i = 0; i < NUM_BLOCKS - 1; i++) {
    block_t *current = (block_t *)(alloc->heap + i * BLOCK_SIZE);
    current->next = (block_t *)(alloc->heap + (i + 1) * BLOCK_SIZE);
  }

  block_t *last = (block_t *)(alloc->heap + (NUM_BLOCKS - 1) * BLOCK_SIZE);
  last->next = NULL;
}

/**
 * @brief Allocates a block from the custom heap.
 *
 * @param alloc Pointer to the allocator structure.
 * @return void* Pointer to the allocated block, or NULL if no blocks are
 * available.
 */
void *allocator_alloc(allocator_t *alloc) {
  if (alloc == NULL || alloc->free_list == NULL) {
    return NULL;
  }

  block_t *block = alloc->free_list;
  alloc->free_list = block->next;

  return (void *)block;
}

/**
 * @brief Frees an allocated block and returns it to the free list.
 *
 * @param alloc Pointer to the allocator structure.
 * @param ptr Pointer to the block to be freed.
 */
void allocator_free(allocator_t *alloc, void *ptr) {
  if (alloc == NULL || ptr == NULL) {
    return;
  }

  block_t *block = (block_t *)ptr;

  block->next = alloc->free_list;
  alloc->free_list = block;
}
