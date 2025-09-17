#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

#define MAX_VERTICES 1000
#define MAX_EDGES 10000
#define INFINITY 2147483647

typedef struct Edge {
    int src;
    int dest;
    int weight;
} Edge;

typedef struct Graph {
    int vertices;
    int edges;
    Edge* edge_list;
    int capacity;
} Graph;

Graph* create_graph(int vertices, int initial_edge_capacity);
void destroy_graph(Graph* graph);
bool add_edge(Graph* graph, int src, int dest, int weight);
bool remove_edge(Graph* graph, int src, int dest);
int get_edge_count(const Graph* graph);
bool validate_graph(const Graph* graph);
void print_graph(const Graph* graph);
bool is_vertex_valid(const Graph* graph, int vertex);
bool has_negative_edges(const Graph* graph);
int get_max_edge_weight(const Graph* graph);
int get_min_edge_weight(const Graph* graph);

#endif