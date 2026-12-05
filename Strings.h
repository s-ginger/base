#ifndef STRINGS_H
#define STRINGS_H

#include <stddef.h>
#include <stdint.h>

typedef struct string8
{
    size_t len;
    size_t capacity;
    uint8_t data[];
} string8;

string8 *string8_new(size_t cap);
string8 *string8_new_from_cstr(const char *str);
string8 *string8_new_from_bytes(const void *data, size_t len);

int string8_at(const string8 *str, size_t index, uint8_t *out);

void string8_free(string8 *str);

#endif

#define STRINGS_IMPLEMENTATION

#ifdef STRINGS_IMPLEMENTATION
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

string8 *string8_new(size_t capacity)
{
    if (capacity > SIZE_MAX - sizeof(string8))
        return NULL;

    string8 *str = malloc(sizeof(string8) + capacity);
    if (!str)
        return NULL;

    str->len = 0;
    str->capacity = capacity;

    return str;
}

string8 *string8_from_cstr(const char *str)
{
    if (!str)
        return NULL;

    size_t len = strlen(str);

    string8 *result = string8_new(len);

    if (!result)
        return NULL;

    memcpy(result->data, str, len);

    result->len = len;

    return result;
}

int string8_at(
    const string8 *str,
    size_t index,
    uint8_t *out)
{
    if (!str || !out || index >= str->len)
        return -1;

    *out = str->data[index];

    return 0;
}

void string8_free(string8 *str)
{
    free(str);
}

#endif