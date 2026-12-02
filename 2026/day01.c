#include "aoc.h"

typedef struct {
  int64_t *items;
  size_t count;
  size_t capacity;
} IntList;

typedef struct {
  String_View *items;
  size_t count;
  size_t capacity;
} LineList;

int main(int argc, char **argv) {
  const char *input_path = (argc > 1) ? argv[1] : "inputs/day01.txt";

  String_Builder sb = { 0 };
  if (!read_entire_file(input_path, &sb)) return 1;
  String_View content = sv_from_parts(sb.items, sb.count);

  Arena arena = { 0 };

  LineList lines = { 0 };
  IntList nums = { 0 };

  while (content.count > 0) {
    String_View line = sv_trim(sv_chop_by_delim(&content, '\n'));
    if (line.count == 0) continue;

    da_append(&lines, line);

    char *cstr = arena_sprintf(&arena, SV_Fmt, SV_Arg(line));
    da_append(&nums, strtoll(cstr, NULL, 10));
  }

  Ht(int64_t, int) freq = { 0 };
  da_foreach(int64_t, n, &nums) {
    *ht_find_or_put(&freq, *n) += 1;
  }

  Heap max_heap = { .type = MAX };
  ht_foreach(count_ptr, &freq) {
    heap_push(&max_heap, *count_ptr, ht_key(&freq, count_ptr));
  }

  uint64_t answer = 1;
  IntList answer_list = { 0 };
  for (short i = 0; i < 3; ++i) {
    if (!heap_empty(&max_heap)) {
      HeapNode largest = heap_pop(&max_heap);

      da_append(&answer_list, largest.state);
      answer *= largest.state;
    }
  }

  printf("top 3 ids: ");
  da_foreach(long, n, &answer_list) {
    printf("%ld ", *n);
  }
  printf("\npart 1 answer: %lu\n", answer);

  arena_reset(&arena);

  //part 2
  Heap min_heap = { 0 };
  ht_foreach(count_ptr, &freq) {
    heap_push(&min_heap, *count_ptr, ht_key(&freq, count_ptr));
  }

  answer = 1;
  answer_list = (IntList){ 0 };
  for (short i = 0; i < 3; ++i) {
    if (!heap_empty(&min_heap)) {
      HeapNode largest = heap_pop(&min_heap);

      da_append(&answer_list, largest.state);
      answer *= largest.state;
    }
  }

  printf("bottom 3 ids: ");
  da_foreach(long, n, &answer_list) {
    printf("%ld ", *n);
  }
  printf("\npart 2 answer: %lu\n,", answer);

  return 0;
}
