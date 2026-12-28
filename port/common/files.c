// files.c
// Reads numbers from files

#include "files.h"

bool file_exists(const char *path)
{
    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        return false;
    }
    fclose(file);
    return true;
}

void go_to(FILE *file, int32_t at)
{
    fseek(file, at, SEEK_SET);
}

bool read_all(FILE *file, void *data, int size)
{
    return fread(data, 1, (size_t)size, file) == (size_t)size;
}

bool read_word(FILE *file, int16_t *value)
{
    uint8_t data[2];

    if (!read_all(file, data, 2)) {
        return false;
    }
    *value = (int16_t)(data[0] | data[1] << 8);
    return true;
}

int32_t get_long(const uint8_t *data)
{
    return (int32_t)(data[0] | data[1] << 8 | data[2] << 16 | (uint32_t)data[3] << 24);
}
