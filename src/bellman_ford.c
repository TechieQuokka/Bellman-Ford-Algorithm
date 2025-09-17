#include "../include/bellman_ford.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

BellmanFordResult* create_result(int vertices, int source) {
    if (vertices <= 0 || source < 0 || source >= vertices) {
        printf("Error: Invalid parameters for result creation\n");
        return NULL;
    }

    BellmanFordResult* result = (BellmanFordResult*)safe_malloc(sizeof(BellmanFordResult));
    if (!result) {
        printf("Error: Memory allocation failed for result\n");
        return NULL;
    }

    result->distance = (int*)safe_malloc(vertices * sizeof(int));
    result->predecessor = (int*)safe_malloc(vertices * sizeof(int));
    result->reachable = (bool*)safe_malloc(vertices * sizeof(bool));

    if (!result->distance || !result->predecessor || !result->reachable) {
        printf("Error: Memory allocation failed for result arrays\n");
        destroy_result(result);
        return NULL;
    }

    result->vertices = vertices;
    result->source = source;
    result->has_negative_cycle = false;

    return result;
}

void destroy_result(BellmanFordResult* result) {
    if (result) {
        safe_free((void**)&result->distance);
        safe_free((void**)&result->predecessor);
        safe_free((void**)&result->reachable);
        safe_free((void**)&result);
    }
}

void initialize_distances(BellmanFordResult* result) {
    if (!result) {
        return;
    }

    for (int i = 0; i < result->vertices; i++) {
        result->distance[i] = (i == result->source) ? 0 : INFINITY;
        result->predecessor[i] = -1;
        result->reachable[i] = (i == result->source);
    }
}

bool relax_edge(const Edge* edge, BellmanFordResult* result) {
    if (!edge || !result) {
        return false;
    }

    if (result->distance[edge->src] != INFINITY &&
        result->distance[edge->src] + edge->weight < result->distance[edge->dest]) {

        result->distance[edge->dest] = result->distance[edge->src] + edge->weight;
        result->predecessor[edge->dest] = edge->src;
        result->reachable[edge->dest] = true;
        return true;
    }

    return false;
}

bool detect_negative_cycle(const Graph* graph, const BellmanFordResult* result) {
    if (!graph || !result) {
        return false;
    }

    for (int i = 0; i < graph->edges; i++) {
        const Edge* edge = &graph->edge_list[i];
        if (result->distance[edge->src] != INFINITY &&
            result->distance[edge->src] + edge->weight < result->distance[edge->dest]) {
            return true;
        }
    }

    return false;
}

BellmanFordResult* bellman_ford(const Graph* graph, int source) {
    if (!graph || !validate_graph(graph)) {
        printf("Error: Invalid graph\n");
        return NULL;
    }

    if (source < 0 || source >= graph->vertices) {
        printf("Error: Invalid source vertex: %d\n", source);
        return NULL;
    }

    BellmanFordResult* result = create_result(graph->vertices, source);
    if (!result) {
        return NULL;
    }

    initialize_distances(result);

    for (int i = 0; i < graph->vertices - 1; i++) {
        bool updated = false;
        for (int j = 0; j < graph->edges; j++) {
            if (relax_edge(&graph->edge_list[j], result)) {
                updated = true;
            }
        }

        if (!updated) {
            break;
        }
    }

    result->has_negative_cycle = detect_negative_cycle(graph, result);

    if (result->has_negative_cycle) {
        printf("Warning: Negative cycle detected in graph\n");
    }

    return result;
}

bool bellman_ford_with_early_termination(const Graph* graph, int source, BellmanFordResult* result) {
    if (!graph || !result || !validate_graph(graph)) {
        return false;
    }

    initialize_distances(result);

    for (int i = 0; i < graph->vertices - 1; i++) {
        bool updated = false;
        for (int j = 0; j < graph->edges; j++) {
            if (relax_edge(&graph->edge_list[j], result)) {
                updated = true;
            }
        }

        if (!updated) {
            printf("Early termination at iteration %d\n", i + 1);
            break;
        }
    }

    result->has_negative_cycle = detect_negative_cycle(graph, result);
    return !result->has_negative_cycle;
}

int* get_shortest_path(const BellmanFordResult* result, int destination, int* path_length) {
    if (!result || !path_length || destination < 0 || destination >= result->vertices) {
        return NULL;
    }

    if (!result->reachable[destination]) {
        *path_length = 0;
        return NULL;
    }

    int temp_path[MAX_VERTICES];
    int temp_length = 0;
    int current = destination;

    while (current != -1 && temp_length < MAX_VERTICES) {
        temp_path[temp_length++] = current;
        current = result->predecessor[current];
    }

    if (temp_length == 0) {
        *path_length = 0;
        return NULL;
    }

    int* path = (int*)safe_malloc(temp_length * sizeof(int));
    if (!path) {
        *path_length = 0;
        return NULL;
    }

    for (int i = 0; i < temp_length; i++) {
        path[i] = temp_path[temp_length - 1 - i];
    }

    *path_length = temp_length;
    return path;
}

int get_path_cost(const BellmanFordResult* result, int destination) {
    if (!result || destination < 0 || destination >= result->vertices) {
        return INFINITY;
    }

    return result->distance[destination];
}

bool validate_result(const BellmanFordResult* result) {
    if (!result || !result->distance || !result->predecessor || !result->reachable) {
        return false;
    }

    if (result->vertices <= 0 || result->source < 0 || result->source >= result->vertices) {
        return false;
    }

    if (result->distance[result->source] != 0) {
        return false;
    }

    return true;
}

void print_distances(const BellmanFordResult* result) {
    if (!result) {
        printf("Result is NULL\n");
        return;
    }

    printf("Shortest distances from vertex %d:\n", result->source);
    for (int i = 0; i < result->vertices; i++) {
        printf("Vertex %d: ", i);
        if (result->distance[i] == INFINITY) {
            printf("INFINITY\n");
        } else {
            printf("%d\n", result->distance[i]);
        }
    }
}

void print_paths(const BellmanFordResult* result) {
    if (!result) {
        printf("Result is NULL\n");
        return;
    }

    printf("Shortest paths from vertex %d:\n", result->source);
    for (int i = 0; i < result->vertices; i++) {
        if (i == result->source) {
            printf("Path to %d: [%d] (cost: 0)\n", i, i);
            continue;
        }

        int path_length;
        int* path = get_shortest_path(result, i, &path_length);

        if (!path || path_length == 0) {
            printf("Path to %d: No path exists\n", i);
        } else {
            printf("Path to %d: [", i);
            for (int j = 0; j < path_length; j++) {
                printf("%d", path[j]);
                if (j < path_length - 1) {
                    printf(" -> ");
                }
            }
            printf("] (cost: %d)\n", result->distance[i]);
            safe_free((void**)&path);
        }
    }
}

BellmanFordResult* bellman_ford_with_stats(const Graph* graph, int source, AlgorithmStats* stats) {
    if (!graph || !stats) {
        return NULL;
    }

    memset(stats, 0, sizeof(AlgorithmStats));
    clock_t start_time = clock();

    BellmanFordResult* result = create_result(graph->vertices, source);
    if (!result) {
        return NULL;
    }

    initialize_distances(result);

    for (int i = 0; i < graph->vertices - 1; i++) {
        bool updated = false;
        stats->iterations++;

        for (int j = 0; j < graph->edges; j++) {
            if (relax_edge(&graph->edge_list[j], result)) {
                updated = true;
                stats->relaxations++;
            }
        }

        if (!updated) {
            break;
        }
    }

    result->has_negative_cycle = detect_negative_cycle(graph, result);

    clock_t end_time = clock();
    stats->execution_time_ms = ((double)(end_time - start_time) / CLOCKS_PER_SEC) * 1000;

    MemoryStats mem_stats = memory_stats_get();
    stats->memory_used = mem_stats.current_used;

    return result;
}