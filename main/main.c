#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

#define TAG "MEM_TEST"

void app_main(void) {
  ESP_LOGI(TAG, "Starting memory test...");

  // 1. Check total heap
  uint32_t total_heap = heap_caps_get_total_size(MALLOC_CAP_8BIT);
  ESP_LOGI(TAG, "Total heap: %u bytes", total_heap);

  // 2. Allocate a large chunk
  size_t alloc_size = 100 * 1024; // 100KB
  void *ptr = heap_caps_malloc(alloc_size, MALLOC_CAP_8BIT);

  if (ptr) {
    ESP_LOGI(TAG, "Successfully allocated %u bytes at %p", alloc_size, ptr);

    // 3. Write to it to ensure it's real memory
    uint8_t *byte_ptr = (uint8_t *)ptr;
    for (size_t i = 0; i < 1024; i++) {
      byte_ptr[i] = (uint8_t)(i % 256);
    }
    ESP_LOGI(TAG, "Wrote to memory.");

    // 4. Free it
    heap_caps_free(ptr);
    ESP_LOGI(TAG, "Freed memory.");
  } else {
    ESP_LOGE(TAG, "Failed to allocate %u bytes!", alloc_size);
  }

  // 5. Try to allocate something else
  void *ptr2 = heap_caps_malloc(50 * 1024, MALLOC_CAP_8BIT);
  if (ptr2) {
    ESP_LOGI(TAG, "Successfully allocated 50KB after previous test.");
    heap_caps_free(ptr2);
  } else {
    ESP_LOGE(TAG, "Failed to allocate 50KB after previous test.");
  }

  ESP_LOGI(TAG, "Memory test finished.");
}