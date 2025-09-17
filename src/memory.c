#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static MemoryStats global_memory_stats = {0, 0, 0, 0, 0};

void* safe_malloc(size_t size) {
    if (size == 0) {
        printf("Warning: Attempting to allocate 0 bytes\n");
        return NULL;
    }

    void* ptr = malloc(size);
    if (!ptr) {
        printf("Error: Memory allocation failed for %zu bytes\n", size);
        return NULL;
    }

    global_memory_stats.total_allocated += size;
    global_memory_stats.current_used += size;
    global_memory_stats.allocation_count++;

    if (global_memory_stats.current_used > global_memory_stats.peak_usage) {
        global_memory_stats.peak_usage = global_memory_stats.current_used;
    }

    return ptr;
}

void* safe_calloc(size_t num, size_t size) {
    if (num == 0 || size == 0) {
        printf("Warning: Attempting to allocate 0 bytes\n");
        return NULL;
    }

    void* ptr = calloc(num, size);
    if (!ptr) {
        printf("Error: Memory allocation failed for %zu elements of %zu bytes\n", num, size);
        return NULL;
    }

    size_t total_size = num * size;
    global_memory_stats.total_allocated += total_size;
    global_memory_stats.current_used += total_size;
    global_memory_stats.allocation_count++;

    if (global_memory_stats.current_used > global_memory_stats.peak_usage) {
        global_memory_stats.peak_usage = global_memory_stats.current_used;
    }

    return ptr;
}

void* safe_realloc(void* ptr, size_t new_size) {
    if (new_size == 0) {
        if (ptr) {
            safe_free(&ptr);
        }
        return NULL;
    }

    void* new_ptr = realloc(ptr, new_size);
    if (!new_ptr) {
        printf("Error: Memory reallocation failed for %zu bytes\n", new_size);
        return NULL;
    }

    if (ptr == NULL) {
        global_memory_stats.allocation_count++;
    }

    global_memory_stats.total_allocated += new_size;
    global_memory_stats.current_used += new_size;

    if (global_memory_stats.current_used > global_memory_stats.peak_usage) {
        global_memory_stats.peak_usage = global_memory_stats.current_used;
    }

    return new_ptr;
}

void safe_free(void** ptr) {
    if (ptr && *ptr) {
        free(*ptr);
        *ptr = NULL;
        global_memory_stats.deallocation_count++;
    }
}

MemoryPool* memory_pool_create(size_t size) {
    if (size == 0) {
        printf("Error: Cannot create memory pool with size 0\n");
        return NULL;
    }

    MemoryPool* pool = (MemoryPool*)safe_malloc(sizeof(MemoryPool));
    if (!pool) {
        return NULL;
    }

    pool->memory = safe_malloc(size);
    if (!pool->memory) {
        safe_free((void**)&pool);
        return NULL;
    }

    pool->size = size;
    pool->used = 0;
    pool->alignment = sizeof(void*);

    return pool;
}

void* memory_pool_alloc(MemoryPool* pool, size_t size) {
    if (!pool || size == 0) {
        return NULL;
    }

    size_t aligned_size = (size + pool->alignment - 1) & ~(pool->alignment - 1);

    if (pool->used + aligned_size > pool->size) {
        printf("Error: Memory pool exhausted\n");
        return NULL;
    }

    void* ptr = (char*)pool->memory + pool->used;
    pool->used += aligned_size;

    return ptr;
}

void memory_pool_reset(MemoryPool* pool) {
    if (pool) {
        pool->used = 0;
    }
}

void memory_pool_destroy(MemoryPool* pool) {
    if (pool) {
        safe_free(&pool->memory);
        safe_free((void**)&pool);
    }
}

void memory_stats_init(void) {
    memset(&global_memory_stats, 0, sizeof(MemoryStats));
}

MemoryStats memory_stats_get(void) {
    return global_memory_stats;
}

void memory_stats_reset(void) {
    memory_stats_init();
}

void memory_leak_check(void) {
    if (global_memory_stats.allocation_count != global_memory_stats.deallocation_count) {
        printf("Memory leak detected:\n");
        printf("  Allocations: %d\n", global_memory_stats.allocation_count);
        printf("  Deallocations: %d\n", global_memory_stats.deallocation_count);
        printf("  Potential leaks: %d\n",
               global_memory_stats.allocation_count - global_memory_stats.deallocation_count);
    } else {
        printf("No memory leaks detected\n");
    }
}

void memory_dump_usage(void) {
    printf("Memory Usage Statistics:\n");
    printf("  Total allocated: %zu bytes\n", global_memory_stats.total_allocated);
    printf("  Current used: %zu bytes\n", global_memory_stats.current_used);
    printf("  Peak usage: %zu bytes\n", global_memory_stats.peak_usage);
    printf("  Allocations: %d\n", global_memory_stats.allocation_count);
    printf("  Deallocations: %d\n", global_memory_stats.deallocation_count);
}