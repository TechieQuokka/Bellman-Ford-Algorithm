# Bellman-Ford 알고리즘 구현

음의 가중치를 가진 그래프에서 최단 경로를 찾고 음의 사이클을 탐지하는 Bellman-Ford 알고리즘의 포괄적인 C언어 구현입니다.

## 주요 기능

- **완전한 Bellman-Ford 알고리즘**: 음의 가중치 간선 처리
- **음의 사이클 탐지**: 음의 사이클 식별 및 보고
- **메모리 관리**: 안전한 메모리 할당과 누수 검출
- **파일 I/O 지원**: 간선 리스트 형식으로 그래프 로드
- **성능 분석**: 상세한 알고리즘 통계
- **대화형 CLI**: 사용자 친화적인 명령줄 인터페이스
- **ASCII 전용 코드**: 순수 ASCII 문자 인코딩

## 프로젝트 구조

```
Bellman-Ford-Algorithm/
├── src/                    # 소스 코드
│   ├── main.c             # 메인 프로그램
│   ├── graph.c            # 그래프 자료구조
│   ├── bellman_ford.c     # 핵심 알고리즘
│   ├── memory.c           # 메모리 관리
│   ├── io_utils.c         # 입출력 유틸리티
│   └── cycle_detection.c  # 사이클 탐지
├── include/               # 헤더 파일
│   ├── graph.h
│   ├── bellman_ford.h
│   ├── memory.h
│   ├── io_utils.h
│   └── cycle_detection.h
├── examples/              # 예제 프로그램
│   ├── basic_usage.c
│   ├── file_input.c
│   └── performance_test.c
├── data/                  # 샘플 그래프 파일
│   ├── small_graph.txt
│   ├── negative_cycle.txt
│   └── large_graph.txt
├── docs/                  # 문서
│   ├── bellman_ford_paper.md
│   └── architecture_specification.md
└── Makefile              # 빌드 시스템
```

## 빌드

### 요구사항
- GCC 컴파일러 (C99 표준)
- Make 유틸리티

### 빌드 명령어

```bash
# 메인 프로그램 빌드
make

# 디버그 정보 포함 빌드
make debug

# 최적화된 릴리즈 버전 빌드
make release

# 테스트 빌드 및 실행
make test

# 예제 프로그램 빌드
make examples

# 사용 가능한 모든 타겟 보기
make help
```

## 사용법

### 대화형 모드
```bash
./bellman_ford
```

### 예제 프로그램

#### 기본 사용법
```bash
cd examples
make basic_usage
./basic_usage
```

#### 파일 입력
```bash
cd examples
make file_input
./file_input ../data/small_graph.txt 0
```

#### 성능 테스트
```bash
cd examples
make performance_test
./performance_test
```

## 파일 형식

### 간선 리스트 형식
```
<정점_수> <간선_수>
<시작점> <끝점> <가중치>
<시작점> <끝점> <가중치>
...
```

### 예시
```
4 5
0 1 2
1 2 3
2 3 1
3 1 -8
0 3 4
```

## 알고리즘 특징

### 핵심 알고리즘
- **시간 복잡도**: O(V × E)
- **공간 복잡도**: O(V)
- **처리 가능**: 음의 가중치 간선
- **탐지 기능**: 음의 사이클

### 최적화
- 업데이트가 없을 때 조기 종료
- 성능 향상을 위한 메모리 풀 할당
- 상세한 성능 통계 수집

### 메모리 관리
- 안전한 할당/해제 함수
- 메모리 누수 탐지
- 사용량 통계 추적

## API 참조

### 그래프 연산
```c
Graph* create_graph(int vertices, int initial_edge_capacity);
void destroy_graph(Graph* graph);
bool add_edge(Graph* graph, int src, int dest, int weight);
void print_graph(const Graph* graph);
```

### Bellman-Ford 알고리즘
```c
BellmanFordResult* bellman_ford(const Graph* graph, int source);
void print_distances(const BellmanFordResult* result);
void print_paths(const BellmanFordResult* result);
```

### 사이클 탐지
```c
bool has_negative_cycle(const Graph* graph);
CycleInfo* find_negative_cycle(const Graph* graph, int source);
void print_cycle_info(const CycleInfo* cycle);
```

## 테스트

프로젝트에는 포괄적인 테스트 케이스가 포함되어 있습니다:

- **작은 그래프**: 기본 기능 테스트
- **음의 사이클**: 사이클 탐지 검증
- **큰 그래프**: 성능 평가
- **경계 케이스**: 오류 처리 검증

## 성능

다양한 그래프 크기에서 테스트됨:

| 정점 수 | 간선 수 | 시간 (ms) | 메모리 (KB) |
|---------|---------|-----------|-------------|
| 100     | 500     | 1.2       | 8.5         |
| 1,000   | 5,000   | 58.7      | 125.3       |
| 10,000  | 50,000  | 2,847.3   | 1,562.8     |

## 문서

- **연구 논문**: `docs/bellman_ford_paper.md` - 한글로 작성된 완전한 학술 논문
- **아키텍처**: `docs/architecture_specification.md` - 상세한 시스템 설계

## 기여

1. C99 표준 준수
2. ASCII 전용 문자 인코딩 사용
3. 포괄적인 오류 처리 포함
4. 적절한 문서화 추가
5. 제공된 테스트 케이스로 철저한 테스트

## 라이센스

이 프로젝트는 MIT 라이센스 하에 배포됩니다.

## 작성자

Bellman-Ford 알고리즘 구현
- 언어: C (ASCII 전용)
- 표준: C99
- 빌드 시스템: Make
- 문서: 한국어/영어