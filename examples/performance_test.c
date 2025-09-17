#include "../include/graph.h"
#include "../include/bellman_ford.h"
#include "../include/cycle_detection.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

Graph* generate_random_graph(int vertices, int edges, int min_weight, int max_weight) {
    Graph* graph = create_graph(vertices, edges);
    if (!graph) {
        return NULL;
    }

    srand((unsigned int)time(NULL));

    for (int i = 0; i < edges; i++) {
        int src = rand() % vertices;
        int dest = rand() % vertices;
        int weight = min_weight + rand() % (max_weight - min_weight + 1);

        if (!add_edge(graph, src, dest, weight)) {
            printf("Warning: Failed to add edge %d -> %d\n", src, dest);
        }
    }

    return graph;
}

void run_performance_test(int vertices, int edges, int min_weight, int max_weight) {
    printf("\n=== Performance Test ===\n");
    printf("Vertices: %d, Edges: %d\n", vertices, edges);
    printf("Weight range: [%d, %d]\n", min_weight, max_weight);

    Graph* graph = generate_random_graph(vertices, edges, min_weight, max_weight);
    if (!graph) {
        printf("Failed to generate test graph\n");
        return;
    }

    printf("Graph generated successfully\n");

    clock_t total_start = clock();

    for (int source = 0; source < vertices && source < 5; source++) {
        printf("\nTesting from source %d...\n", source);

        AlgorithmStats stats;
        BellmanFordResult* result = bellman_ford_with_stats(graph, source, &stats);

        if (result) {
            printf("  Iterations: %d\n", stats.iterations);
            printf("  Relaxations: %d\n", stats.relaxations);
            printf("  Execution time: %ld ms\n", stats.execution_time_ms);
            printf("  Has negative cycle: %s\n",
                   result->has_negative_cycle ? "Yes" : "No");

            int reachable_count = 0;
            for (int i = 0; i < result->vertices; i++) {
                if (result->reachable[i]) {
                    reachable_count++;
                }
            }
            printf("  Reachable vertices: %d/%d\n", reachable_count, vertices);

            destroy_result(result);
        } else {
            printf("  Algorithm failed\n");
        }
    }

    clock_t total_end = clock();
    double total_time = ((double)(total_end - total_start) / CLOCKS_PER_SEC) * 1000;

    printf("\nTotal test time: %.2f ms\n", total_time);

    printf("\nChecking for negative cycles...\n");
    clock_t cycle_start = clock();
    bool has_cycle = has_negative_cycle(graph);
    clock_t cycle_end = clock();
    double cycle_time = ((double)(cycle_end - cycle_start) / CLOCKS_PER_SEC) * 1000;

    printf("Negative cycle detection: %s (%.2f ms)\n",
           has_cycle ? "Found" : "None", cycle_time);

    destroy_graph(graph);
    printf("=== Test completed ===\n");
}

int main() {
    printf("=== Bellman-Ford Algorithm Performance Testing ===\n");

    memory_stats_init();

    printf("\nRunning multiple performance tests...\n");

    run_performance_test(10, 20, -5, 10);
    run_performance_test(50, 100, -10, 20);
    run_performance_test(100, 300, -15, 25);

    printf("\n=== Memory Usage Summary ===\n");
    memory_dump_usage();
    memory_leak_check();

    return 0;
}