#include "../include/graph.h"
#include "../include/bellman_ford.h"
#include "../include/io_utils.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    printf("=== File Input Example ===\n\n");

    if (argc != 3) {
        printf("Usage: %s <graph_file> <source_vertex>\n", argv[0]);
        printf("Example: %s data/small_graph.txt 0\n", argv[0]);
        return 1;
    }

    char* filename = argv[1];
    int source = atoi(argv[2]);

    memory_stats_init();

    printf("Loading graph from file: %s\n", filename);
    Graph* graph = read_graph_from_file(filename, FORMAT_EDGE_LIST);
    if (!graph) {
        printf("Failed to load graph from file\n");
        return 1;
    }

    printf("Graph loaded successfully!\n");
    printf("Vertices: %d, Edges: %d\n\n", graph->vertices, graph->edges);

    if (source < 0 || source >= graph->vertices) {
        printf("Error: Invalid source vertex %d (must be 0-%d)\n",
               source, graph->vertices - 1);
        destroy_graph(graph);
        return 1;
    }

    printf("Graph properties:\n");
    printf("  Has negative edges: %s\n", has_negative_edges(graph) ? "Yes" : "No");
    printf("  Max edge weight: %d\n", get_max_edge_weight(graph));
    printf("  Min edge weight: %d\n", get_min_edge_weight(graph));
    printf("\n");

    printf("Running Bellman-Ford algorithm from source %d...\n", source);
    AlgorithmStats stats;
    BellmanFordResult* result = bellman_ford_with_stats(graph, source, &stats);

    if (!result) {
        printf("Failed to run algorithm\n");
        destroy_graph(graph);
        return 1;
    }

    printf("\nAlgorithm completed!\n");
    printf("Performance statistics:\n");
    printf("  Iterations: %d\n", stats.iterations);
    printf("  Relaxations: %d\n", stats.relaxations);
    printf("  Execution time: %ld ms\n", stats.execution_time_ms);
    printf("  Memory used: %zu bytes\n", stats.memory_used);

    print_result_summary(result);

    char output_file[256];
    snprintf(output_file, sizeof(output_file), "result_source_%d.txt", source);
    if (write_result_to_file(result, output_file)) {
        printf("Results saved to: %s\n", output_file);
    }

    destroy_result(result);
    destroy_graph(graph);

    printf("\nMemory check:\n");
    memory_leak_check();

    return 0;
}