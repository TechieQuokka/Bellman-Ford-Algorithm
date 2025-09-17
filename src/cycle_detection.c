#include "../include/cycle_detection.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

CycleInfo* create_cycle_info(int max_length) {
    if (max_length <= 0) {
        return NULL;
    }

    CycleInfo* cycle = (CycleInfo*)safe_malloc(sizeof(CycleInfo));
    if (!cycle) {
        return NULL;
    }

    cycle->vertices = (int*)safe_malloc(max_length * sizeof(int));
    cycle->edges = (int*)safe_malloc(max_length * sizeof(int));

    if (!cycle->vertices || !cycle->edges) {
        destroy_cycle_info(cycle);
        return NULL;
    }

    cycle->length = 0;
    cycle->total_weight = 0;
    cycle->is_negative = false;

    return cycle;
}

void destroy_cycle_info(CycleInfo* cycle) {
    if (cycle) {
        safe_free((void**)&cycle->vertices);
        safe_free((void**)&cycle->edges);
        safe_free((void**)&cycle);
    }
}

CycleInfo* copy_cycle_info(const CycleInfo* cycle) {
    if (!cycle) {
        return NULL;
    }

    CycleInfo* new_cycle = create_cycle_info(cycle->length);
    if (!new_cycle) {
        return NULL;
    }

    memcpy(new_cycle->vertices, cycle->vertices, cycle->length * sizeof(int));
    memcpy(new_cycle->edges, cycle->edges, cycle->length * sizeof(int));
    new_cycle->length = cycle->length;
    new_cycle->total_weight = cycle->total_weight;
    new_cycle->is_negative = cycle->is_negative;

    return new_cycle;
}

bool has_negative_cycle(const Graph* graph) {
    if (!graph || graph->vertices == 0) {
        return false;
    }

    for (int source = 0; source < graph->vertices; source++) {
        BellmanFordResult* result = bellman_ford(graph, source);
        if (result) {
            bool has_cycle = result->has_negative_cycle;
            destroy_result(result);
            if (has_cycle) {
                return true;
            }
        }
    }

    return false;
}

CycleInfo* find_negative_cycle(const Graph* graph, int source) {
    if (!graph || source < 0 || source >= graph->vertices) {
        return NULL;
    }

    BellmanFordResult* result = bellman_ford(graph, source);
    if (!result || !result->has_negative_cycle) {
        if (result) {
            destroy_result(result);
        }
        return NULL;
    }

    int* distance = (int*)safe_malloc(graph->vertices * sizeof(int));
    if (!distance) {
        destroy_result(result);
        return NULL;
    }

    memcpy(distance, result->distance, graph->vertices * sizeof(int));

    for (int i = 0; i < graph->vertices; i++) {
        for (int j = 0; j < graph->edges; j++) {
            const Edge* edge = &graph->edge_list[j];
            if (distance[edge->src] != INT_MAX &&
                distance[edge->src] + edge->weight < distance[edge->dest]) {
                distance[edge->dest] = distance[edge->src] + edge->weight;
            }
        }
    }

    CycleInfo* cycle = NULL;
    for (int i = 0; i < graph->edges; i++) {
        const Edge* edge = &graph->edge_list[i];
        if (distance[edge->src] != INT_MAX &&
            distance[edge->src] + edge->weight < distance[edge->dest]) {

            cycle = create_cycle_info(graph->vertices);
            if (cycle) {
                int current = edge->dest;
                bool visited[MAX_VERTICES] = {false};
                int path[MAX_VERTICES];
                int path_length = 0;

                while (!visited[current] && path_length < graph->vertices) {
                    visited[current] = true;
                    path[path_length++] = current;
                    current = result->predecessor[current];
                    if (current == -1) break;
                }

                if (current != -1 && visited[current]) {
                    int cycle_start = -1;
                    for (int k = 0; k < path_length; k++) {
                        if (path[k] == current) {
                            cycle_start = k;
                            break;
                        }
                    }

                    if (cycle_start != -1) {
                        cycle->length = path_length - cycle_start;
                        for (int k = 0; k < cycle->length; k++) {
                            cycle->vertices[k] = path[cycle_start + k];
                        }
                        cycle->total_weight = calculate_cycle_weight(graph, cycle);
                        cycle->is_negative = (cycle->total_weight < 0);
                    }
                }
            }
            break;
        }
    }

    safe_free((void**)&distance);
    destroy_result(result);
    return cycle;
}

CycleInfo* find_any_cycle(const Graph* graph) {
    if (!graph) {
        return NULL;
    }

    for (int source = 0; source < graph->vertices; source++) {
        CycleInfo* cycle = find_negative_cycle(graph, source);
        if (cycle) {
            return cycle;
        }
    }

    return NULL;
}

bool is_cycle_reachable(const Graph* graph, const CycleInfo* cycle, int source) {
    if (!graph || !cycle || source < 0 || source >= graph->vertices) {
        return false;
    }

    BellmanFordResult* result = bellman_ford(graph, source);
    if (!result) {
        return false;
    }

    bool reachable = false;
    for (int i = 0; i < cycle->length; i++) {
        if (result->reachable[cycle->vertices[i]]) {
            reachable = true;
            break;
        }
    }

    destroy_result(result);
    return reachable;
}

int count_negative_cycles(const Graph* graph) {
    if (!graph) {
        return 0;
    }

    int count = 0;
    bool found_cycles[MAX_VERTICES] = {false};

    for (int source = 0; source < graph->vertices; source++) {
        if (found_cycles[source]) {
            continue;
        }

        CycleInfo* cycle = find_negative_cycle(graph, source);
        if (cycle) {
            count++;
            for (int i = 0; i < cycle->length; i++) {
                found_cycles[cycle->vertices[i]] = true;
            }
            destroy_cycle_info(cycle);
        }
    }

    return count;
}

CycleInfo** find_all_negative_cycles(const Graph* graph, int* cycle_count) {
    if (!graph || !cycle_count) {
        return NULL;
    }

    *cycle_count = 0;
    CycleInfo** cycles = (CycleInfo**)safe_malloc(graph->vertices * sizeof(CycleInfo*));
    if (!cycles) {
        return NULL;
    }

    bool found_cycles[MAX_VERTICES] = {false};

    for (int source = 0; source < graph->vertices; source++) {
        if (found_cycles[source]) {
            continue;
        }

        CycleInfo* cycle = find_negative_cycle(graph, source);
        if (cycle) {
            cycles[*cycle_count] = cycle;
            (*cycle_count)++;

            for (int i = 0; i < cycle->length; i++) {
                found_cycles[cycle->vertices[i]] = true;
            }
        }
    }

    if (*cycle_count == 0) {
        safe_free((void**)&cycles);
        return NULL;
    }

    return cycles;
}

void print_cycle_info(const CycleInfo* cycle) {
    if (!cycle) {
        printf("Cycle is NULL\n");
        return;
    }

    printf("Cycle Information:\n");
    printf("  Length: %d vertices\n", cycle->length);
    printf("  Total weight: %d\n", cycle->total_weight);
    printf("  Is negative: %s\n", cycle->is_negative ? "Yes" : "No");
    printf("  Vertices: [");

    for (int i = 0; i < cycle->length; i++) {
        printf("%d", cycle->vertices[i]);
        if (i < cycle->length - 1) {
            printf(" -> ");
        }
    }

    if (cycle->length > 0) {
        printf(" -> %d", cycle->vertices[0]);
    }

    printf("]\n");
}

bool validate_cycle(const Graph* graph, const CycleInfo* cycle) {
    if (!graph || !cycle || cycle->length <= 0) {
        return false;
    }

    for (int i = 0; i < cycle->length; i++) {
        if (cycle->vertices[i] < 0 || cycle->vertices[i] >= graph->vertices) {
            return false;
        }
    }

    for (int i = 0; i < cycle->length; i++) {
        int src = cycle->vertices[i];
        int dest = cycle->vertices[(i + 1) % cycle->length];

        bool edge_found = false;
        for (int j = 0; j < graph->edges; j++) {
            if (graph->edge_list[j].src == src && graph->edge_list[j].dest == dest) {
                edge_found = true;
                break;
            }
        }

        if (!edge_found) {
            return false;
        }
    }

    return true;
}

int calculate_cycle_weight(const Graph* graph, const CycleInfo* cycle) {
    if (!graph || !cycle || cycle->length <= 0) {
        return 0;
    }

    int total_weight = 0;

    for (int i = 0; i < cycle->length; i++) {
        int src = cycle->vertices[i];
        int dest = cycle->vertices[(i + 1) % cycle->length];

        for (int j = 0; j < graph->edges; j++) {
            if (graph->edge_list[j].src == src && graph->edge_list[j].dest == dest) {
                total_weight += graph->edge_list[j].weight;
                break;
            }
        }
    }

    return total_weight;
}