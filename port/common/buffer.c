// buffer.c
// Bytes in memory that grow as we add to them

#include "buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 0x10000000 // 256 MB, only a damaged file could need more

static void out_of_memory(void)
{
    printf("\nNot Enough Memory\n\n");
    exit(1);
}

// Gets memory that starts out as zeros
void *get_memory(size_t size)
{
    void *memory = calloc(1, size != 0 ? size : 1);

    if (memory == NULL) {
        out_of_memory();
    }
    return memory;
}

// Makes room for more bytes at the end
static uint8_t *grow(struct buffer *buffer, uint64_t count)
{
    uint8_t *end;

    if (count > MAX_BUFFER - buffer->size) {
        out_of_memory();
    }
    if (buffer->size + count > buffer->room) {
        size_t room = (size_t)(buffer->size + count) * 2 + 256;
        uint8_t *data = realloc(buffer->data, room);

        if (data == NULL) {
            out_of_memory();
        }
        buffer->data = data;
        buffer->room = room;
    }
    end = buffer->data + buffer->size;
    buffer->size += (size_t)count;
    return end;
}

void add_byte(struct buffer *buffer, int value)
{
    *grow(buffer, 1) = (uint8_t)value;
}

void add_bytes(struct buffer *buffer, const void *data, size_t size)
{
    if (size != 0) {
        memcpy(grow(buffer, size), data, size);
    }
}

void add_text(struct buffer *buffer, const char *text)
{
    add_bytes(buffer, text, strlen(text));
}

// Adds the same byte many times
void add_fill(struct buffer *buffer, int value, uint64_t count)
{
    if (count != 0) {
        memset(grow(buffer, count), value, (size_t)count);
    }
}
