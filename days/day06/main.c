#include "aoc.h"
#include <__stddef_unreachable.h>
#include <assert.h>
#include <math.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t u;
    size_t v;
} EdgeKey;

_Static_assert (sizeof (EdgeKey) == 2 * sizeof (size_t));

typedef struct {
    int key;
    size_t value;
} IdEntry;

typedef struct {
    EdgeKey key;
    uint8_t value;
} EdgeEntry;

typedef struct {
    int id;
    size_t *neighbors; // dense indices into Graph.nodes
} Vertex;

typedef struct {
    Vertex *nodes;
    IdEntry *id_to_idx;
    EdgeEntry *edges;
} Graph;

static void
graph_free (Graph *g) {
    for (size_t i = 0; i < arrlenu (g->nodes); i++) {
        arrfree (g->nodes[i].neighbors);
    }
    arrfree (g->nodes);
    hmfree (g->id_to_idx);
    hmfree (g->edges);
}

static size_t
get_or_add_vertex (Graph *g, int id) {
    ptrdiff_t pos = hmgeti (g->id_to_idx, id);
    if (pos >= 0) {
        return g->id_to_idx[pos].value;
    }

    size_t idx = arrlenu (g->nodes);
    Vertex v = { .id = id, .neighbors = nullptr };
    arrput (g->nodes, v);
    hmput (g->id_to_idx, id, idx);
    return idx;
}

static void
graph_add_edge (Graph *g, int u, int v) {
    size_t ui = get_or_add_vertex (g, u);
    size_t vi = get_or_add_vertex (g, v);
    if (ui == vi)
        return;

    EdgeKey key = (ui < vi) ? (EdgeKey){ ui, vi } : (EdgeKey){ vi, ui };
    if (hmgeti (g->edges, key) >= 0)
        return;

    hmput (g->edges, key, 1);
    arrput (g->nodes[ui].neighbors, vi);
    arrput (g->nodes[vi].neighbors, ui);
}

typedef struct {
    u32 key;
    int id;
} entry;

static void
_heapify (entry *arr, size_t n, size_t i) {
    size_t least = i;
    size_t l = 2 * i + 1;
    size_t r = 2 * i + 2;

    if (l < n && arr[l].key < arr[least].key)
        least = l;

    if (r < n && arr[r].key < arr[least].key)
        least = r;

    if (least != i) {
        entry tmp = arr[i];
        arr[i] = arr[least];
        arr[least] = tmp;

        _heapify (arr, n, least);
    }
}

/* static void */
/* heapify (entry *arr, size_t n) { */
/*     for (size_t j = n - n / 2; j < n; ++j) */
/*         _heapify (arr, n, n - j - 1); */
/* } */

static void
heap_push (entry **heap, entry e) {
    entry *h = *heap;
    size_t i = arrlenu (h);
    arrput (h, e);

    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (h[parent].key <= e.key)
            break;
        h[i] = h[parent];
        i = parent;
    }

    h[i] = e;
    *heap = h;
}

static bool
heap_pop (entry **heap, entry *out) {
    entry *h = *heap;
    size_t n = arrlenu (h);
    if (n == 0)
        return false;

    *out = h[0];
    entry last = arrpop (h);
    if (n > 1) {
        h[0] = last;
        _heapify (h, n - 1, 0);
    }

    *heap = h;
    return true;
}

static Graph
get_graph (char const *input, size_t len) {
    char const *const _end = input + len;

    Graph graph = { nullptr, nullptr, nullptr };
    char *end;
    while (input < _end) {
        int u = strtol (input, &end, 10);
        input = end + 1;
        assert (*end == '-');
        for (;;) {
            int v = strtol (input, &end, 10);
            input = end + 1;
            graph_add_edge (&graph, u, v);
            if (*end == '\0' || *end == '\n')
                break;
            assert (*end == ',');
        }
    }

    return graph;
}

typedef struct {
    int id;
    u32 dist;
} IdDist;

static IdDist *
dijkstra (Graph *g, int start_id) {
    ptrdiff_t s_pos = hmgeti (g->id_to_idx, start_id);
    if (s_pos < 0)
        return nullptr;

    size_t n = arrlenu (g->nodes);
    size_t start = g->id_to_idx[s_pos].value;

    u32 *dist = nullptr;
    arrsetlen (dist, n);
    for (size_t i = 0; i < n; i++) {
        dist[i] = UINT32_MAX;
    }

    entry *pq = nullptr;
    IdDist *result = nullptr;
    dist[start] = 0;
    heap_push (&pq, (entry){ 0, start });

    entry cur;
    while (heap_pop (&pq, &cur)) {
        size_t u = (size_t)cur.id;
        if (cur.key != dist[u])
            continue;

        arrput (result, ((IdDist){ g->nodes[u].id, cur.key }));

        size_t *nbs = g->nodes[u].neighbors;
        for (size_t i = 0; i < arrlenu (nbs); i++) {
            size_t v = nbs[i];
            u64 alt = (u64)cur.key + 1;
            if (alt < UINT32_MAX && alt < dist[v]) {
                dist[v] = (u32)alt;
                heap_push (&pq, (entry){ (u32)alt, (int)v });
            }
        }
    }

    arrfree (pq);
    arrfree (dist);
    return result;
}

static int
solve_part1 (Graph *graph) {
    size_t n = arrlenu (graph->nodes);
    size_t side = (size_t)sqrt (n);
    assert (side % 2 == 1 && side * side == n);

    int corner_ids[4];
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        size_t d = arrlenu (graph->nodes[i].neighbors);
        if (d == 2) {
            assert (cnt < 4);
            corner_ids[cnt++] = graph->nodes[i].id;
        }
        else {
            assert (d == 3 || d == 4);
        }
    }
    assert (cnt == 4);

    IdDist *dists = dijkstra (graph, corner_ids[0]);
    int adj_corner_id = -1;
    int *cand_ids = nullptr;
    for (size_t i = 0; i < arrlenu (dists); ++i) {
        if (dists[i].dist != side - 1)
            continue;
        if (adj_corner_id == -1) {
            for (size_t j = 1; j < 4; ++j) {
                if (corner_ids[j] == dists[i].id) {
                    adj_corner_id = corner_ids[j];
                    break;
                }
            }
        }
        arrput (cand_ids, dists[i].id);
    }
    assert (adj_corner_id != -1);
    arrfree (dists);

    dists = dijkstra (graph, adj_corner_id);
    for (size_t i = 0; i < arrlenu (dists); ++i) {
        if (dists[i].dist != side - 1)
            continue;
        for (size_t j = 0; j < arrlenu (cand_ids); ++j) {
            if (dists[i].id == cand_ids[j]) {
                int result = dists[i].id;
                arrfree (dists);
                return result;
            }
        }
    }

    unreachable ();
}

struct pair {
    int x, y;
};

struct pair
solve_part2 (Graph *graph) {
    size_t n = arrlenu (graph->nodes);
    size_t side = (size_t)sqrt ((double)n + 0.5), L = side - 1;
    assert (side % 2 == 1 && side * side == n);

    int corner_ids[4];
    size_t cnt = 0;
    bool has_2026 = false;
    for (size_t i = 0; i < n; ++i) {
        if (graph->nodes[i].id == 2026)
            has_2026 = true;
        size_t d = arrlenu (graph->nodes[i].neighbors);
        if (d == 2) {
            assert (cnt < 4);
            corner_ids[cnt++] = graph->nodes[i].id;
        }
        else {
            assert (d == 3 || d == 4);
        }
    }
    assert (has_2026 && "the graph has no light of id 2026, maybe use the real input?");
    assert (cnt == 4);

    IdDist *dists1 = dijkstra (graph, corner_ids[0]);
    int adj_corner_id = -1;
    int local_coord[3][2] = { 0 };
    int local_coord_2026[2] = { 0 };
    for (size_t i = 0; i < arrlenu (dists1); ++i) {
        for (int j = 0; j < 3; ++j) {
            if (dists1[i].id == j + 1) {
                local_coord[j][0] += dists1[i].dist;
                local_coord[j][1] += dists1[i].dist;
            }
        }
        if (dists1[i].id == 2026) {
            local_coord_2026[0] += dists1[i].dist;
            local_coord_2026[1] += dists1[i].dist;
        }
        if (dists1[i].dist == side - 1 && adj_corner_id == -1) {
            for (size_t j = 1; j < 4; ++j) {
                if (corner_ids[j] == dists1[i].id) {
                    adj_corner_id = corner_ids[j];
                    break;
                }
            }
        }
    }
    assert (adj_corner_id != -1);

    IdDist *dists2 = dijkstra (graph, adj_corner_id);
    for (size_t i = 0; i < arrlenu (dists2); ++i) {
        for (int j = 0; j < 3; ++j) {
            if (dists2[i].id == j + 1) {
                local_coord[j][0] = (local_coord[j][0] - (int)dists2[i].dist + (int)L) / 2;
                local_coord[j][1] = (local_coord[j][1] + (int)dists2[i].dist - (int)L) / 2;
            }
        }
        if (dists2[i].id == 2026) {
            local_coord_2026[0] = (local_coord_2026[0] - (int)dists2[i].dist + (int)L) / 2;
            local_coord_2026[1] = (local_coord_2026[1] + (int)dists2[i].dist - (int)L) / 2;
        }
    }
    arrfree (dists1);
    arrfree (dists2);

    int delta21[2]
        = { local_coord[1][0] - local_coord[0][0], local_coord[1][1] - local_coord[0][1] };
    int delta31[2]
        = { local_coord[2][0] - local_coord[0][0], local_coord[2][1] - local_coord[0][1] };
    int delta41[2]
        = { local_coord_2026[0] - local_coord[0][0], local_coord_2026[1] - local_coord[0][1] };

    int const p1x = 47, p1y = 30;
    for (int sign1 = 1; sign1 >= -1; sign1 -= 2) {
        for (int sign2 = 1; sign2 >= -1; sign2 -= 2) {
            if (sign1 * delta21[0] == 29 - p1x && sign1 * delta21[1] == 59 - p1y
                && sign2 * delta31[0] == 56 - p1x && sign2 * delta31[1] == 35 - p1y) {
                return (struct pair){ p1x + sign1 * delta41[0], p1y + sign2 * delta41[1] };
            }
            if (sign1 * delta21[1] == 59 - p1y && sign1 * delta21[0] == 29 - p1x
                && sign2 * delta31[1] == 35 - p1y && sign2 * delta31[0] == 56 - p1x) {
                return (struct pair){ p1x + sign1 * delta41[1], p1y + sign2 * delta41[0] };
            }
        }
    }

    fprintf (stderr, "error\n");
    exit (1);
}

int
main (int argc, char **argv) {
    char path_buf[256];
    char const *path = aoc_resolve_input_path (argc, argv, path_buf, sizeof (path_buf));
    size_t len = 0;
    char *input = aoc_read_file (path, &len);
    if (input == nullptr) {
        return EXIT_FAILURE;
    }

    Graph graph = get_graph (input, len);

    printf ("Part 1: %d\n", solve_part1 (&graph));
    struct pair a1 = solve_part2 (&graph);
    printf ("Part 2: %d,%d\n", a1.x, a1.y);

    graph_free (&graph);
    free (input);
    return EXIT_SUCCESS;
}
