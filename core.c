#include "core.h"

// ======= Exam Implementation =======
static void ensure_capacity(ExamStore *s, size_t cap) {
    if (s->capacity >= cap) return;
    size_t newcap = s->capacity ? s->capacity : 8;
    while (newcap < cap) newcap *= 2;
    Exam *nd = (Exam*)realloc(s->data, newcap * sizeof(Exam));
    if (!nd) { fprintf(stderr, "OOM in examstore realloc\n"); exit(1); }
    for (size_t i = s->capacity; i < newcap; ++i) {
        nd[i].id = -1;
        nd[i].code[0] = nd[i].name[0] = '\0';
        nd[i].students = 0;
    }
    s->data = nd;
    s->capacity = newcap;
}

void examstore_init(ExamStore *s) {
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

void examstore_free(ExamStore *s) {
    free(s->data);
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
}

int examstore_insert(ExamStore *s, const char *code, const char *name, int students, int id_hint) {
    int id = -1;
    if (id_hint >= 0) {
        ensure_capacity(s, (size_t)id_hint + 1);
        if (s->data[id_hint].id == -1) id = id_hint;
    }
    if (id == -1) {
        for (size_t i = 0; i < s->capacity; ++i)
            if (s->data[i].id == -1) { id = (int)i; break; }
        if (id == -1) {
            ensure_capacity(s, s->capacity + 1);
            id = (int)(s->capacity - 1);
        }
    }

    Exam *e = &s->data[id];
    e->id = id;
    strncpy(e->code, code ? code : "", MAX_CODE_LEN - 1);
    strncpy(e->name, name ? name : "", MAX_NAME_LEN - 1);
    e->students = students;
    s->size++;
    return id;
}

bool examstore_delete(ExamStore *s, int id) {
    if (id < 0 || (size_t)id >= s->capacity) return false;
    if (s->data[id].id == -1) return false;
    s->data[id].id = -1;
    s->data[id].code[0] = s->data[id].name[0] = '\0';
    s->data[id].students = 0;
    if (s->size > 0) s->size--;
    return true;
}

Exam* examstore_get(ExamStore *s, int id) {
    if (id < 0 || (size_t)id >= s->capacity) return NULL;
    return (s->data[id].id == -1) ? NULL : &s->data[id];
}

int examstore_find_by_code(ExamStore *s, const char *code) {
    if (!code) return -1;
    for (size_t i = 0; i < s->capacity; ++i)
        if (s->data[i].id != -1 && strcmp(s->data[i].code, code) == 0)
            return (int)i;
    return -1;
}

bool examstore_update(ExamStore *s, int id, const char *new_code, const char *new_name, int *new_students) {
    Exam *e = examstore_get(s, id);
    if (!e) return false;
    if (new_code) strncpy(e->code, new_code, MAX_CODE_LEN - 1);
    if (new_name) strncpy(e->name, new_name, MAX_NAME_LEN - 1);
    if (new_students) e->students = *new_students;
    return true;
}

// ======= Graph Implementation =======
static AdjNode* make_node(int v, AdjNode* next) {
    AdjNode *n = (AdjNode*)malloc(sizeof(AdjNode));
    if (!n) { fprintf(stderr, "OOM in make_node\n"); exit(1); }
    n->v = v;
    n->next = next;
    return n;
}

void graph_init(Graph *g, size_t n_vertices) {
    g->n = n_vertices;
    g->adj = (AdjNode**)calloc(g->n, sizeof(AdjNode*));
    if (!g->adj) { fprintf(stderr, "OOM in graph_init\n"); exit(1); }
}

void graph_free(Graph *g) {
    for (size_t i = 0; i < g->n; ++i) {
        AdjNode *p = g->adj[i];
        while (p) { AdjNode *q = p->next; free(p); p = q; }
    }
    free(g->adj);
    g->adj = NULL;
    g->n = 0;
}

void graph_ensure(Graph *g, size_t v) {
    if (v < g->n) return;
    size_t old = g->n, newn = g->n;
    while (newn <= v) newn *= 2;
    g->adj = (AdjNode**)realloc(g->adj, newn * sizeof(AdjNode*));
    for (size_t i = old; i < newn; ++i) g->adj[i] = NULL;
    g->n = newn;
}

static int has_edge(const Graph *g, int u, int v) {
    for (AdjNode *p = g->adj[u]; p; p = p->next)
        if (p->v == v) return 1;
    return 0;
}

void graph_add_edge(Graph *g, int u, int v) {
    if (u == v) return;
    graph_ensure(g, (u > v ? u : v));
    if (!has_edge(g, u, v)) g->adj[u] = make_node(v, g->adj[u]);
    if (!has_edge(g, v, u)) g->adj[v] = make_node(u, g->adj[v]);
}

void graph_remove_vertex(Graph *g, int v) {
    if ((size_t)v >= g->n) return;
    for (size_t u = 0; u < g->n; ++u) {
        if ((int)u == v) continue;
        AdjNode **pp = &g->adj[u];
        while (*pp) {
            if ((*pp)->v == v) {
                AdjNode *dead = *pp;
                *pp = (*pp)->next;
                free(dead);
            } else pp = &((*pp)->next);
        }
    }
    AdjNode *p = g->adj[v];
    while (p) { AdjNode *q = p->next; free(p); p = q; }
    g->adj[v] = NULL;
}

void graph_print(const Graph *g) {
    for (size_t u = 0; u < g->n; ++u) {
        printf("%zu:", u);
        for (AdjNode *p = g->adj[u]; p; p = p->next)
            printf(" %d", p->v);
        printf("\n");
    }
}

// ======= Queue Implementation =======
void q_init(RequestQueue *q) { q->head = q->tail = q->count = 0; }

bool q_is_empty(const RequestQueue *q) { return q->count == 0; }

bool q_enqueue(RequestQueue *q, Request r) {
    if (q->count == Q_CAP) return false;
    q->data[q->tail] = r;
    q->tail = (q->tail + 1) % Q_CAP;
    q->count++;
    return true;
}

bool q_dequeue(RequestQueue *q, Request *out) {
    if (q->count == 0) return false;
    if (out) *out = q->data[q->head];
    q->head = (q->head + 1) % Q_CAP;
    q->count--;
    return true;
}

// ======= Scheduler Implementation =======
static int degree_of(const Graph *g, int u) {
    int d = 0;
    if ((size_t)u >= g->n) return 0;
    for (AdjNode *p = g->adj[u]; p; p = p->next)
        d++;
    return d;
}

int schedule_greedy(const ExamStore *store, const Graph *g, int *colors_out) {
    int max_id = (int)g->n - 1;
    for (int i = 0; i <= max_id; ++i) colors_out[i] = -1;

    int *ids = (int*)malloc((max_id + 1) * sizeof(int));
    int n_ids = 0;
    for (int i = 0; i <= max_id; ++i)
        if ((size_t)i < store->capacity && store->data[i].id != -1)
            ids[n_ids++] = i;

    if (n_ids == 0) { free(ids); return 0; }

    for (int i = 0; i < n_ids - 1; ++i)
        for (int j = i + 1; j < n_ids; ++j)
            if (degree_of(g, ids[i]) < degree_of(g, ids[j])) {
                int tmp = ids[i]; ids[i] = ids[j]; ids[j] = tmp;
            }

    int colors_used = 0;
    for (int idx = 0; idx < n_ids; ++idx) {
        int u = ids[idx];
        int used[512] = {0};
        for (AdjNode *p = g->adj[u]; p; p = p->next)
            if (p->v >= 0 && p->v <= max_id && colors_out[p->v] >= 0)
                used[colors_out[p->v]] = 1;

        int c = 0;
        while (c < 512 && used[c]) c++;
        colors_out[u] = c;
        if (c + 1 > colors_used) colors_used = c + 1;
    }

    free(ids);
    return colors_used;
}
