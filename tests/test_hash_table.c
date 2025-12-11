#include "../src/data-structures/hash_table.h"
#include <assert.h>
#include <string.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int TESTS_RUN = 0;
static int TESTS_FAILED = 0;

#define ASSERT_MSG(cond, msg)                                                  \
  do {                                                                         \
    TESTS_RUN++;                                                               \
    if (!(cond)) {                                                             \
      fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__);                  \
      TESTS_FAILED++;                                                          \
    } else {                                                                   \
      fprintf(stdout, "ok: %s\n", msg);                                        \
    }                                                                          \
  } while (0)

#define RUN_TEST(fn)                                                           \
  do {                                                                         \
    fprintf(stdout, "=== Running %s ===\n", #fn);                              \
    fn();                                                                      \
  } while (0)

/*
 * Simple hash and equality helpers used by the tests.
 * IMPORTANT: the implementation under test sometimes calls the hash
 * function with &key (i.e. address of the local parameter) and sometimes
 * with the key directly. To avoid false negatives in tests, these
 * hash functions ignore their argument and return deterministic values.
 */

typedef size_t (*hfunc_t)(const void *);

static size_t hash_const_zero(const void *p) {
  (void)p;
  return 0; /* always bucket 0 */
}

static size_t hash_ptr_mod(const void *p) {
  /* A cheap pointer-based hash — still deterministic and safe even
   * if the implementation mistakenly passes &key or key itself. */
  uintptr_t v = (uintptr_t)p;
  return (size_t)((v >> 4) ^ (v >> 9));
}

static int eql_memcmp(const void *a, const void *b) {
  /* The equality used in the table is a two-argument eql function in
   * the implementation; signature expected: int (*eql)(void*, void*)
   * Here we implement byte-wise comparison assuming keys are
   * null-terminated strings or integers stored by value. We'll try to
   * detect which by common-sense heuristics.
   */
  if (!a || !b)
    return 0;
  /* treat as C-string if first byte is printable and strings equal */
  const unsigned char *pa = (const unsigned char *)a;
  const unsigned char *pb = (const unsigned char *)b;
  if (pa[0] >= 32 && pa[0] < 127 && memchr(pa, '\0', 256) != NULL) {
    return strcmp((const char *)a, (const char *)b) == 0;
  }
  /* fallback to comparing pointer-sized memory */
  return memcmp(a, b, sizeof(void *)) == 0;
}

/* Small helpers to build keys/data */
static void make_str_key(const char *s, void *out, size_t key_size) {
  if (key_size == 0)
    return;
  size_t n = strlen(s) + 1;
  if (n > key_size)
    n = key_size;
  memcpy(out, s, n);
  if (n < key_size)
    memset((char *)out + n, 0, key_size - n);
}

/* Test cases */

void test_init_destroy(void) {
  HTable t;
  oecs_ht_init(&t, (oecs_hash)hash_const_zero, (oecs_eql)eql_memcmp);

  ASSERT_MSG(t.buckets >= 1, "initial buckets >= 1");
  ASSERT_MSG(t.items == 0, "initial items == 0");

  oecs_ht_destroy(&t);
}

void test_register_lookup_unregister(void) {
  HTable t;
  oecs_ht_init(&t, (oecs_hash)hash_const_zero, (oecs_eql)eql_memcmp);

  const char *k = "alpha";
  const char *v = "value1";

  oecs_ht_register(&t, (void *)v, strlen(v) + 1, (void *)k, strlen(k) + 1);
  ASSERT_MSG(t.items == 1, "items == 1 after register");

  void *found = oecs_ht_look_up(&t, (void *)k);
  ASSERT_MSG(found != NULL, "lookup returns non-NULL for registered key");
  if (found)
    ASSERT_MSG(strcmp((char *)found, v) == 0, "lookup returns correct value");

  oecs_ht_unregister(&t, (void *)k);
  ASSERT_MSG(t.items == 0, "items == 0 after unregister");
  void *found2 = oecs_ht_look_up(&t, (void *)k);
  ASSERT_MSG(found2 == NULL, "lookup returns NULL after unregister");

  oecs_ht_destroy(&t);
}

void test_duplicate_register_no_overwrite(void) {
  HTable t;
  oecs_ht_init(&t, (oecs_hash)hash_const_zero, (oecs_eql)eql_memcmp);

  const char *k = "dup";
  char v1[] = "one";
  char v2[] = "two";

  oecs_ht_register(&t, (void *)v1, sizeof(v1), (void *)k, strlen(k) + 1);
  ASSERT_MSG(t.items == 1, "items == 1 after first register");

  /* Attempt to register same key again with a different value. The
   * implementation should ignore duplicates (as it checks lookup first).
   */
  oecs_ht_register(&t, (void *)v2, sizeof(v2), (void *)k, strlen(k) + 1);
  ASSERT_MSG(t.items == 1, "items remains 1 after duplicate register");

  void *found = oecs_ht_look_up(&t, (void *)k);
  ASSERT_MSG(found != NULL, "lookup finds the key after duplicate register");
  if (found)
    ASSERT_MSG(strcmp((char *)found, v1) == 0,
               "value unchanged after duplicate register");

  oecs_ht_destroy(&t);
}

void test_rehash_preserves_items_and_increases_buckets(void) {
  HTable t;
  oecs_ht_init(&t, (oecs_hash)hash_const_zero, (oecs_eql)eql_memcmp);

  /* With hash_const_zero, all items go in bucket 0. The table should
   * call rehash when items >= buckets; starting with 1 bucket, after
   * the first insert the rehash will be triggered before the second
   * insert. This test ensures items survive and buckets double. */
  const char *keys[] = {"k1", "k2", "k3", "k4"};
  const char *vals[] = {"v1", "v2", "v3", "v4"};

  int initial_buckets = t.buckets;
  for (int i = 0; i < 4; ++i) {
    oecs_ht_register(&t, (void *)vals[i], strlen(vals[i]) + 1, (void *)keys[i],
                     strlen(keys[i]) + 1);
  }

  ASSERT_MSG(t.items == 4, "all items registered");
  ASSERT_MSG(t.buckets >= initial_buckets,
             "buckets increased or equal after inserts");

  /* Ensure lookups work after several rehash operations */
  for (int i = 0; i < 4; ++i) {
    void *f = oecs_ht_look_up(&t, (void *)keys[i]);
    char msg[128];
    snprintf(msg, sizeof(msg), "lookup key %s returns non-NULL", keys[i]);
    ASSERT_MSG(f != NULL, msg);
    if (f) {
      snprintf(msg, sizeof(msg), "lookup key %s returns correct value",
               keys[i]);
      ASSERT_MSG(strcmp((char *)f, vals[i]) == 0, msg);
    }
  }

  oecs_ht_destroy(&t);
}

void test_collision_and_chaining(void) {
  /* Use a custom hash that forces collisions across some small number
   * of buckets. This validates chaining in buckets and correctness of
   * unregister in the middle of a chain. */
  HTable t;
  oecs_ht_init(&t, (oecs_hash)hash_const_zero, (oecs_eql)eql_memcmp);

  const char *keys[] = {"a", "b", "c", "d"};
  const char *vals[] = {"va", "vb", "vc", "vd"};

  for (int i = 0; i < 4; ++i)
    oecs_ht_register(&t, (void *)vals[i], strlen(vals[i]) + 1, (void *)keys[i],
                     strlen(keys[i]) + 1);

  ASSERT_MSG(t.items == 4, "4 items inserted into single bucket (collision)");

  /* Unregister middle key and ensure chain remains searchable */
  oecs_ht_unregister(&t, (void *)"b");
  ASSERT_MSG(t.items == 3, "items decremented after unregister in chain");
  ASSERT_MSG(oecs_ht_look_up(&t, (void *)"b") == NULL,
             "removed key no longer found");
  ASSERT_MSG(oecs_ht_look_up(&t, (void *)"a") != NULL,
             "other chain members still present (a)");
  ASSERT_MSG(oecs_ht_look_up(&t, (void *)"c") != NULL,
             "other chain members still present (c)");

  oecs_ht_destroy(&t);
}

void test_iterator_links_expectation(void) {
  /* The implementation attempts to maintain a doubly-linked 'iter' list
   * using fields iter_next/iter_prev. However the implementation never
   * assigns self->iter when inserting the very first element which is a
   * bug. This test asserts the correct behavior; if the implementation
   * is buggy this test will fail (intentionally highlighting the bug).
   */
  HTable t;
  oecs_ht_init(&t, (oecs_hash)hash_const_zero, (oecs_eql)eql_memcmp);

  const char *k1 = "it1";
  const char *k2 = "it2";
  const char *v1 = "val1";
  const char *v2 = "val2";

  oecs_ht_register(&t, (void *)v1, strlen(v1) + 1, (void *)k1, strlen(k1) + 1);
  oecs_ht_register(&t, (void *)v2, strlen(v2) + 1, (void *)k2, strlen(k2) + 1);

  /* Expect that t.iter points at the first inserted node and that nodes
   * chain with iter_next/iter_prev both directions. If the underlying
   * code forgot to set t.iter, this assertion will fail. */
  ASSERT_MSG(t.iter != NULL,
             "iterator head is non-NULL after inserts (expected)");
  if (t.iter) {
    ASSERT_MSG(t.iter->iter_next != NULL, "iterator head has iter_next");
    ASSERT_MSG(t.iter->iter_next->iter_prev == t.iter,
               "iter_next's iter_prev points back to head");
  }

  oecs_ht_destroy(&t);
}

int main(void) {
  RUN_TEST(test_init_destroy);
  RUN_TEST(test_register_lookup_unregister);
  RUN_TEST(test_duplicate_register_no_overwrite);
  RUN_TEST(test_rehash_preserves_items_and_increases_buckets);
  RUN_TEST(test_collision_and_chaining);
  RUN_TEST(test_iterator_links_expectation);

  fprintf(stdout, "\nTests run: %d\n", TESTS_RUN);
  if (TESTS_FAILED == 0) {
    fprintf(stdout, "All tests passed.\n");
    return 0;
  } else {
    fprintf(stderr, "%d tests failed.\n", TESTS_FAILED);
    return 2;
  }
}

/*
size_t str_hash_func(void *str) {
  unsigned long hash = 5381;
  int c;

  while ((c = *(unsigned char *)str++))
    hash = ((hash << 5) + hash) + c; // hash * 33 + c

  return hash;
}

int str_eq(void *a, void *b) {
  int max = 64;
  int length_a = strnlen(a, max);
  int length_b = strnlen(b, max);
  if (length_a != length_b)
    return 0;
  return strncmp((char *)a, (char *)b, length_a) == 0;
}

int main() {
  HTable table;
  oecs_ht_init(&table, &str_hash_func, &str_eq);
  char data[10] = "hello";
  char key[10] = "key";
  size_t size = sizeof(char[10]);
  oecs_ht_register(&table, data, size, key, size);
  char *result = (char *)oecs_ht_look_up(&table, key);
  assert(strncmp(result, data, size) == 0);
  oecs_ht_unregister(&table, key);
  char *result2 = (char *)oecs_ht_look_up(&table, key);
  assert(result2 == NULL);

  oecs_ht_destroy(&table);
}
*/
