#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdbool.h>

typedef struct MemoryPool {
    void* memory;
    size_t size;
    size_t used;
    size_t alignment;
} MemoryPool;

typedef struct MemoryStats {
    size_t total_allocated;
    size_t current_used;
    size_t peak_usage;
    int allocation_count;
    int deallocation_count;
} MemoryStats;

void* safe_malloc(size_t size);
void* safe_calloc(size_t num, size_t size);
void* safe_realloc(void* ptr, size_t new_size);
void safe_free(void** ptr);
MemoryPool* memory_pool_create(size_t size);
void* memory_pool_alloc(MemoryPool* pool, size_t size);
void memory_pool_reset(MemoryPool* pool);
void memory_pool_destroy(MemoryPool* pool);
void memory_stats_init(void);
MemoryStats memory_stats_get(void);
void memory_stats_reset(void);
void memory_leak_check(void);
void memory_dump_usage(void);

#endif