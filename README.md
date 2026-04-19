# Custom Memory Allocator for ESP32

A simple, fixed-size block memory allocator implemented for ESP-IDF. This project demonstrates how to manage a pre-allocated heap buffer manually and use FreeRTOS tasks to interact with it.

## Features

- **Fixed-size Block Allocation:** Optimized for performance and fragmentation control.
- **Pre-allocated Heap:** Uses a static array as the heap to avoid system heap calls.
- **Thread-safe ready:** Designed to be easily wrapped in mutexes for multi-threaded environments.
- **Blink Task:** Includes a heartbeat task to verify the MCU is running.

## Project Structure

- `components/memory_allocator/`: The core allocator logic.
  - `include/memory_allocator.h`: Configuration and API definitions.
  - `memory_allcator.c`: Implementation of initialization, allocation, and deallocation.
- `main/main.c`: The main entry point creating two tasks:
  - `allocator_task`: Periodically allocates and frees blocks from the custom heap.
  - `blink_task`: Toggles an LED (GPIO 2) to show device activity.

## Getting Started

1.  **Environment Setup:** Ensure you have the ESP-IDF environment installed and configured.
2.  **Build:**
    ```bash
    idf.py build
    ```
3.  **Flash and Monitor:**
    ```bash
    idf.py -p <PORT> flash monitor
    ```

## Configuration

You can adjust the block size and number of blocks in `components/memory_allocator/include/memory_allocator.h`:

```c
#define BLOCK_SIZE 100
#define NUM_BLOCKS 10
```

## How it Works

The allocator partitions a large static array into smaller blocks. It maintains a "free list" which is a linked list of available blocks.
- **Allocation:** Pops a block from the head of the free list.
- **Deallocation:** Pushes the block back onto the head of the free list.

This approach ensures $O(1)$ complexity for both allocation and deallocation.
