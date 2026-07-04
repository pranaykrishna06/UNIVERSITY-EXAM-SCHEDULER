#ifndef CORE_H
#define CORE_H

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ======= Exam Module =======
#ifndef EXAM_H
#define EXAM_H

#define MAX_CODE_LEN 32
#define MAX_NAME_LEN 64

typedef struct {
    int id;
    char code[MAX_CODE_LEN];
    char name[MAX_NAME_LEN];
    int students;
} Exam;

typedef struct {
    Exam *data;
    size_t size;
    size_t capacity;
} ExamStore;

void examstore_init(ExamStore *s);
void examstore_free(ExamStore *s);
int examstore_insert(ExamStore *s, const char *code, const char *name, int students, int id_hint);
bool examstore_delete(ExamStore *s, int id);
Exam* examstore_get(ExamStore *s, int id);
int examstore_find_by_code(ExamStore *s, const char *code);
bool examstore_update(ExamStore *s, int id, const char *new_code, const char *new_name, int *new_students);

#endif // EXAM_H

// ======= Graph Module =======
#ifndef GRAPH_H
#define GRAPH_H

typedef struct AdjNode {
    int v;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    AdjNode **adj;
    size_t n;
} Graph;

void graph_init(Graph *g, size_t n_vertices);
void graph_free(Graph *g);
void graph_ensure(Graph *g, size_t v);
void graph_add_edge(Graph *g, int u, int v);
void graph_remove_vertex(Graph *g, int v);
void graph_print(const Graph *g);

#endif // GRAPH_H

// ======= Queue Module =======
#ifndef QUEUE_H
#define QUEUE_H

typedef enum { REQ_INSERT, REQ_UPDATE, REQ_DELETE } ReqType;

typedef struct {
    ReqType type;
    int id;
    char code[32];
    char name[64];
    int students;
    int has_students;
} Request;

#define Q_CAP 256

typedef struct {
    Request data[Q_CAP];
    int head, tail, count;
} RequestQueue;

void q_init(RequestQueue *q);
bool q_is_empty(const RequestQueue *q);
bool q_enqueue(RequestQueue *q, Request r);
bool q_dequeue(RequestQueue *q, Request *out);

#endif // QUEUE_H

// ======= Scheduler Module =======
#ifndef SCHEDULER_H
#define SCHEDULER_H

int schedule_greedy(const ExamStore *store, const Graph *g, int *colors_out);

#endif // SCHEDULER_H

#endif // CORE_H
