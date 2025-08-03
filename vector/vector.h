#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct {
    void *data;
    size_t size;
    size_t capacity;
    size_t elem_size;
} Vector;

void vector_init(Vector *vec, size_t elem_size);
void vector_push_back(Vector *vec, void *value);
void vector_pop_back(Vector *vec, void *out);
void vector_insert(Vector *vec, size_t index, void *value);
void vector_delete(Vector *vec, size_t index);
void vector_free(Vector *vec);


#define VECTOR_GET(vec, type, index) \
    (*(type *)((char *)(vec).data + (index) * (vec.elem_size)))
#endif