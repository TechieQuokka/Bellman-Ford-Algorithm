#ifndef IO_UTILS_H
#define IO_UTILS_H

#include "graph.h"
#include "bellman_ford.h"
#include <stdio.h>

typedef enum {
    FORMAT_ADJACENCY_LIST,
    FORMAT_EDGE_LIST,
    FORMAT_MATRIX,
    FORMAT_CUSTOM
} GraphFileFormat;

typedef enum {
    IO_SUCCESS,
    IO_ERROR_FILE_NOT_FOUND,
    IO_ERROR_INVALID_FORMAT,
    IO_ERROR_MEMORY_ALLOCATION,
    IO_ERROR_INVALID_INPUT,
    IO_ERROR_WRITE_FAILED
} IOError;

Graph* read_graph_from_file(const char* filename, GraphFileFormat format);
Graph* read_graph_from_stdin(void);
bool load_graph_adjacency_list(const char* filename, Graph** graph);
bool load_graph_edge_list(const char* filename, Graph** graph);
bool write_graph_to_file(const Graph* graph, const char* filename, GraphFileFormat format);
bool write_result_to_file(const BellmanFordResult* result, const char* filename);
void print_result_summary(const BellmanFordResult* result);
void print_result_detailed(const BellmanFordResult* result);
bool validate_input_file(const char* filename);
bool validate_vertex_range(int vertex, int max_vertices);
bool validate_edge_input(int src, int dest, int weight, int max_vertices);
int get_user_choice(const char* prompt, int min_choice, int max_choice);
int get_vertex_input(const char* prompt, int max_vertices);
bool confirm_action(const char* message);
const char* io_error_to_string(IOError error);
void print_io_error(IOError error, const char* context);

#endif