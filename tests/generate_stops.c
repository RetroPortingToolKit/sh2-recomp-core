#include "stops_code.h"

static bool generate(const char *path, const char *name, uint32_t first, uint32_t end, const uint32_t *entries, size_t count,
                     bool resume_points)
{
    uint8_t bytes[2 * WORDS];
    for (unsigned i = 0; i < WORDS; ++i) {
        bytes[2 * i] = (uint8_t)(stops_code[i] >> 8);
        bytes[2 * i + 1] = (uint8_t)stops_code[i];
    }
    const Sh2FunctionImage image = {.base = CODE + first, .bytes = bytes + first, .size = end - first, .entries = entries,
                                    .entry_count = count, .alias_mask = MIRROR, .resume_points = resume_points};
    FILE *out = fopen(path, "w");
    if (!out)
        return false;
    const bool ok = sh2_emit_functions(out, stderr, name, &image);
    return !fclose(out) && ok;
}

int main(int argc, char **argv)
{
    static const uint32_t one[] = {CODE, CODE + 0x32, CODE + COPY};
    static const uint32_t lost[] = {CODE, CODE + 0x32, CODE + COPY, CODE + SLEEP};
    static const uint32_t many[] = {CODE, CODE + 0x02, CODE + 0x0c, CODE + 0x10, CODE + 0x1c, CODE + 0x1e, CODE + 0x22, CODE + 0x28,
                                    CODE + 0x32, CODE + 0x38, CODE + 0x42};
    static const uint32_t first[] = {CODE, CODE + 0x02}, second[] = {CODE + SECOND, CODE + 0x32, CODE + COPY};
    return argc == 6 && generate(argv[1], "stops_one", 0, 2 * WORDS, one, 3, false) &&
           generate(argv[2], "stops_many", 0, 2 * WORDS, many, sizeof(many) / sizeof(*many), false) &&
           generate(argv[3], "stops_first", 0, SECOND, first, 2, false) &&
           generate(argv[4], "stops_second", SECOND, 2 * WORDS, second, 3, false) &&
           generate(argv[5], "stops_lost", 0, 2 * WORDS, lost, 4, true) ? 0 : 1;
}
