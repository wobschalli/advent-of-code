#ifndef AOC_GRID_H_
#define AOC_GRID_H_

#include <stddef.h>
#include <stdbool.h>
#include <assert.h>

// Requires nob.h (NOB_STRIP_PREFIX) and arena.h to be included before this header

typedef struct {
    int dx, dy;
} Dir;

static const Dir DIRS4[4] = {
    { 0, -1 },
    { 1,  0 },
    { 0,  1 },
    {-1,  0 },
};

static const Dir DIRS8[8] = {
    { 0, -1 }, { 1, -1 }, { 1,  0 }, { 1,  1 },
    { 0,  1 }, {-1,  1 }, {-1,  0 }, {-1, -1 },
};

typedef struct {
    char *cells;
    int w;
    int h;
} Grid;

static inline Grid grid_from_sv(Arena *a, String_View sv) {
    sv = sv_trim(sv);
    int w = 0, h = 0;

    String_View scan = sv;
    while (scan.count > 0) {
        String_View line = sv_trim(sv_chop_by_delim(&scan, '\n'));
        if (line.count == 0) continue;
        if (w == 0) w = (int)line.count;
        assert((int)line.count == w && "Jagged grid rows");
        h++;
    }

    char *cells = arena_alloc(a, (size_t)(w * h));
    int y = 0;
    while (sv.count > 0) {
        String_View line = sv_trim(sv_chop_by_delim(&sv, '\n'));
        if (line.count == 0) continue;
        memcpy(cells + (y * w), line.data, (size_t)w);
        y++;
    }

    return (Grid){ .cells = cells, .w = w, .h = h };
}

static inline Grid grid_clone(Arena *a, Grid g) {
    size_t bytes = (size_t)(g.w * g.h);
    char *copy = arena_alloc(a, bytes);
    memcpy(copy, g.cells, bytes);
    return (Grid){ .cells = copy, .w = g.w, .h = g.h };
}

static inline bool grid_in_bounds(Grid g, int x, int y) {
    return x >= 0 && x < g.w && y >= 0 && y < g.h;
}

static inline char grid_at(Grid g, int x, int y) {
    assert(grid_in_bounds(g, x, y) && "Grid read out of bounds");
    return g.cells[y * g.w + x];
}

static inline void grid_set(Grid g, int x, int y, char val) {
    assert(grid_in_bounds(g, x, y) && "Grid write out of bounds");
    g.cells[y * g.w + x] = val;
}

static inline bool grid_find(Grid g, char target, int *out_x, int *out_y) {
    for (int y = 0; y < g.h; ++y) {
        for (int x = 0; x < g.w; ++x) {
            if (grid_at(g, x, y) == target) {
                if (out_x) *out_x = x;
                if (out_y) *out_y = y;
                return true;
            }
        }
    }
    return false;
}

#endif // AOC_GRID_H_

