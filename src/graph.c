#include "../include/graph.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Graph* create_graph(int vertices, int initial_edge_capacity) {
    if (vertices <= 0 || vertices > MAX_VERTICES) {
        printf("Error: Invalid number of vertices: %d\n", vertices);
        return NULL;
    }

    if (initial_edge_capacity <= 0) {
        initial_edge_capacity = 10;
    }

    Graph* graph = (Graph*)safe_malloc(sizeof(Graph));
    if (!graph) {
        printf("Error: Memory allocation failed for graph\n");
        return NULL;
    }

    graph->vertices = vertices;
    graph->edges = 0;
    graph->capacity = initial_edge_capacity;
    graph->edge_list = (Edge*)safe_malloc(initial_edge_capacity * sizeof(Edge));

    if (!graph->edge_list) {
        printf("Error: Memory allocation failed for edge list\n");
        safe_free((void**)&graph);
        return NULL;
    }

    return graph;
}

void destroy_graph(Graph* graph) {
    if (graph) {
        safe_free((void**)&graph->edge_list);
        safe_free((void**)&graph);
    }
}

bool add_edge(Graph* graph, int src, int dest, int weight) {
    if (!graph) {
        printf("Error: Graph is NULL\n");
        return false;
    }

    if (!is_vertex_valid(graph, src) || !is_vertex_valid(graph, dest)) {
        printf("Error: Invalid vertex indices - src: %d, dest: %d\n", src, dest);
        return false;
    }

    if (graph->edges >= graph->capacity) {
        int new_capacity = graph->capacity * 2;
        if (new_capacity > MAX_EDGES) {
            new_capacity = MAX_EDGES;
        }

        if (graph->edges >= new_capacity) {
            printf("Error: Maximum edge capacity reached\n");
            return false;
        }

        Edge* new_edge_list = (Edge*)safe_realloc(graph->edge_list,
                                                 new_capacity * sizeof(Edge));
        if (!new_edge_list) {
            printf("Error: Memory reallocation failed\n");
            return false;
        }

        graph->edge_list = new_edge_list;
        graph->capacity = new_capacity;
    }

    graph->edge_list[graph->edges].src = src;
    graph->edge_list[graph->edges].dest = dest;
    graph->edge_list[graph->edges].weight = weight;
    graph->edges++;

    return true;
}

bool remove_edge(Graph* graph, int src, int dest) {
    if (!graph) {
        return false;
    }

    for (int i = 0; i < graph->edges; i++) {
        if (graph->edge_list[i].src == src && graph->edge_list[i].dest == dest) {
            for (int j = i; j < graph->edges - 1; j++) {
                graph->edge_list[j] = graph->edge_list[j + 1];
            }
            graph->edges--;
            return true;
        }
    }

    return false;
}

int get_edge_count(const Graph* graph) {
    return graph ? graph->edges : 0;
}

bool validate_graph(const Graph* graph) {
    if (!graph) {
        return false;
    }

    if (graph->vertices <= 0 || graph->vertices > MAX_VERTICES) {
        return false;
    }

    if (graph->edges < 0 || graph->edges > MAX_EDGES) {
        return false;
    }

    if (graph->capacity < graph->edges) {
        return false;
    }

    if (!graph->edge_list && graph->capacity > 0) {
        return false;
    }

    for (int i = 0; i < graph->edges; i++) {
        if (!is_vertex_valid(graph, graph->edge_list[i].src) ||
            !is_vertex_valid(graph, graph->edge_list[i].dest)) {
            return false;
        }
    }

    return true;
}

void print_graph(const Graph* graph) {
    if (!graph) {
        printf("Graph is NULL\n");
        return;
    }

    printf("Graph Information:\n");
    printf("Vertices: %d, Edges: %d\n", graph->vertices, graph->edges);
    printf("Edge List:\n");

    for (int i = 0; i < graph->edges; i++) {
        printf("  %d -> %d (weight: %d)\n",
               graph->edge_list[i].src,
               graph->edge_list[i].dest,
               graph->edge_list[i].weight);
    }
}

bool is_vertex_valid(const Graph* graph, int vertex) {
    return graph && vertex >= 0 && vertex < graph->vertices;
}

bool has_negative_edges(const Graph* graph) {
    if (!graph) {
        return false;
    }

    for (int i = 0; i < graph->edges; i++) {
        if (graph->edge_list[i].weight < 0) {
            return true;
        }
    }

    return false;
}

int get_max_edge_weight(const Graph* graph) {
    if (!graph || graph->edges == 0) {
        return 0;
    }

    int max_weight = graph->edge_list[0].weight;
    for (int i = 1; i < graph->edges; i++) {
        if (graph->edge_list[i].weight > max_weight) {
            max_weight = graph->edge_list[i].weight;
        }
    }

    return max_weight;
}

int get_min_edge_weight(const Graph* graph) {
    if (!graph || graph->edges == 0) {
        return 0;
    }

    int min_weight = graph->edge_list[0].weight;
    for (int i = 1; i < graph->edges; i++) {
        if (graph->edge_list[i].weight < min_weight) {
            min_weight = graph->edge_list[i].weight;
        }
    }

    return min_weight;
}