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

#endif // AOC_H_

