#include "aoc.h"

typedef Ht(char, int) Hash;

typedef struct {
  char key;
  int value;
} Entry;

Hash createHash() {
  Hash ht = { 0 };
  static const Entry pathEntries[] = {
    { 'r', 0 },
    { 'o', 1 },
    { 'y', 2 },
    { 'g', 3 },
    { 'b', 4 },
    { 'v', 5 },
  };
  for(size_t i = 0; i < 6; ++i) {
    *ht_put(&ht, pathEntries[i].key) = pathEntries[i].value;
  }

  return ht;
}

int calculateDistance(Hash* h, char cur, char next) {
  int c = *ht_find(h, cur);
  int n = *ht_find(h, next);
  return c < n ? n - c : n + 6 - c;
}

/*
 * get current character, find index of order
 * find number of characters left; best option is always the same char
 * if not, go previous until next found char
 * if full cycle then return { '\0', 0 }
 */
Entry nextCharInSeq(Hash *h, Hash *freq, char cur) {
  static const char order[] = { 'r', 'o', 'y', 'g', 'b', 'v' };
  int index = *ht_find(h, cur);
  Entry result = { '\0', 0 };

  //cycle through every letter
  for (int i = 0; i < 6; ++i) {
    short j = index - i;
    if (j < 0) j += 6; //stop underflow

    int *numLeft = ht_find(freq, order[j]);
    if (numLeft && *numLeft > 0) {
      result = (Entry){ order[j], calculateDistance(h, cur, order[j]) };
      *numLeft -= 1;
      break;
    }
  }

  return result;
}

int main(int argc, char **argv) {
  const char *input_path = (argc > 1) ? argv[1] : "inputs/day02.txt";

  String_Builder sb = { 0 };
  if (!read_entire_file(input_path, &sb)) return 1;
  String_View instr = sv_trim(sv_from_parts(sb.items, sb.count));

  Arena arena = { 0 };

  Hash path = createHash();

  char cur = 'r';
  char next;
  uint64_t answer = 0;
  for (size_t i = 0; i < instr.count; ++i) {
    next  = instr.data[i];
    answer += (uint64_t)calculateDistance(&path, cur, next);
    cur = next;
  }
  printf("part 1 answer: %lu\n", answer);

  arena_reset(&arena);

  Hash freq = { 0 };
  for (size_t i = 0; i < instr.count; ++i) {
    *ht_find_or_put(&freq, instr.data[i]) += 1;
  }

  answer = 0;
  Entry nextChar = { 'r', 0 };

  do {
    nextChar = nextCharInSeq(&path, &freq, nextChar.key);
    answer += nextChar.value;
  } while (nextChar.key != '\0');

  printf("part 2 answer: %lu\n", answer);

  ht_free(&path);
  ht_free(&freq);
  return 0;
}
