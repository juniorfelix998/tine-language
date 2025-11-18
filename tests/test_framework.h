#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>  // Add this for exit()
#include <string.h>  // Add this for strcmp()

// Simple test framework macros

static int test_count = 0;
static int test_passed = 0;

#define TEST(name) \
static void test_##name(void); \
void run_test_##name(void) { \
test_count++; \
printf("Running: %s ... ", #name); \
fflush(stdout); \
test_##name(); \
printf("PASS\n"); \
test_passed++; \
} \
static void test_##name(void)

#define ASSERT(condition) \
do { \
if (!(condition)) { \
printf("\n  FAIL at %s:%d: %s\n", __FILE__, __LINE__, #condition); \
exit(1); \
} \
} while (0)

#define ASSERT_EQ(a, b) \
do { \
if ((a) != (b)) { \
printf("\n  FAIL at %s:%d: %s != %s\n", __FILE__, __LINE__, #a, #b); \
exit(1); \
} \
} while (0)

#define ASSERT_STR_EQ(a, b) \
do { \
if (strcmp((a), (b)) != 0) { \
printf("\n  FAIL at %s:%d: '%s' != '%s'\n", __FILE__, __LINE__, (a), (b)); \
exit(1); \
} \
} while (0)

#define RUN_TEST(name) run_test_##name()

#define TEST_SUMMARY() \
do { \
printf("\n========================================\n"); \
printf("Tests passed: %d/%d\n", test_passed, test_count); \
if (test_passed == test_count) { \
printf("All tests passed!\n"); \
return 0; \
} else { \
printf("Some tests failed.\n"); \
return 1; \
} \
} while (0)

#endif // TEST_FRAMEWORK_H
