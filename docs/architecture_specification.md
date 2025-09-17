# Bellman-Ford Algorithm - Architecture Specification

## 1. 시스템 아키텍처 다이어그램

### 1.1 전체 시스템 구조

```
┌─────────────────────────────────────────────────────────────────┐
│                        Main Application                         │
│                           (main.c)                             │
├─────────────────────────────────────────────────────────────────┤
│                      Algorithm Layer                           │
│ ┌─────────────────────────┐ ┌─────────────────────────────────┐ │
│ │     Bellman-Ford        │ │      Cycle Detection            │ │
│ │    Algorithm Module     │ │        Module                   │ │
│ │  (bellman_ford.h/.c)    │ │   (cycle_detection.h/.c)       │ │
│ │                         │ │                                 │ │
│ │ - bellman_ford()        │ │ - detect_negative_cycle()       │ │
│ │ - initialize_distances()│ │ - find_cycle_path()             │ │
│ │ - relax_edge()          │ │                                 │ │
│ └─────────────────────────┘ └─────────────────────────────────┘ │
├─────────────────────────────────────────────────────────────────┤
│                        Data Layer                              │
│ ┌─────────────────────────┐ ┌─────────────────────────────────┐ │
│ │   Graph Structure       │ │      Edge List                  │ │
│ │     Management          │ │     Management                  │ │
│ │     (graph.h/.c)        │ │     (edge.h/.c)                 │ │
│ │                         │ │                                 │ │
│ │ - create_graph()        │ │ - add_edge()                    │ │
│ │ - destroy_graph()       │ │ - validate_edge()               │ │
│ │ - add_vertex()          │ │ - edge_comparator()             │ │
│ │ - print_graph()         │ │                                 │ │
│ └─────────────────────────┘ └─────────────────────────────────┘ │
├─────────────────────────────────────────────────────────────────┤
│                       Utility Layer                            │
│ ┌─────────────────────────┐ ┌─────────────────────────────────┐ │
│ │    Memory Manager       │ │        I/O Utils                │ │
│ │    (memory.h/.c)        │ │       (io_utils.h/.c)           │ │
│ │                         │ │                                 │ │
│ │ - safe_malloc()         │ │ - read_graph_from_file()        │ │
│ │ - safe_free()           │ │ - write_result_to_file()        │ │
│ │ - memory_pool_create()  │ │ - print_result()                │ │
│ │ - memory_pool_destroy() │ │ - input_validation()            │ │
│ └─────────────────────────┘ └─────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────────┘
```

### 1.2 데이터 흐름 다이어그램

```
[입력 파일] → [파일 읽기] → [그래프 생성] → [Bellman-Ford 실행]
     ↓              ↓             ↓               ↓
[사용자 입력] → [입력 검증] → [메모리 할당] → [거리 초기화]
                                              ↓
[결과 출력] ← [메모리 해제] ← [음의 사이클 검사] ← [간선 완화]
```

## 2. 모듈별 인터페이스 명세

### 2.1 Graph Module (graph.h)

```c
#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

// 간선 구조체
typedef struct Edge {
    int src;        // 시작 정점 (0-based index)
    int dest;       // 끝 정점 (0-based index)
    int weight;     // 간선 가중치 (음수 가능)
} Edge;

// 그래프 구조체
typedef struct Graph {
    int vertices;   // 정점 개수
    int edges;      // 간선 개수
    Edge* edge_list; // 간선 배열
    int capacity;   // 간선 배열 용량
} Graph;

// 그래프 생성 및 소멸
Graph* create_graph(int vertices, int initial_edge_capacity);
void destroy_graph(Graph* graph);

// 간선 관리
bool add_edge(Graph* graph, int src, int dest, int weight);
bool remove_edge(Graph* graph, int src, int dest);
int get_edge_count(const Graph* graph);

// 그래프 검증 및 출력
bool validate_graph(const Graph* graph);
void print_graph(const Graph* graph);
bool is_vertex_valid(const Graph* graph, int vertex);

// 그래프 속성
bool has_negative_edges(const Graph* graph);
int get_max_edge_weight(const Graph* graph);
int get_min_edge_weight(const Graph* graph);

#endif // GRAPH_H
```

### 2.2 Bellman-Ford Algorithm Module (bellman_ford.h)

```c
#ifndef BELLMAN_FORD_H
#define BELLMAN_FORD_H

#include "graph.h"
#include <stdbool.h>

// 결과 구조체
typedef struct BellmanFordResult {
    int* distance;      // 각 정점까지의 최단 거리
    int* predecessor;   // 최단 경로에서의 이전 정점
    bool has_negative_cycle; // 음의 사이클 존재 여부
    int source;         // 시작 정점
    int vertices;       // 정점 개수
    bool* reachable;    // 시작점에서 도달 가능한 정점들
} BellmanFordResult;

// 결과 구조체 관리
BellmanFordResult* create_result(int vertices, int source);
void destroy_result(BellmanFordResult* result);

// 메인 알고리즘
BellmanFordResult* bellman_ford(const Graph* graph, int source);
bool bellman_ford_with_early_termination(const Graph* graph, int source,
                                         BellmanFordResult* result);

// 내부 함수들
void initialize_distances(BellmanFordResult* result);
bool relax_edge(const Edge* edge, BellmanFordResult* result);
bool detect_negative_cycle(const Graph* graph, const BellmanFordResult* result);

// 경로 추적
int* get_shortest_path(const BellmanFordResult* result, int destination,
                       int* path_length);
int get_path_cost(const BellmanFordResult* result, int destination);

// 결과 검증 및 출력
bool validate_result(const BellmanFordResult* result);
void print_distances(const BellmanFordResult* result);
void print_paths(const BellmanFordResult* result);

// 성능 분석용
typedef struct AlgorithmStats {
    int iterations;
    int relaxations;
    long execution_time_ms;
    size_t memory_used;
} AlgorithmStats;

BellmanFordResult* bellman_ford_with_stats(const Graph* graph, int source,
                                          AlgorithmStats* stats);

#endif // BELLMAN_FORD_H
```

### 2.3 Memory Management Module (memory.h)

```c
#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdbool.h>

// 메모리 풀 구조체
typedef struct MemoryPool {
    void* memory;
    size_t size;
    size_t used;
    size_t alignment;
} MemoryPool;

// 안전한 메모리 할당/해제
void* safe_malloc(size_t size);
void* safe_calloc(size_t num, size_t size);
void* safe_realloc(void* ptr, size_t new_size);
void safe_free(void** ptr);

// 메모리 풀 관리
MemoryPool* memory_pool_create(size_t size);
void* memory_pool_alloc(MemoryPool* pool, size_t size);
void memory_pool_reset(MemoryPool* pool);
void memory_pool_destroy(MemoryPool* pool);

// 메모리 사용량 추적
typedef struct MemoryStats {
    size_t total_allocated;
    size_t current_used;
    size_t peak_usage;
    int allocation_count;
    int deallocation_count;
} MemoryStats;

void memory_stats_init(void);
MemoryStats memory_stats_get(void);
void memory_stats_reset(void);

// 메모리 디버깅
void memory_leak_check(void);
void memory_dump_usage(void);

#endif // MEMORY_H
```

### 2.4 I/O Utilities Module (io_utils.h)

```c
#ifndef IO_UTILS_H
#define IO_UTILS_H

#include "graph.h"
#include "bellman_ford.h"
#include <stdio.h>

// 파일 형식 열거형
typedef enum {
    FORMAT_ADJACENCY_LIST,
    FORMAT_EDGE_LIST,
    FORMAT_MATRIX,
    FORMAT_CUSTOM
} GraphFileFormat;

// 입력 함수들
Graph* read_graph_from_file(const char* filename, GraphFileFormat format);
Graph* read_graph_from_stdin(void);
bool load_graph_adjacency_list(const char* filename, Graph** graph);
bool load_graph_edge_list(const char* filename, Graph** graph);

// 출력 함수들
bool write_graph_to_file(const Graph* graph, const char* filename,
                        GraphFileFormat format);
bool write_result_to_file(const BellmanFordResult* result, const char* filename);
void print_result_summary(const BellmanFordResult* result);
void print_result_detailed(const BellmanFordResult* result);

// 입력 검증
bool validate_input_file(const char* filename);
bool validate_vertex_range(int vertex, int max_vertices);
bool validate_edge_input(int src, int dest, int weight, int max_vertices);

// 상호작용 함수들
int get_user_choice(const char* prompt, int min_choice, int max_choice);
int get_vertex_input(const char* prompt, int max_vertices);
bool confirm_action(const char* message);

// 오류 처리
typedef enum {
    IO_SUCCESS,
    IO_ERROR_FILE_NOT_FOUND,
    IO_ERROR_INVALID_FORMAT,
    IO_ERROR_MEMORY_ALLOCATION,
    IO_ERROR_INVALID_INPUT,
    IO_ERROR_WRITE_FAILED
} IOError;

const char* io_error_to_string(IOError error);
void print_io_error(IOError error, const char* context);

#endif // IO_UTILS_H
```

### 2.5 Cycle Detection Module (cycle_detection.h)

```c
#ifndef CYCLE_DETECTION_H
#define CYCLE_DETECTION_H

#include "graph.h"
#include "bellman_ford.h"

// 사이클 정보 구조체
typedef struct CycleInfo {
    int* vertices;      // 사이클을 구성하는 정점들
    int* edges;         // 사이클을 구성하는 간선들
    int length;         // 사이클 길이
    int total_weight;   // 사이클의 총 가중치
    bool is_negative;   // 음의 사이클 여부
} CycleInfo;

// 사이클 탐지
bool has_negative_cycle(const Graph* graph);
CycleInfo* find_negative_cycle(const Graph* graph, int source);
CycleInfo* find_any_cycle(const Graph* graph);

// 사이클 분석
bool is_cycle_reachable(const Graph* graph, const CycleInfo* cycle, int source);
int count_negative_cycles(const Graph* graph);
CycleInfo** find_all_negative_cycles(const Graph* graph, int* cycle_count);

// 사이클 정보 관리
CycleInfo* create_cycle_info(int max_length);
void destroy_cycle_info(CycleInfo* cycle);
CycleInfo* copy_cycle_info(const CycleInfo* cycle);

// 사이클 출력 및 검증
void print_cycle_info(const CycleInfo* cycle);
bool validate_cycle(const Graph* graph, const CycleInfo* cycle);
int calculate_cycle_weight(const Graph* graph, const CycleInfo* cycle);

#endif // CYCLE_DETECTION_H
```

## 3. 파일 구조 및 의존성

### 3.1 프로젝트 디렉토리 구조

```
Bellman-Ford-Algorithm/
├── src/                    # 소스 코드
│   ├── main.c             # 메인 프로그램
│   ├── graph.c            # 그래프 구현
│   ├── bellman_ford.c     # 벨만-포드 알고리즘
│   ├── memory.c           # 메모리 관리
│   ├── io_utils.c         # 입출력 유틸리티
│   └── cycle_detection.c  # 사이클 탐지
├── include/               # 헤더 파일
│   ├── graph.h
│   ├── bellman_ford.h
│   ├── memory.h
│   ├── io_utils.h
│   └── cycle_detection.h
├── tests/                 # 테스트 코드
│   ├── test_graph.c
│   ├── test_bellman_ford.c
│   ├── test_memory.c
│   └── test_cycle_detection.c
├── docs/                  # 문서
│   ├── bellman_ford_paper.md
│   ├── architecture_specification.md
│   └── api_reference.md
├── examples/              # 예제 코드
│   ├── basic_usage.c
│   ├── file_input.c
│   └── performance_test.c
├── data/                  # 테스트 데이터
│   ├── small_graph.txt
│   ├── negative_cycle.txt
│   └── large_graph.txt
├── build/                 # 빌드 파일
├── Makefile              # 빌드 스크립트
└── README.md             # 프로젝트 설명
```

### 3.2 모듈 의존성 다이어그램

```
main.c
  ├── graph.h
  ├── bellman_ford.h
  ├── io_utils.h
  └── memory.h

bellman_ford.c
  ├── bellman_ford.h
  ├── graph.h
  ├── memory.h
  └── cycle_detection.h

graph.c
  ├── graph.h
  └── memory.h

cycle_detection.c
  ├── cycle_detection.h
  ├── graph.h
  └── bellman_ford.h

io_utils.c
  ├── io_utils.h
  ├── graph.h
  ├── bellman_ford.h
  └── memory.h

memory.c
  └── memory.h
```

## 4. 빌드 시스템

### 4.1 Makefile 구조

```makefile
# 컴파일러 설정
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
LDFLAGS =

# 디렉토리 설정
SRCDIR = src
INCDIR = include
TESTDIR = tests
BUILDDIR = build

# 소스 파일
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)
TEST_SOURCES = $(wildcard $(TESTDIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TESTDIR)/%.c=$(BUILDDIR)/%.o)

# 타겟 설정
TARGET = bellman_ford
TEST_TARGET = test_suite

# 기본 타겟
all: $(TARGET)

# 프로그램 빌드
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

# 오브젝트 파일 빌드
$(BUILDDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

# 테스트 빌드
test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(filter-out $(BUILDDIR)/main.o, $(OBJECTS)) $(TEST_OBJECTS)
	$(CC) $^ -o $@ $(LDFLAGS)

# 정리
clean:
	rm -rf $(BUILDDIR) $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
```

### 4.2 컴파일 옵션

- **-Wall -Wextra**: 모든 경고 활성화
- **-std=c99**: C99 표준 사용
- **-O2**: 최적화 레벨 2
- **-g**: 디버그 정보 포함

## 5. 성능 고려사항

### 5.1 메모리 최적화

- 동적 메모리 할당 최소화
- 메모리 풀 사용으로 할당/해제 오버헤드 감소
- 구조체 패킹으로 메모리 사용량 최적화

### 5.2 실행 시간 최적화

- 조기 종료 조건 구현
- 캐시 친화적인 데이터 구조 사용
- 불필요한 연산 제거

### 5.3 확장성 고려사항

- 모듈화된 설계로 기능 추가 용이
- 플러그인 아키텍처 지원 가능
- 다양한 그래프 형식 지원