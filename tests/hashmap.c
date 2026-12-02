#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_CONTAINERS_IMPLEMENTATION
#include "../stb_containers.h"

size_t generic_hash(const void *key) {
  const unsigned char *bytes = key;
  size_t hash = 5381;

  /* Adapt this to the key size if needed. */
  for (size_t i = 0; i < sizeof(int); i++)
    hash = hash * 33 + bytes[i];

  return hash;
}

#define TEST_HASHMAP(key_type, elem_type, hash_func, keys, values, count)      \
  do {                                                                         \
    sc_hashmap_t map;                                                          \
    sc_hashmap_init(&map, hash_func, sizeof(key_type), sizeof(elem_type));     \
                                                                               \
    printf("Testing hashmap with %s -> %s...\n", #key_type, #elem_type);       \
                                                                               \
    /* Test insertion */                                                       \
    for (size_t i = 0; i < count; i++) {                                       \
      key_type key = keys[i];                                                  \
      elem_type value = values[i];                                             \
      sc_hashmap_write(&map, &key, &value);                                    \
    }                                                                          \
    printf("  PASS: write\n");                                                 \
                                                                               \
    /* Test retrieval */                                                       \
    for (size_t i = 0; i < count; i++) {                                       \
      key_type key = keys[i];                                                  \
      elem_type value;                                                         \
      sc_hashmap_get(&map, &key, &value);                                      \
      assert(value == values[i]);                                              \
    }                                                                          \
    printf("  PASS: get\n");                                                   \
                                                                               \
    /* Test updating existing keys */                                          \
    key_type key = keys[0];                                                    \
    elem_type replacement = values[0] + 1;                                     \
    sc_hashmap_write(&map, &key, &replacement);                                \
                                                                               \
    elem_type value;                                                           \
    sc_hashmap_get(&map, &key, &value);                                        \
    assert(value == replacement);                                              \
    printf("  PASS: update existing key\n");                                   \
                                                                               \
    /* Verify other entries remain unchanged */                                \
    for (size_t i = 1; i < count; i++) {                                       \
      key_type k = keys[i];                                                    \
      sc_hashmap_get(&map, &k, &value);                                        \
      assert(value == values[i]);                                              \
    }                                                                          \
    printf("  PASS: update preserves other entries\n");                        \
                                                                               \
    /* Test resizing */                                                        \
    sc_hashmap_resize(&map, 32);                                               \
                                                                               \
    for (size_t i = 0; i < count; i++) {                                       \
      key_type k = keys[i];                                                    \
      sc_hashmap_get(&map, &k, &value);                                        \
      if (i == 0)                                                              \
        assert(value == replacement);                                          \
      else                                                                     \
        assert(value == values[i]);                                            \
    }                                                                          \
    printf("  PASS: resize preserves entries\n");                              \
                                                                               \
    sc_hashmap_destroy(&map);                                                  \
    printf("  PASS: destroy\n\n");                                             \
  } while (0)

int main(void) {
  int int_keys[] = {1, 2, 3, 4, 5};
  int int_values[] = {10, 20, 30, 40, 50};

  float float_keys[] = {1.5f, 2.5f, 3.5f, 4.5f};
  float float_values[] = {10.5f, 20.5f, 30.5f, 40.5f};

  double double_keys[] = {1.1, 2.2, 3.3};
  double double_values[] = {100.1, 200.2, 300.3};

  char char_keys[] = {'a', 'b', 'c', 'd'};
  long char_values[] = {1000L, 2000L, 3000L, 4000L};

  short short_keys[] = {10, 20, 30};
  unsigned long short_values[] = {100000UL, 200000UL, 300000UL};

  TEST_HASHMAP(int, int, generic_hash, int_keys, int_values, 5);
  TEST_HASHMAP(float, float, generic_hash, float_keys, float_values, 4);
  TEST_HASHMAP(double, double, generic_hash, double_keys, double_values, 3);
  TEST_HASHMAP(char, long, generic_hash, char_keys, char_values, 4);
  TEST_HASHMAP(short, unsigned long, generic_hash, short_keys, short_values, 3);

  puts("All hashmap tests passed!");

  return EXIT_SUCCESS;
}
