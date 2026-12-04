#ifndef AOC_MATRIX_H_
#define AOC_MATRIX_H_

#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

typedef struct {
    float *data;
    int rows;
    int cols;
} Matrix;

static inline Matrix mat_alloc(Arena *arena, int rows, int cols) {
    assert(rows > 0 && cols > 0 && "Invalid matrix dimensions");
    size_t bytes = (size_t)(rows * cols) * sizeof(float);
    float *data = arena_alloc(arena, bytes);
    memset(data, 0, bytes);
    return (Matrix){ .data = data, .rows = rows, .cols = cols };
}

static inline Matrix mat_clone(Arena *arena, Matrix m) {
    size_t bytes = (size_t)(m.rows * m.cols) * sizeof(float);
    float *copy = arena_alloc(arena, bytes);
    memcpy(copy, m.data, bytes);
    return (Matrix){ .data = copy, .rows = m.rows, .cols = m.cols };
}

static inline bool mat_in_bounds(Matrix m, int r, int c) {
    return r >= 0 && r < m.rows && c >= 0 && c < m.cols;
}

static inline float mat_at(Matrix m, int r, int c) {
    assert(mat_in_bounds(m, r, c) && "Matrix read out of bounds");
    return m.data[r * m.cols + c];
}

static inline void mat_set(Matrix m, int r, int c, float val) {
    assert(mat_in_bounds(m, r, c) && "Matrix write out of bounds");
    m.data[r * m.cols + c] = val;
}

static inline void mat_set_row(Matrix m, int r, const float *row_vals) {
    assert(r >= 0 && r < m.rows && "Matrix row out of bounds");
    assert(row_vals != NULL && "Null row values");
    memcpy(m.data + (r * m.cols), row_vals, (size_t)m.cols * sizeof(float));
}

static inline Matrix mat_add(Arena *arena, Matrix a, Matrix b) {
    assert(a.rows == b.rows && a.cols == b.cols && "Matrix dimension mismatch for addition");
    Matrix out = mat_alloc(arena, a.rows, a.cols);
    int total = a.rows * a.cols;
    for (int i = 0; i < total; ++i) {
        out.data[i] = a.data[i] + b.data[i];
    }
    return out;
}

static inline Matrix mat_sub(Arena *arena, Matrix a, Matrix b) {
    assert(a.rows == b.rows && a.cols == b.cols && "Matrix dimension mismatch for subtraction");
    Matrix out = mat_alloc(arena, a.rows, a.cols);
    int total = a.rows * a.cols;
    for (int i = 0; i < total; ++i) {
        out.data[i] = a.data[i] - b.data[i];
    }
    return out;
}

static inline Matrix mat_scale(Arena *arena, Matrix m, float scalar) {
    Matrix out = mat_alloc(arena, m.rows, m.cols);
    int total = m.rows * m.cols;
    for (int i = 0; i < total; ++i) {
        out.data[i] = m.data[i] * scalar;
    }
    return out;
}

static inline Matrix mat_mul(Arena *arena, Matrix a, Matrix b) {
    assert(a.cols == b.rows && "Matrix dimension mismatch for multiplication");
    Matrix out = mat_alloc(arena, a.rows, b.cols);
    for (int r = 0; r < a.rows; ++r) {
        for (int k = 0; k < a.cols; ++k) {
            float a_val = mat_at(a, r, k);
            for (int c = 0; c < b.cols; ++c) {
                out.data[r * out.cols + c] += a_val * mat_at(b, k, c);
            }
        }
    }
    return out;
}

static inline bool mat_is_vec(Matrix m) {
    return m.rows == 1 || m.cols == 1;
}

static inline Matrix vec_from_arr(Arena *a, float arr[], size_t len) {
    Matrix m = mat_alloc(a, 1, len);
    mat_set_row(m, 0, arr);
    return m;
}

static inline int mat_vec_len(Matrix m) {
    assert(mat_is_vec(m) && "Matrix is not a vector");
    return m.rows > m.cols ? m.rows : m.cols;
}

static inline float mat_dot(Matrix a, Matrix b) {
    assert(mat_is_vec(a) && mat_is_vec(b) && "Dot product requires 1D matrices (vectors)");
    int len = mat_vec_len(a);
    assert(len == mat_vec_len(b) && "Vector length mismatch for dot product");

    float sum = 0.0f;
    for (int i = 0; i < len; ++i) {
        sum += a.data[i] * b.data[i];
    }
    return sum;
}

static inline Matrix mat_cross(Arena *arena, Matrix a, Matrix b) {
    assert(mat_is_vec(a) && mat_is_vec(b) && "Cross product requires 1D matrices (vectors)");
    assert(mat_vec_len(a) == 3 && mat_vec_len(b) == 3 && "Cross product requires 3D vectors");

    Matrix out = mat_alloc(arena, a.rows, a.cols);
    out.data[0] = a.data[1] * b.data[2] - a.data[2] * b.data[1];
    out.data[1] = a.data[2] * b.data[0] - a.data[0] * b.data[2];
    out.data[2] = a.data[0] * b.data[1] - a.data[1] * b.data[0];
    return out;
}

#endif // AOC_MATRIX_H_
