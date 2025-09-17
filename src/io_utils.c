#include "../include/io_utils.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Graph* read_graph_from_file(const char* filename, GraphFileFormat format) {
    if (!filename) {
        printf("Error: Filename is NULL\n");
        return NULL;
    }

    Graph* graph = NULL;
    bool success = false;

    switch (format) {
        case FORMAT_EDGE_LIST:
            success = load_graph_edge_list(filename, &graph);
            break;
        case FORMAT_ADJACENCY_LIST:
            success = load_graph_adjacency_list(filename, &graph);
            break;
        default:
            printf("Error: Unsupported file format\n");
            return NULL;
    }

    if (!success) {
        printf("Error: Failed to load graph from file: %s\n", filename);
        if (graph) {
            destroy_graph(graph);
        }
        return NULL;
    }

    return graph;
}

bool load_graph_edge_list(const char* filename, Graph** graph) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file: %s\n", filename);
        return false;
    }

    int vertices, edges;
    if (fscanf(file, "%d %d", &vertices, &edges) != 2) {
        printf("Error: Invalid file format - cannot read vertices and edges count\n");
        fclose(file);
        return false;
    }

    if (vertices <= 0 || edges < 0) {
        printf("Error: Invalid graph parameters - vertices: %d, edges: %d\n", vertices, edges);
        fclose(file);
        return false;
    }

    *graph = create_graph(vertices, edges);
    if (!*graph) {
        fclose(file);
        return false;
    }

    for (int i = 0; i < edges; i++) {
        int src, dest, weight;
        if (fscanf(file, "%d %d %d", &src, &dest, &weight) != 3) {
            printf("Error: Invalid edge format at line %d\n", i + 2);
            destroy_graph(*graph);
            *graph = NULL;
            fclose(file);
            return false;
        }

        if (!validate_edge_input(src, dest, weight, vertices)) {
            printf("Error: Invalid edge data at line %d: %d -> %d (weight: %d)\n",
                   i + 2, src, dest, weight);
            destroy_graph(*graph);
            *graph = NULL;
            fclose(file);
            return false;
        }

        if (!add_edge(*graph, src, dest, weight)) {
            printf("Error: Failed to add edge: %d -> %d (weight: %d)\n", src, dest, weight);
            destroy_graph(*graph);
            *graph = NULL;
            fclose(file);
            return false;
        }
    }

    fclose(file);
    return true;
}

bool load_graph_adjacency_list(const char* filename, Graph** graph) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file: %s\n", filename);
        return false;
    }

    int vertices;
    if (fscanf(file, "%d", &vertices) != 1) {
        printf("Error: Invalid file format - cannot read vertices count\n");
        fclose(file);
        return false;
    }

    *graph = create_graph(vertices, 0);
    if (!*graph) {
        fclose(file);
        return false;
    }

    char line[1024];
    fgets(line, sizeof(line), file);

    for (int i = 0; i < vertices; i++) {
        if (!fgets(line, sizeof(line), file)) {
            printf("Error: Unexpected end of file at vertex %d\n", i);
            destroy_graph(*graph);
            *graph = NULL;
            fclose(file);
            return false;
        }

        char* token = strtok(line, " \t\n");
        while (token) {
            int dest, weight;
            if (sscanf(token, "%d:%d", &dest, &weight) == 2) {
                if (!validate_edge_input(i, dest, weight, vertices)) {
                    printf("Error: Invalid edge data: %d -> %d (weight: %d)\n", i, dest, weight);
                    destroy_graph(*graph);
                    *graph = NULL;
                    fclose(file);
                    return false;
                }

                if (!add_edge(*graph, i, dest, weight)) {
                    printf("Error: Failed to add edge: %d -> %d (weight: %d)\n", i, dest, weight);
                    destroy_graph(*graph);
                    *graph = NULL;
                    fclose(file);
                    return false;
                }
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
    return true;
}

Graph* read_graph_from_stdin(void) {
    printf("Enter number of vertices: ");
    int vertices;
    if (scanf("%d", &vertices) != 1 || vertices <= 0) {
        printf("Error: Invalid number of vertices\n");
        return NULL;
    }

    printf("Enter number of edges: ");
    int edges;
    if (scanf("%d", &edges) != 1 || edges < 0) {
        printf("Error: Invalid number of edges\n");
        return NULL;
    }

    Graph* graph = create_graph(vertices, edges);
    if (!graph) {
        return NULL;
    }

    printf("Enter edges in format: src dest weight\n");
    for (int i = 0; i < edges; i++) {
        int src, dest, weight;
        printf("Edge %d: ", i + 1);
        if (scanf("%d %d %d", &src, &dest, &weight) != 3) {
            printf("Error: Invalid edge format\n");
            destroy_graph(graph);
            return NULL;
        }

        if (!validate_edge_input(src, dest, weight, vertices)) {
            printf("Error: Invalid edge data\n");
            destroy_graph(graph);
            return NULL;
        }

        if (!add_edge(graph, src, dest, weight)) {
            printf("Error: Failed to add edge\n");
            destroy_graph(graph);
            return NULL;
        }
    }

    return graph;
}

bool write_graph_to_file(const Graph* graph, const char* filename, GraphFileFormat format) {
    if (!graph || !filename) {
        return false;
    }

    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot create file: %s\n", filename);
        return false;
    }

    switch (format) {
        case FORMAT_EDGE_LIST:
            fprintf(file, "%d %d\n", graph->vertices, graph->edges);
            for (int i = 0; i < graph->edges; i++) {
                fprintf(file, "%d %d %d\n",
                        graph->edge_list[i].src,
                        graph->edge_list[i].dest,
                        graph->edge_list[i].weight);
            }
            break;
        default:
            printf("Error: Unsupported output format\n");
            fclose(file);
            return false;
    }

    fclose(file);
    return true;
}

bool write_result_to_file(const BellmanFordResult* result, const char* filename) {
    if (!result || !filename) {
        return false;
    }

    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot create file: %s\n", filename);
        return false;
    }

    fprintf(file, "Bellman-Ford Algorithm Results\n");
    fprintf(file, "Source vertex: %d\n", result->source);
    fprintf(file, "Number of vertices: %d\n", result->vertices);
    fprintf(file, "Has negative cycle: %s\n", result->has_negative_cycle ? "Yes" : "No");
    fprintf(file, "\nShortest distances:\n");

    for (int i = 0; i < result->vertices; i++) {
        fprintf(file, "Vertex %d: ", i);
        if (result->distance[i] == INFINITY) {
            fprintf(file, "INFINITY\n");
        } else {
            fprintf(file, "%d\n", result->distance[i]);
        }
    }

    fclose(file);
    return true;
}

void print_result_summary(const BellmanFordResult* result) {
    if (!result) {
        printf("Result is NULL\n");
        return;
    }

    printf("\n=== Bellman-Ford Algorithm Results ===\n");
    printf("Source vertex: %d\n", result->source);
    printf("Number of vertices: %d\n", result->vertices);
    printf("Has negative cycle: %s\n", result->has_negative_cycle ? "Yes" : "No");

    if (!result->has_negative_cycle) {
        printf("\nReachable vertices from source %d:\n", result->source);
        int reachable_count = 0;
        for (int i = 0; i < result->vertices; i++) {
            if (result->reachable[i]) {
                printf("  Vertex %d (distance: %d)\n", i, result->distance[i]);
                reachable_count++;
            }
        }
        printf("Total reachable vertices: %d\n", reachable_count);
    }
    printf("======================================\n\n");
}

void print_result_detailed(const BellmanFordResult* result) {
    if (!result) {
        printf("Result is NULL\n");
        return;
    }

    print_result_summary(result);
    if (!result->has_negative_cycle) {
        print_distances(result);
        printf("\n");
        print_paths(result);
    }
}

bool validate_input_file(const char* filename) {
    if (!filename) {
        return false;
    }

    FILE* file = fopen(filename, "r");
    if (!file) {
        return false;
    }

    fclose(file);
    return true;
}

bool validate_vertex_range(int vertex, int max_vertices) {
    return vertex >= 0 && vertex < max_vertices;
}

bool validate_edge_input(int src, int dest, int weight, int max_vertices) {
    return validate_vertex_range(src, max_vertices) &&
           validate_vertex_range(dest, max_vertices);
}

int get_user_choice(const char* prompt, int min_choice, int max_choice) {
    int choice;
    do {
        printf("%s (%d-%d): ", prompt, min_choice, max_choice);
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        if (choice < min_choice || choice > max_choice) {
            printf("Choice must be between %d and %d.\n", min_choice, max_choice);
        }
    } while (choice < min_choice || choice > max_choice);

    return choice;
}

int get_vertex_input(const char* prompt, int max_vertices) {
    return get_user_choice(prompt, 0, max_vertices - 1);
}

bool confirm_action(const char* message) {
    char response;
    printf("%s (y/n): ", message);
    scanf(" %c", &response);
    return response == 'y' || response == 'Y';
}

const char* io_error_to_string(IOError error) {
    switch (error) {
        case IO_SUCCESS:
            return "Success";
        case IO_ERROR_FILE_NOT_FOUND:
            return "File not found";
        case IO_ERROR_INVALID_FORMAT:
            return "Invalid file format";
        case IO_ERROR_MEMORY_ALLOCATION:
            return "Memory allocation failed";
        case IO_ERROR_INVALID_INPUT:
            return "Invalid input";
        case IO_ERROR_WRITE_FAILED:
            return "Write operation failed";
        default:
            return "Unknown error";
    }
}

void print_io_error(IOError error, const char* context) {
    printf("I/O Error");
    if (context) {
        printf(" in %s", context);
    }
    printf(": %s\n", io_error_to_string(error));
}