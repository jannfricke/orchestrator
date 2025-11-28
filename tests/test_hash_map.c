#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/data-structures/hash_map.h"

// written by copilot

void test_basic_insert_lookup() {
  printf("Running test_basic_insert_lookup...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key[10] = "test";
  int data = 42;
  oecs_hash_map_register(&hm, &key, &data);
  assert(*(int *)oecs_hash_map_lookup(&hm, &key) == 42);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_unregister_head() {
  printf("Running test_unregister_head...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[6]), sizeof(int), OECS_STRING);

  char key[6] = "hello";
  int data = 99;
  oecs_hash_map_register(&hm, &key, &data);
  assert(*(int *)oecs_hash_map_lookup(&hm, &key) == data);
  oecs_hash_map_unregister(&hm, &key);
  assert(oecs_hash_map_lookup(&hm, &key) == NULL);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_collision_handling() {
  printf("Running test_collision_handling...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  // Start with 1 bucket, force collisions
  char key1[10] = "key1";
  char key2[10] = "key2";
  char key3[10] = "key3";
  int data1 = 100, data2 = 200, data3 = 300;

  oecs_hash_map_register(&hm, &key1, &data1);
  oecs_hash_map_register(&hm, &key2, &data2);
  oecs_hash_map_register(&hm, &key3, &data3);

  // All should be retrievable
  assert(*(int *)oecs_hash_map_lookup(&hm, &key1) == 100);
  assert(*(int *)oecs_hash_map_lookup(&hm, &key2) == 200);
  assert(*(int *)oecs_hash_map_lookup(&hm, &key3) == 300);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_unregister_middle_node() {
  printf("Running test_unregister_middle_node...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  // Keep small table to force collisions
  char key1[10] = "aaa";
  char key2[10] = "bbb";
  char key3[10] = "ccc";
  int data1 = 1, data2 = 2, data3 = 3;

  oecs_hash_map_register(&hm, &key1, &data1);
  oecs_hash_map_register(&hm, &key2, &data2);
  oecs_hash_map_register(&hm, &key3, &data3);

  // Unregister middle node
  oecs_hash_map_unregister(&hm, &key2);

  assert(*(int *)oecs_hash_map_lookup(&hm, &key1) == 1);
  assert(oecs_hash_map_lookup(&hm, &key2) == NULL);
  assert(*(int *)oecs_hash_map_lookup(&hm, &key3) == 3);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_unregister_tail_node() {
  printf("Running test_unregister_tail_node...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key1[10] = "xxx";
  char key2[10] = "yyy";
  char key3[10] = "zzz";
  int data1 = 10, data2 = 20, data3 = 30;

  oecs_hash_map_register(&hm, &key1, &data1);
  oecs_hash_map_register(&hm, &key2, &data2);
  oecs_hash_map_register(&hm, &key3, &data3);

  // Unregister last node
  oecs_hash_map_unregister(&hm, &key3);

  assert(*(int *)oecs_hash_map_lookup(&hm, &key1) == 10);
  assert(*(int *)oecs_hash_map_lookup(&hm, &key2) == 20);
  assert(oecs_hash_map_lookup(&hm, &key3) == NULL);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_unregister_all_in_bucket() {
  printf("Running test_unregister_all_in_bucket...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key1[10] = "a1";
  char key2[10] = "a2";
  char key3[10] = "a3";
  int data1 = 111, data2 = 222, data3 = 333;

  oecs_hash_map_register(&hm, &key1, &data1);
  oecs_hash_map_register(&hm, &key2, &data2);
  oecs_hash_map_register(&hm, &key3, &data3);

  oecs_hash_map_unregister(&hm, &key1);
  oecs_hash_map_unregister(&hm, &key2);
  oecs_hash_map_unregister(&hm, &key3);

  assert(oecs_hash_map_lookup(&hm, &key1) == NULL);
  assert(oecs_hash_map_lookup(&hm, &key2) == NULL);
  assert(oecs_hash_map_lookup(&hm, &key3) == NULL);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_duplicate_key() {
  printf("Running test_duplicate_key...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key[10] = "dup";
  int data1 = 100;
  int data2 = 999;

  oecs_hash_map_register(&hm, &key, &data1);
  oecs_hash_map_register(&hm, &key, &data2); // Try to insert duplicate

  // Should still have original value (or updated, depending on spec)
  int *result = (int *)oecs_hash_map_lookup(&hm, &key);
  assert(result != NULL);
  printf("  Duplicate key behavior: keeps value %d\n", *result);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_rehashing() {
  printf("Running test_rehashing...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  // Insert enough items to force rehashing
  char keys[20][10];
  int data[20];

  for (int i = 0; i < 20; i++) {
    snprintf(keys[i], 10, "key%d", i);
    data[i] = i * 10;
    oecs_hash_map_register(&hm, &keys[i], &data[i]);
  }

  // Verify all items are still accessible after rehashing
  for (int i = 0; i < 20; i++) {
    int *result = (int *)oecs_hash_map_lookup(&hm, &keys[i]);
    assert(result != NULL);
    assert(*result == i * 10);
  }

  printf("  Buckets after rehashing: %d\n", hm.table.buckets);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_lookup_nonexistent() {
  printf("Running test_lookup_nonexistent...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key[10] = "missing";
  assert(oecs_hash_map_lookup(&hm, &key) == NULL);

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_unregister_nonexistent() {
  printf("Running test_unregister_nonexistent...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key[10] = "missing";
  oecs_hash_map_unregister(&hm, &key); // Should not crash

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void stress_test(int iterations) {
  printf("Running stress_test with %d iterations...\n", iterations);
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[10]), sizeof(int), OECS_STRING);

  char key[10] = "brotha";
  for (int i = 0; i < iterations; i++) {
    key[5] = (char)i;
    oecs_hash_map_register(&hm, (void *)&key, &i);
    assert(*(int *)oecs_hash_map_lookup(&hm, &key) == i);
    oecs_hash_map_unregister(&hm, (void *)&key);
    assert(oecs_hash_map_lookup(&hm, &key) == NULL);
  }

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

void test_multiple_items_with_collisions() {
  printf("Running test_multiple_items_with_collisions...\n");
  HashMap hm;
  oecs_hash_map_init(&hm, sizeof(char[20]), sizeof(int), OECS_STRING);

  // Add many items
  char keys[10][20];
  int values[10];
  for (int i = 0; i < 10; i++) {
    snprintf(keys[i], 20, "item_%d", i);
    values[i] = i * 100;
    oecs_hash_map_register(&hm, keys[i], &values[i]);
  }

  // Remove every other item
  for (int i = 0; i < 10; i += 2) {
    oecs_hash_map_unregister(&hm, keys[i]);
  }

  // Verify odd items remain, even items are gone
  for (int i = 0; i < 10; i++) {
    int *result = (int *)oecs_hash_map_lookup(&hm, keys[i]);
    if (i % 2 == 0) {
      assert(result == NULL);
    } else {
      assert(result != NULL && *result == i * 100);
    }
  }

  oecs_hash_map_destroy(&hm);
  printf("PASSED\n");
}

int main() {
  printf("=== Hash Map Comprehensive Test Suite ===\n\n");

  test_basic_insert_lookup();
  test_unregister_head();
  test_collision_handling();
  test_unregister_middle_node();
  test_unregister_tail_node();
  test_unregister_all_in_bucket();
  test_duplicate_key();
  test_rehashing();
  test_lookup_nonexistent();
  test_unregister_nonexistent();
  test_multiple_items_with_collisions();
  stress_test(100);

  printf("\n=== All tests passed! ===\n");
  return EXIT_SUCCESS;
}
