#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define STB_CONTAINERS_IMPLEMENTATION
#include "../stb_containers.h"

#define TEST_VECTOR(type, values, count)                                       \
  do {                                                                         \
    sc_vector_t vec;                                                           \
    sc_vector_init(&vec, sizeof(type));                                        \
                                                                               \
    printf("Testing vector with %s...\n", #type);                              \
                                                                               \
    /* Test push_back */                                                       \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem = values[i];                                                   \
      sc_vector_push_back(&vec, &elem);                                        \
    }                                                                          \
                                                                               \
    /* Test get and verify insertion order */                                  \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem;                                                               \
      sc_vector_get(&vec, &elem, i);                                           \
      assert(elem == values[i]);                                               \
    }                                                                          \
    printf("  PASS: push_back and get\n");                                     \
                                                                               \
    /* Test set */                                                             \
    type replacement = values[0] + 1;                                          \
    sc_vector_set(&vec, &replacement, 0);                                      \
                                                                               \
    type elem;                                                                 \
    sc_vector_get(&vec, &elem, 0);                                             \
    assert(elem == replacement);                                               \
    printf("  PASS: set\n");                                                   \
                                                                               \
    /* Verify other elements remain unchanged */                               \
    for (size_t i = 1; i < count; i++) {                                       \
      sc_vector_get(&vec, &elem, i);                                           \
      assert(elem == values[i]);                                               \
    }                                                                          \
    printf("  PASS: set preserves other elements\n");                          \
                                                                               \
    /* Test pop_back */                                                        \
    for (size_t i = count; i > 0; i--) {                                       \
      sc_vector_pop_back(&vec, &elem);                                         \
      if (i == 1)                                                              \
        assert(elem == replacement);                                           \
      else                                                                     \
        assert(elem == values[i - 1]);                                         \
    }                                                                          \
    printf("  PASS: pop_back and LIFO ordering\n");                            \
                                                                               \
    /* Refill and test random access */                                        \
    for (size_t i = 0; i < count; i++) {                                       \
      type val = values[i];                                                    \
      sc_vector_push_back(&vec, &val);                                         \
    }                                                                          \
                                                                               \
    sc_vector_set(&vec, &replacement, count - 1);                              \
    sc_vector_get(&vec, &elem, count - 1);                                     \
    assert(elem == replacement);                                               \
    printf("  PASS: random access after refill\n");                            \
                                                                               \
    sc_vector_destroy(&vec);                                                   \
    printf("  PASS: destroy\n\n");                                             \
  } while (0)

int main(void) {
  int int_values[] = {10, 20, 30, 40, 50};
  float float_values[] = {1.5f, 2.5f, 3.5f, 4.5f};
  double double_values[] = {1.1, 2.2, 3.3};

  TEST_VECTOR(int, int_values, 5);
  TEST_VECTOR(float, float_values, 4);
  TEST_VECTOR(double, double_values, 3);

  puts("All vector tests passed!");

  return EXIT_SUCCESS;
}
