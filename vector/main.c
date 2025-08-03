#include <stdio.h>
#include "vector.h"

int main() {
    Vector vec;
    vector_init(&vec, sizeof(int));

    printf("Pushing 5 values:\n");
    for (int i = 0; i < 5; i++) {
        vector_push_back(&vec, &i);
        printf("vec[%zu] = %d\n", vec.size - 1, VECTOR_GET(vec, int, vec.size - 1));
    }

    printf("\nInserting 999 at index 0:\n");
    int val1 = 999;
    vector_insert(&vec, 0, &val1);

    printf("Inserting 777 at index 3:\n");
    int val2 = 777;
    vector_insert(&vec, 3, &val2);

    printf("Inserting 555 at the end:\n");
    int val3 = 555;
    vector_insert(&vec, vec.size, &val3);

    printf("\nVector after inserts:\n");
    for (size_t i = 0; i < vec.size; i++) {
        printf("vec[%zu] = %d\n", i, VECTOR_GET(vec, int, i));
    }

    printf("\nDeleting index 2 (value = %d):\n", VECTOR_GET(vec, int, 2));
    vector_delete(&vec, 2);

    printf("Vector after delete:\n");
    for (size_t i = 0; i < vec.size; i++) {
        printf("vec[%zu] = %d\n", i, VECTOR_GET(vec, int, i));
    }

    printf("\nPopping all values:\n");
    while (vec.size > 0) {
        int popped;
        vector_pop_back(&vec, &popped);
        printf("popped %d\n", popped);
    }

    vector_free(&vec);
    return 0;
}
