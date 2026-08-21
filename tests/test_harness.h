// SPDX-License-Identifier: GPL-2.0-or-later
//
// A ~50-line test harness. Pulling in a framework to check that a binding layer
// dispatches the right selector is not a good trade for a library meant to be
// dropped into other build systems.

#ifndef MTLC_TEST_HARNESS_H
#define MTLC_TEST_HARNESS_H

#include <stdio.h>
#include <stdlib.h>

// CTest reads exit code 77 as SKIP. This is the analogue of the Zig bindings'
// `return error.SkipZigTest` when no GPU is present (headless CI VM).
#define MTLC_TEST_SKIP_EXIT 77

static int mtlc_test_failures = 0;

#define MTLC_FAIL(...)                                                         \
  do {                                                                         \
    fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__);                        \
    fprintf(stderr, __VA_ARGS__);                                              \
    fputc('\n', stderr);                                                       \
    mtlc_test_failures++;                                                      \
  } while (0)

#define MTLC_CHECK(cond)                                                       \
  do {                                                                         \
    if (!(cond))                                                               \
      MTLC_FAIL("expected: %s", #cond);                                        \
  } while (0)

#define MTLC_CHECK_EQ_UINT(actual, expected)                                   \
  do {                                                                         \
    unsigned long long a_ = (unsigned long long)(actual);                      \
    unsigned long long e_ = (unsigned long long)(expected);                    \
    if (a_ != e_)                                                              \
      MTLC_FAIL("%s: expected %llu, got %llu", #actual, e_, a_);               \
  } while (0)

#define MTLC_CHECK_EQ_DOUBLE(actual, expected)                                 \
  do {                                                                         \
    double a_ = (double)(actual);                                              \
    double e_ = (double)(expected);                                            \
    if (a_ != e_)                                                              \
      MTLC_FAIL("%s: expected %f, got %f", #actual, e_, a_);                   \
  } while (0)

#define MTLC_SKIP(reason)                                                      \
  do {                                                                         \
    fprintf(stderr, "SKIP: %s\n", (reason));                                   \
    return MTLC_TEST_SKIP_EXIT;                                                \
  } while (0)

// Use as the last statement of main().
#define MTLC_TEST_REPORT()                                                     \
  do {                                                                         \
    if (mtlc_test_failures > 0) {                                              \
      fprintf(stderr, "%d check(s) failed\n", mtlc_test_failures);             \
      return EXIT_FAILURE;                                                     \
    }                                                                          \
    return EXIT_SUCCESS;                                                       \
  } while (0)

#endif // MTLC_TEST_HARNESS_H
