// buffer.h
// Bytes in memory that grow as we add to them

#ifndef BUFFER_H
#define BUFFER_H

#include <stddef.h>
#include <stdint.h>

struct buffer {
    uint8_t *data;
    size_t size;
    size_t room;
};

void *get_memory(size_t size);
void add_byte(struct buffer *buffer, int value);
void add_bytes(struct buffer *buffer, const void *data, size_t size);
void add_text(struct buffer *buffer, const char *text);
void add_fill(struct buffer *buffer, int value, uint64_t count);

#endif
