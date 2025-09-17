#ifndef BELLMAN_FORD_H
#define BELLMAN_FORD_H

#include "graph.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct BellmanFordResult {
    int* distance;
    int* predecessor;
    bool has_negative_cycle;
    int source;
    int vertices;
    bool* reachable;
} BellmanFordResult;

typedef struct AlgorithmStats {
    int iterations;
    int relaxations;
    long execution_time_ms;
    size_t memory_used;
} AlgorithmStats;

BellmanFordResult* create_result(int vertices, int source);
void destroy_result(BellmanFordResult* result);
BellmanFordResult* bellman_ford(const Graph* graph, int source);
bool bellman_ford_with_early_termination(const Graph* graph, int source, BellmanFordResult* result);
void initialize_distances(BellmanFordResult* result);
bool relax_edge(const Edge* edge, BellmanFordResult* result);
bool detect_negative_cycle(const Graph* graph, const BellmanFordResult* result);
int* get_shortest_path(const BellmanFordResult* result, int destination, int* path_length);
int get_path_cost(const BellmanFordResult* result, int destination);
bool validate_result(const BellmanFordResult* result);
void print_distances(const BellmanFordResult* result);
void print_paths(const BellmanFordResult* result);
BellmanFordResult* bellman_ford_with_stats(const Graph* graph, int source, AlgorithmStats* stats);

#endif