#ifndef CYCLE_DETECTION_H
#define CYCLE_DETECTION_H

#include "graph.h"
#include "bellman_ford.h"

typedef struct CycleInfo {
    int* vertices;
    int* edges;
    int length;
    int total_weight;
    bool is_negative;
} CycleInfo;

bool has_negative_cycle(const Graph* graph);
CycleInfo* find_negative_cycle(const Graph* graph, int source);
CycleInfo* find_any_cycle(const Graph* graph);
bool is_cycle_reachable(const Graph* graph, const CycleInfo* cycle, int source);
int count_negative_cycles(const Graph* graph);
CycleInfo** find_all_negative_cycles(const Graph* graph, int* cycle_count);
CycleInfo* create_cycle_info(int max_length);
void destroy_cycle_info(CycleInfo* cycle);
CycleInfo* copy_cycle_info(const CycleInfo* cycle);
void print_cycle_info(const CycleInfo* cycle);
bool validate_cycle(const Graph* graph, const CycleInfo* cycle);
int calculate_cycle_weight(const Graph* graph, const CycleInfo* cycle);

#endif