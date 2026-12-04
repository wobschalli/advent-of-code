#define _GNU_SOURCE
#ifndef AOC_H_
#define AOC_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <assert.h>

#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "nob.h"

#define ARENA_IMPLEMENTATION
#include "arena.h"

#define HT_IMPLEMENTATION
#include "ht.h"

#define FLAG_IMPLEMENTATION
#include "flag.h"

#define GLOB_IMPLEMENTATION
#include "glob.h"

#define HEAP_IMPLEMENTATION
#include "heap.h"

#define GRID_IMPLEMENTATION
#include "grid.h"

#define MATRIX_IMPLEMENTATION
#include "matrix.h"

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define EPSILON 0.00001f
#define F_COMPARE(a, b) (fabsf((float)(a) - (float)(b)) < EPSILON)
#define BETWEEN(a, b, c) (((a) > (b)) && ((a) < (c)))
#define BETWEEN_INCLUSIVE(a, b, c) (((a) >= (b)) && ((a) <= (c)))

static inline void sb_gsub(String_Builder *sb, char pattern, char replacement) {
  if (pattern == replacement) return;

  size_t writeIndex = 0;
  for (size_t i = 0; i < sb->count; ++i) {
    if (sb->items[i] == pattern) {
      if (replacement != '\0') {
        sb->items[writeIndex++] = replacement;
      }
    } else {
        sb->items[writeIndex++] = sb->items[i];
    }
  }

  sb->count = writeIndex;
}

#endif // AOC_H_

