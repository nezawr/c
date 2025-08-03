#include "vector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void vector_init(Vector *vec, size_t elem_size) {
    vec->elem_size = elem_size;
    vec->capacity = 4;
    vec->size = 0;
    vec->data = malloc(elem_size * vec->capacity);
    if (vec->data == NULL) {
        fprintf(stderr, "Failed to allocate memory in vector_init.\n");
        exit(EXIT_FAILURE);
    }
}

void vector_push_back(Vector *vec, void *value) {
    if (vec->size == vec->capacity) {
        size_t new_capacity = vec->capacity * 2;
        void *new_data = realloc(vec->data, vec->elem_size * new_capacity);
        if (new_data == NULL) {
            fprintf(stderr, "Failed to reallocate memory in vector_push_back.\n");
            exit(EXIT_FAILURE);
        }
        vec->data = new_data;
        vec->capacity = new_capacity;
    }
    void *target = (char *)vec->data + vec->size * vec->elem_size;
    memcpy(target, value, vec->elem_size);
    vec->size++;
}

void vector_free(Vector *vec) {
    free(vec->data);
    vec->data = NULL;
    vec->size = 0;
    vec->capacity = 0;
    vec->elem_size = 0;
}

void vector_pop_back(Vector *vec, void *out) {
    if (vec->size == 0) {
        fprintf(stderr, "Error: pop_back called on an empty vector.\n");
        exit(EXIT_FAILURE);
    }

    void *src = (char *)vec->data + (vec->size - 1) * vec->elem_size;
    memcpy(out, src, vec->elem_size);
    vec->size--;
}

void vector_insert(Vector *vec, size_t index, void *value) {
    if (index > vec->size) {
        fprintf(stderr, "Error: index must be between 0 and %zu.\n", vec->size);
        exit(EXIT_FAILURE);
    }

    if (vec->size == vec->capacity) {
        size_t new_capacity = vec->capacity * 2;
        void *new_data = realloc(vec->data, vec->elem_size * new_capacity);
        if (new_data == NULL) {
            fprintf(stderr, "Error: Failed to reallocate memory in vector_insert.\n");
            exit(EXIT_FAILURE);
        }
        vec->data = new_data;
        vec->capacity = new_capacity;
    }

    void *dest = (char *)vec->data + (index + 1) * vec->elem_size;
    void *src  = (char *)vec->data + index * vec->elem_size;
    size_t bytes_to_move = (vec->size - index) * vec->elem_size;

    memmove(dest, src, bytes_to_move);
    memcpy(src, value, vec->elem_size);

    vec->size++;
}

void vector_delete(Vector *vec, size_t index) {
    if (index >= vec->size) {
        fprintf(stderr, "Error: index must be between 0 and %zu.\n", vec->size - 1);
        exit(EXIT_FAILURE);
    }

    void *dest = (char *)vec->data + index * vec->elem_size;
    void *src  = (char *)vec->data + (index + 1) * vec->elem_size;
    size_t bytes_to_move = (vec->size - index - 1) * vec->elem_size;

    memmove(dest, src, bytes_to_move);

    vec->size--;
}

