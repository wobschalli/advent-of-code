#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#define NOT_REBUILD_URSELF(binary_path, source_path) "clang" "-o", binary_path, source_path
#include "aocstd/nob.h"

#define FLAG_IMPLEMENTATION
#include "aocstd/flag.h"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    char **year   = flag_str("year", "2026", "year of code to compile");
    char **day    = flag_str("day", "01", "day to build and run");
    bool *debug   = flag_bool("debug", false, "compile with ASn/BSan and debug symbols");
    bool *sample  = flag_bool("sample", false, "pass sample input instead of real input");
    bool *help    = flag_bool("help", false, "print usage");

    if (!flag_parse(argc, argv)) {
      flag_print_error(stderr);
      return 1;
    }
    if (*help) {
      flag_print_options(stderr);
      return 0;
    }

    if (!mkdir_if_not_exists("build")) return 1;

    const char *src_path = temp_sprintf("%s/day%s.c", *year, *day);
    const char *bin_path = temp_sprintf("build/%s_day%s", *year, *day);
    const char *in_path  = *sample
        ? temp_sprintf("%s/inputs/day%s_sample.txt", *year, *day) : temp_sprintf("%s/inputs/day%s.txt", *year, *day);

    Cmd cmd = {0};
    cmd_append(&cmd, "clang", "-Wall", "-Wextra", "-std=gnu17", "-Iaocstd", "-Wno-unused-function");
    if (*debug) cmd_append(&cmd, "-g", "-O0", "-fsanitize=address,undefined");
    else cmd_append(&cmd, "-O3", "-march=native");
    cmd_append(&cmd, "-o", bin_path, src_path);
    if (!cmd_run_sync_and_reset(&cmd)) return 1;

    cmd_append(&cmd, bin_path, in_path);
    if (!cmd_run_sync_and_reset(&cmd)) return 1;

    return 0;
}

