// files.h
// Reads numbers from files

#ifndef FILES_H
#define FILES_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

bool file_exists(const char *path);
bool read_all(FILE *file, void *data, int size);
bool read_word(FILE *file, int16_t *value);
void go_to(FILE *file, int32_t at);
int32_t get_long(const uint8_t *data);

#endif
