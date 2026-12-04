#include "aoc.h"

bool isTree(Grid g, int x, int y) {
  return grid_at(g, x, y) == '#';
}

uint64_t countSquares(Grid g, int x, int y) {
  int count = 0;
  for (int factor = MIN(x, y); factor > 0; --factor) {
    int dx = x - factor, dy = y - factor;
    count += //get ready for cursed c tech
          isTree(g, dx, dy) &&
          isTree(g, dx, y) &&
          isTree(g, x, dy) &&
          isTree(g, x, y);
  }

  return count;
}

void findOrth(Matrix vec, Matrix out) {
  float new[2] = { -vec.data[1], vec.data[0] };
  mat_set_row(out, 0, new);
}

int preprocess(Grid g, int out[][2]) {
  int a = 0;
  for(int i = 0; i < g.w; ++i) {
    for (int j = 0; j < g.h; ++j) {
      if (isTree(g, i, j)) {
        out[a][0] = i;
        out[a][1] = j;
        ++a;
      }
    }
  }

  return a;
}

int checkRotated(Grid g, Arena *arena, int a[], int b[]) {
  float tmp[2] = { (float)b[0] - a[0], (float)b[1] - a[1] };
  Matrix v1 = vec_from_arr(arena, tmp, 2);
  Matrix orth = mat_alloc(arena, 1, 2);
  findOrth(v1, orth);
  int count = 0;

  int x1 = a[0] - (int)mat_at(orth, 0, 0), y1 = a[1] - (int)mat_at(orth, 0, 1);
  int x2 = b[0] - (int)mat_at(orth, 0, 0), y2 = b[1] - (int)mat_at(orth, 0, 1);
  //time for some warcrimes
  if (!BETWEEN_INCLUSIVE(x1, 0, g.w - 1) || !BETWEEN_INCLUSIVE(x2, 0, g.w - 1) ||
      !BETWEEN_INCLUSIVE(y1, 0, g.h - 1) || !BETWEEN_INCLUSIVE(y2, 0, g.h - 1)) goto nextPart;
  count += isTree(g, x1, y1) && isTree(g, x2, y2);

nextPart:
  x1 = a[0] + (int)mat_at(orth, 0, 0), y1 = a[1] + (int)mat_at(orth, 0, 1);
  x2 = b[0] + (int)mat_at(orth, 0, 0), y2 = b[1] + (int)mat_at(orth, 0, 1);
  if (!BETWEEN_INCLUSIVE(x1, 0, g.w - 1) || !BETWEEN_INCLUSIVE(x2, 0, g.w - 1) ||
      !BETWEEN_INCLUSIVE(y1, 0, g.h - 1) || !BETWEEN_INCLUSIVE(y2, 0, g.h - 1)) return count;
  count += isTree(g, x1, y1) && isTree(g, x2, y2);

  return count;
}

int main(int argc, char **argv) {
  const char *input_path = (argc > 1) ? argv[1] : "inputs/day03.txt";

  String_Builder sb = { 0 };
  if (!read_entire_file(input_path, &sb)) return 1;
  String_View content = sv_from_parts(sb.items, sb.count);

  Arena a = { 0 };
  Grid g = grid_from_sv(&a, content);

  uint64_t answer = 0;
  for (int i = 1; i < g.w; ++i) {
    for (int j = 1; j < g.h; ++j) {
      answer += countSquares(g, i, j);
    }
  }

  printf("answer for part 1: %lu\n", answer);

  //definitely oversized, but it's not too egregious
  int treeLocations[g.w * g.h][2];
  int numTrees = preprocess(g, treeLocations);
  answer = 0;

  for (int i = 0; i < numTrees - 1; ++i) {
    for (int j = i + 1; j < numTrees; ++j) {
      answer += checkRotated(g, &a, treeLocations[i], treeLocations[j]);
    }
  }

  printf("answer for part 2: %lu\n", answer / 4);

  return 0;
}
