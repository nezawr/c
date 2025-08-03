# 🧠 Generic Vector in C

A fully dynamic, type-generic array implementation in C — inspired by `std::vector` in C++, but built from scratch using raw pointers, `malloc`, `realloc`, `memcpy`, and `memmove`.

This project demonstrates deep understanding of manual memory management, pointer arithmetic, and generic programming in C.

---

## 📦 Features

- ✅ Dynamic resizing
- ✅ Type-agnostic via `void *` and element size
- ✅ Push (`vector_push_back`)
- ✅ Pop (`vector_pop_back`)
- ✅ Insert at index (`vector_insert`)
- ✅ Delete from index (`vector_delete`)
- ✅ Macro access with `VECTOR_GET(vec, type, index)`
- ✅ Clean initialization and teardown

---

## 🧪 Usage Example

```c
#include "vector.h"

int main() {
    Vector vec;
    vector_init(&vec, sizeof(int));

    int value = 42;
    vector_push_back(&vec, &value);

    int result = VECTOR_GET(vec, int, 0);
    printf("vec[0] = %d\n", result);

    vector_free(&vec);
    return 0;
}
