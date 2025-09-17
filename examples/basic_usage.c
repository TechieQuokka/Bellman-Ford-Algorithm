#include "../include/graph.h"
#include "../include/bellman_ford.h"
#include "../include/memory.h"
#include <stdio.h>

int main() {
    printf("=== Basic Bellman-Ford Algorithm Usage Example ===\n\n");

    memory_stats_init();

    Graph* graph = create_graph(5, 8);
    if (!graph) {
        printf("Failed to create graph\n");
        return 1;
    }

    printf("Adding edges to the graph...\n");
    add_edge(graph, 0, 1, 6);
    add_edge(graph, 0, 3, 7);
    add_edge(graph, 1, 2, 5);
    add_edge(graph, 1, 3, 8);
    add_edge(graph, 1, 4, -4);
    add_edge(graph, 2, 1, -2);
    add_edge(graph, 3, 2, -3);
    add_edge(graph, 3, 4, 9);
    add_edge(graph, 4, 0, 2);
    add_edge(graph, 4, 2, 7);

    printf("Graph created with %d vertices and %d edges\n\n",
           graph->vertices, graph->edges);

    print_graph(graph);

    int source = 0;
    printf("\nRunning Bellman-Ford algorithm from source vertex %d...\n", source);

    BellmanFordResult* result = bellman_ford(graph, source);
    if (!result) {
        printf("Failed to run Bellman-Ford algorithm\n");
        destroy_graph(graph);
        return 1;
    }

    printf("\nResults:\n");
    if (result->has_negative_cycle) {
        printf("Warning: Negative cycle detected!\n");
    } else {
        printf("No negative cycles found.\n");
    }

    print_distances(result);
    printf("\n");
    print_paths(result);

    destroy_result(result);
    destroy_graph(graph);

    printf("\nMemory usage summary:\n");
    memory_dump_usage();
    memory_leak_check();

    printf("\n=== Example completed successfully ===\n");
    return 0;
}