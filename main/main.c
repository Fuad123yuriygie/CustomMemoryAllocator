#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "memory_allocator.h"
#include <stdio.h>

static const char *TAG = "ALLOC_APP";

#define BLINK_GPIO 2

allocator_t my_allocator;

/**
 * @brief Task to demonstrate and test the custom memory allocator.
 */
void allocator_task(void *pvParameters) {
  ESP_LOGI(TAG, "Allocator task started.");

  while (1) {
    ESP_LOGI(TAG, "Attempting to allocate a block...");
    void *ptr = allocator_alloc(&my_allocator);

    if (ptr) {
      ESP_LOGI(TAG, "Successfully allocated block at %p", ptr);

      uint8_t *data = (uint8_t *)ptr;
      for (int i = 0; i < 10; i++) {
        data[i] = i;
      }
      ESP_LOGI(TAG, "Wrote test data to block.");

      vTaskDelay(pdMS_TO_TICKS(1000));

      ESP_LOGI(TAG, "Freeing block at %p", ptr);
      allocator_free(&my_allocator, ptr);
    } else {
      ESP_LOGW(TAG, "Failed to allocate block! (Heap might be full)");
    }

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

/**
 * @brief Heartbeat blink task
 * Provides visual feedback that the ESP32 is running.
 */
static void blink_task(void *params) {
  gpio_reset_pin(BLINK_GPIO);
  gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

  while (1) {
    gpio_set_level(BLINK_GPIO, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(BLINK_GPIO, 0);
    vTaskDelay(pdMS_TO_TICKS(rand() % 5000));
  }
}

void app_main(void) {
  ESP_LOGI(TAG, "Initializing system...");

  // 1. Initialize our custom allocator
  allocator_init(&my_allocator);
  ESP_LOGI(TAG, "Custom allocator initialized.");

  // 2. Create the allocator demo task
  xTaskCreate(allocator_task, "alloc_task", 4096, NULL, 5, NULL);

  // Heartbeat LED
  xTaskCreate(blink_task, "blink_task", 2048, NULL, 5, NULL);

  ESP_LOGI(TAG, "Tasks created. Scheduler running.");
}