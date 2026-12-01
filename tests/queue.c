#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_CONTAINERS_IMPLEMENTATION
#include "../stb_containers.h"

#define TEST_QUEUE(type, values, count)                                        \
  do {                                                                         \
    sc_queue_t q;                                                              \
    sc_queue_init(&q, sizeof(type));                                           \
                                                                               \
    printf("Testing queue with %s...\n", #type);                               \
                                                                               \
    /* Enqueue all elements */                                                 \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem = values[i];                                                   \
      sc_queue_enque(&q, &elem);                                               \
    }                                                                          \
                                                                               \
    /* Test front without removing */                                          \
    type front;                                                                \
    sc_queue_front(&q, &front);                                                \
    assert(front == values[0]);                                                \
                                                                               \
    /* Verify FIFO ordering */                                                 \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem;                                                               \
      sc_queue_deque(&q, &elem);                                               \
      assert(elem == values[i]);                                               \
    }                                                                          \
                                                                               \
    printf("  PASS: FIFO ordering and front\n");                               \
                                                                               \
    /* Refill and test front after dequeue */                                  \
    for (size_t i = 0; i < count; i++) {                                       \
      type elem = values[i];                                                   \
      sc_queue_enque(&q, &elem);                                               \
    }                                                                          \
                                                                               \
    type elem;                                                                 \
    sc_queue_deque(&q, &elem);                                                 \
    sc_queue_front(&q, &front);                                                \
    assert(front == values[1]);                                                \
                                                                               \
    printf("  PASS: front after dequeue\n");                                   \
                                                                               \
    sc_queue_destroy(&q);                                                      \
    printf("  PASS: destroy\n\n");                                             \
  } while (0)

int main(void) {
  int int_values[] = {10, 20, 30, 40, 50};
  float float_values[] = {1.5f, 2.5f, 3.5f, 4.5f};
  double double_values[] = {1.1, 2.2, 3.3};

  TEST_QUEUE(int, int_values, 5);
  TEST_QUEUE(float, float_values, 4);
  TEST_QUEUE(double, double_values, 3);

  puts("All queue tests passed!");

  return EXIT_SUCCESS;
}
