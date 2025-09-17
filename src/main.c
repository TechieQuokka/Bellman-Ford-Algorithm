#include "../include/graph.h"
#include "../include/bellman_ford.h"
#include "../include/io_utils.h"
#include "../include/memory.h"
#include "../include/cycle_detection.h"
#include <stdio.h>
#include <stdlib.h>

void print_menu() {
    printf("\n=== Bellman-Ford Algorithm Implementation ===\n");
    printf("1. Load graph from file (edge list format)\n");
    printf("2. Create graph manually\n");
    printf("3. Run Bellman-Ford algorithm\n");
    printf("4. Check for negative cycles\n");
    printf("5. Print graph information\n");
    printf("6. Save results to file\n");
    printf("7. Memory usage statistics\n");
    printf("8. Algorithm performance statistics\n");
    printf("0. Exit\n");
    printf("============================================\n");
}

void print_help() {
    printf("\n=== File Format Help ===\n");
    printf("Edge list format:\n");
    printf("Line 1: <vertices> <edges>\n");
    printf("Following lines: <src> <dest> <weight>\n");
    printf("\nExample:\n");
    printf("4 5\n");
    printf("0 1 2\n");
    printf("1 2 3\n");
    printf("2 3 1\n");
    printf("3 1 -8\n");
    printf("0 3 4\n");
    printf("========================\n");
}

int main() {
    Graph* graph = NULL;
    BellmanFordResult* result = NULL;
    AlgorithmStats stats;
    int choice;

    memory_stats_init();

    printf("Welcome to Bellman-Ford Algorithm Implementation\n");
    printf("Type 'h' for help on file formats\n");

    do {
        print_menu();
        choice = get_user_choice("Select an option", 0, 8);

        switch (choice) {
            case 1: {
                if (graph) {
                    if (confirm_action("Current graph will be replaced. Continue?")) {
                        destroy_graph(graph);
                        graph = NULL;
                    } else {
                        break;
                    }
                }

                printf("Enter filename: ");
                char filename[256];
                if (scanf("%255s", filename) == 1) {
                    if (validate_input_file(filename)) {
                        graph = read_graph_from_file(filename, FORMAT_EDGE_LIST);
                        if (graph) {
                            printf("Graph loaded successfully!\n");
                            printf("Vertices: %d, Edges: %d\n", graph->vertices, graph->edges);
                        } else {
                            printf("Failed to load graph from file.\n");
                        }
                    } else {
                        printf("File not found or cannot be opened.\n");
                    }
                } else {
                    printf("Invalid filename.\n");
                }
                break;
            }

            case 2: {
                if (graph) {
                    if (confirm_action("Current graph will be replaced. Continue?")) {
                        destroy_graph(graph);
                        graph = NULL;
                    } else {
                        break;
                    }
                }

                graph = read_graph_from_stdin();
                if (graph) {
                    printf("Graph created successfully!\n");
                } else {
                    printf("Failed to create graph.\n");
                }
                break;
            }

            case 3: {
                if (!graph) {
                    printf("No graph loaded. Please load or create a graph first.\n");
                    break;
                }

                int source = get_vertex_input("Enter source vertex", graph->vertices);

                if (result) {
                    destroy_result(result);
                }

                printf("Running Bellman-Ford algorithm...\n");
                result = bellman_ford_with_stats(graph, source, &stats);

                if (result) {
                    print_result_detailed(result);
                    printf("\nPerformance Statistics:\n");
                    printf("  Iterations: %d\n", stats.iterations);
                    printf("  Relaxations: %d\n", stats.relaxations);
                    printf("  Execution time: %ld ms\n", stats.execution_time_ms);
                    printf("  Memory used: %zu bytes\n", stats.memory_used);

                    if (result->has_negative_cycle) {
                        printf("\nWarning: Negative cycle detected!\n");
                        printf("Shortest path distances may not be reliable.\n");
                    }
                } else {
                    printf("Failed to run Bellman-Ford algorithm.\n");
                }
                break;
            }

            case 4: {
                if (!graph) {
                    printf("No graph loaded. Please load or create a graph first.\n");
                    break;
                }

                printf("Checking for negative cycles...\n");

                if (has_negative_cycle(graph)) {
                    printf("Negative cycle detected in the graph!\n");

                    int source = get_vertex_input("Enter source vertex to find cycle", graph->vertices);
                    CycleInfo* cycle = find_negative_cycle(graph, source);

                    if (cycle) {
                        print_cycle_info(cycle);
                        destroy_cycle_info(cycle);
                    } else {
                        printf("Could not trace the negative cycle from this source.\n");
                    }

                    int cycle_count = count_negative_cycles(graph);
                    printf("Total negative cycles found: %d\n", cycle_count);
                } else {
                    printf("No negative cycles found in the graph.\n");
                }
                break;
            }

            case 5: {
                if (!graph) {
                    printf("No graph loaded. Please load or create a graph first.\n");
                    break;
                }

                print_graph(graph);
                printf("\nGraph Properties:\n");
                printf("  Has negative edges: %s\n", has_negative_edges(graph) ? "Yes" : "No");
                printf("  Maximum edge weight: %d\n", get_max_edge_weight(graph));
                printf("  Minimum edge weight: %d\n", get_min_edge_weight(graph));
                printf("  Graph is valid: %s\n", validate_graph(graph) ? "Yes" : "No");
                break;
            }

            case 6: {
                if (!result) {
                    printf("No results available. Please run the algorithm first.\n");
                    break;
                }

                printf("Enter output filename: ");
                char filename[256];
                if (scanf("%255s", filename) == 1) {
                    if (write_result_to_file(result, filename)) {
                        printf("Results saved to file: %s\n", filename);
                    } else {
                        printf("Failed to save results to file.\n");
                    }
                } else {
                    printf("Invalid filename.\n");
                }
                break;
            }

            case 7: {
                memory_dump_usage();
                memory_leak_check();
                break;
            }

            case 8: {
                if (!result) {
                    printf("No algorithm statistics available. Please run the algorithm first.\n");
                    break;
                }

                printf("\n=== Algorithm Performance Statistics ===\n");
                printf("Iterations completed: %d\n", stats.iterations);
                printf("Edge relaxations performed: %d\n", stats.relaxations);
                printf("Execution time: %ld milliseconds\n", stats.execution_time_ms);
                printf("Memory usage: %zu bytes\n", stats.memory_used);

                if (graph) {
                    printf("Graph size: %d vertices, %d edges\n", graph->vertices, graph->edges);
                    printf("Theoretical complexity: O(%d * %d) = O(%d)\n",
                           graph->vertices, graph->edges, graph->vertices * graph->edges);
                }
                printf("=======================================\n");
                break;
            }

            case 0:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }

        if (choice != 0) {
            printf("\nPress Enter to continue...");
            while (getchar() != '\n');
            getchar();
        }

    } while (choice != 0);

    if (graph) {
        destroy_graph(graph);
    }

    if (result) {
        destroy_result(result);
    }

    printf("\nFinal memory check:\n");
    memory_leak_check();

    return 0;
}