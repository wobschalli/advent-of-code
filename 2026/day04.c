#include "aoc.h"

typedef struct {
  String_View *items;
  size_t count;
  size_t capacity;
} LineList;

String_View padString(String_View input, String_View pattern) {
  if (pattern.count == 0) return input;

  size_t b = pattern.count, a = input.count;
  String_View line = input;
  size_t overflow = a % b;

  if (overflow) { //add ? to end if pattern overflows
    size_t padding = b - overflow;
    char *new_cstr = temp_alloc(a + padding);
    for (size_t i = 0; i < a; ++i) new_cstr[i] = input.data[i];
    for (size_t i = 0; i < padding; ++i) new_cstr[a + i] = '?';
    line = sv_from_parts(new_cstr, a + padding);
  }

  return line;
}

bool matchPattern(String_View line, int start, String_Builder *pattern) {
  for (size_t i = 0; i < pattern->count; ++i) {
    size_t lineIndex = start + i;
    if (line.data[lineIndex] == '?' || line.data[lineIndex] == pattern->items[i]) continue;
    if (pattern->items[i] == '?') {
      pattern->items[i] = line.data[lineIndex];
      continue;
    }

    return false;
  }

  return true;
}

uint64_t checkLine(String_View line, String_Builder *pattern) {
  size_t jump = pattern->count;

  for (uint64_t i = 0; i < line.count; i += jump)
    if (!matchPattern(line, i, pattern)) return 0;

  return pattern->count;
}

int main(int argc, char **argv) {
  const char *input_path = (argc > 1) ? argv[1] : "inputs/day02.txt";
  String_Builder sb = { 0 };
  if (!read_entire_file(input_path, &sb)) return 1;
  String_View instr = sv_trim(sv_from_parts(sb.items, sb.count));

  uint64_t answer = 0;
  LineList lines = { 0 };
  String_Builder svBuffer = { 0 };
  bool part2 = false;

  while (instr.count > 0) {
    String_View line = sv_trim(sv_chop_by_delim(&instr, '\n'));
    if (line.count == 0) continue;
    da_append(&lines, line);
  }

patternMatchingStep:
  da_foreach(String_View, str, &lines) {
    for (size_t i = 1; i <= str->count; ++i) {
      svBuffer.count = 0;
      sb_append_buf(&svBuffer, str->data, i);
      String_View padded = padString(*str, sv_from_parts(svBuffer.items, svBuffer.count));
      uint64_t len = checkLine(padded, &svBuffer);
      temp_reset();
      answer += len;
      if (len) {
        break;
      }
    }
  }

  if (part2) goto partTwo;

  printf("part 1 answer: %lu\n", answer);
  answer = 0;

  sb_gsub(&sb, '\n', '\0');
  instr = sv_from_parts(sb.items, sb.count);
  lines.count = 0;
  svBuffer.count = 0;
  part2 = true;

  while (instr.count > 0) {
    String_View line = sv_trim(sv_chop_by_delim(&instr, '\n'));
    if (line.count == 0) continue;
    da_append(&lines, line);
  }
  goto patternMatchingStep;

partTwo:
  printf("part 2 answer: %lu\n", answer);

  sb_free(svBuffer);
  da_free(lines);
  sb_free(sb);
  return 0;
}
