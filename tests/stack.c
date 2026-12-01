#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_CONTAINERS_IMPLEMENTATION
#include "../stb_containers.h"

#define TEST_STACK(type, values, count)                                        \
  do {                                                                         \
    sc_stack_t q;                                                              \
    sc_stack_init(&q, sizeof(type));                                           \
                                                                               \
    printf("Testing stack with %s...\n", #type);                               \
                                                                               \
    /* Enstack all elements */                                                 \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem = values[i];                                                   \
      sc_stack_push(&q, &elem);                                                \
    }                                                                          \
                                                                               \
    /* Test top without removing */                                            \
    type top;                                                                  \
    sc_stack_top(&q, &top);                                                    \
    assert(top == values[count - 1]);                                          \
                                                                               \
    /* Verify LIFO ordering */                                                 \
    for (size_t i = 1; i <= count; i++) {                                      \
      type elem;                                                               \
      sc_stack_pop(&q, &elem);                                                 \
      assert(elem == values[count - i]);                                       \
    }                                                                          \
                                                                               \
    printf("  PASS: LIFO ordering and top\n");                                 \
                                                                               \
    /* Refill and test top after destack */                                    \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem = values[i];                                                   \
      sc_stack_push(&q, &elem);                                                \
    }                                                                          \
                                                                               \
    type elem;                                                                 \
    sc_stack_pop(&q, &elem);                                                   \
    sc_stack_top(&q, &top);                                                    \
    assert(top == values[count - 2]);                                          \
                                                                               \
    printf("  PASS: top after destack\n");                                     \
                                                                               \
    sc_stack_destroy(&q);                                                      \
    printf("  PASS: destroy\n\n");                                             \
  } while (0)

int main(void) {
  int int_values[] = {10, 20, 30, 40, 50};
  float float_values[] = {1.5f, 2.5f, 3.5f, 4.5f};
  double double_values[] = {1.1, 2.2, 3.3};

  TEST_STACK(int, int_values, 5);
  TEST_STACK(float, float_values, 4);
  TEST_STACK(double, double_values, 3);

  puts("All stack tests passed!");

  return EXIT_SUCCESS;
}
